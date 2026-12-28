/*
 * Copyright (c) 2006-2026, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-12-08     RT-Thread    first implementation for GD32H77DI-EVAL
 */

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>
#include <string.h>

/* Test Feature Switches - comment out to disable */
#define GD32_I2C_EEPROM_TEST
#define GD32_SPI_POLL_TEST
#define GD32_SPI_DMA_TEST
#define GD32_UART_TEST
#define GD32_UART_DMA_TEST
#define GD32_GPIO_EXTI_TEST
#define GD32_ADC_TEST
#define GD32_HWTIMER_TEST
#define GD32_PWM_TEST

/* GD32H77DI-EVAL has 2 LEDs, LED1 on PG0 is used by PWM breath LED test */
#define LED2_PIN    GET_PIN(G, 1)    /* LED2 on PG1  */

#ifdef GD32_I2C_EEPROM_TEST
#include "at24cxx.h"
#define BUFFER_SIZE    256
#define I2C_SERIAL     "hwi2c1"
rt_uint8_t i2c_buffer_write[BUFFER_SIZE];
rt_uint8_t i2c_buffer_read[BUFFER_SIZE];
static uint8_t i2c_24c02_test(void);
#endif

#if defined(GD32_SPI_POLL_TEST) || defined(GD32_SPI_DMA_TEST)
#define SPI_BUS_NAME     "spi3"
#define SPI_DEV_NAME     "spi03"
#define SPI_CS_PIN       GET_PIN(E, 4)

static uint8_t cmd_read_id = 0x9F;
static uint8_t cmd_wren = 0x06;
static uint8_t id_buf[4] = {0};

static void spi_init_device(void);
#endif

#ifdef GD32_SPI_POLL_TEST
/* SPI polling mode test - transfer below BSP_SPI_DMA_TRANS_MIN_LEN */
#define SPI_POLL_TEST_SIZE    8
static void spi_poll_sample(void);
#endif

#ifdef GD32_SPI_DMA_TEST
/* SPI DMA mode test - transfer >= BSP_SPI_DMA_TRANS_MIN_LEN */
#define SPI_DMA_TEST_SIZE     200
static uint8_t tx_buffer[SPI_DMA_TEST_SIZE];
static uint8_t rx_buffer[SPI_DMA_TEST_SIZE];
static void spi_dma_sample(void);
#endif

#ifdef GD32_UART_TEST
#define SAMPLE_UART_NAME    "uart1"
static struct rt_semaphore rx_sem;
static rt_device_t serial;
static int uart_sample(int argc, char *argv[]);
#endif

#ifdef GD32_UART_DMA_TEST
/* UART DMA test: DMA RX + DMA TX echo on uart3 */
#define UART_DMA_NAME      "uart3"
#define RX_BUF_SIZE        256
#define TX_BUF_SIZE        256
#define DMA_TX_TIMEOUT     rt_tick_from_millisecond(1000)  /* 1 second timeout */

static struct rt_semaphore uart_dma_rx_sem;
static struct rt_semaphore uart_dma_tx_sem;
static struct rt_mutex uart_dma_tx_mutex;
static rt_device_t uart_dma_serial;
static rt_uint8_t rx_buf[RX_BUF_SIZE];
static rt_uint8_t tx_buf[TX_BUF_SIZE];

/* Initialization flag to prevent re-initialization */
static rt_bool_t uart_dma_initialized = RT_FALSE;

/* Statistics */
static rt_uint32_t total_rx_bytes = 0;
static rt_uint32_t total_tx_bytes = 0;
static rt_uint32_t rx_count = 0;
static rt_uint32_t tx_count = 0;
static rt_uint32_t tx_timeout_count = 0;

/* Forward declarations */
static rt_err_t uart_dma_rx_indicate(rt_device_t dev, rt_size_t size);
static rt_err_t uart_dma_tx_done(rt_device_t dev, void *buffer);
static rt_ssize_t uart_dma_send(const rt_uint8_t *buf, rt_size_t len);
static void uart_dma_thread_entry(void *parameter);
static int uart_dma_sample(int argc, char *argv[]);
#endif

#ifdef GD32_GPIO_EXTI_TEST
/* GD32H77DI-EVAL keys */
#define WAKEUP_PIN_NUM   GET_PIN(A, 0)
#define TAMPER_PIN       GET_PIN(C, 13)
#define USER_PIN         GET_PIN(A, 3)

static void pin_irq_sample(void);
#endif

#ifdef GD32_ADC_TEST
#define ADC_DEV_NAME        "adc2"
#define ADC_DEV_CHANNEL     5

static int adc_vol_sample(void);
#endif

#ifdef GD32_HWTIMER_TEST
#define HWTIMER_DEV_NAME    "timer1"
static int hwtimer_sample(void);
#endif

#ifdef GD32_PWM_TEST
/* PWM breath LED test, same effect as official demo 28_TIMER_Breath_LED.
 * Connect PC7 (pwm0 channel 4, TIMER0_CH3) to LED1 (PG0) with a jumper wire. */
#define PWM_DEV_NAME        "pwm0"
#define PWM_DEV_CHANNEL     4
#define PWM_PERIOD          500000  // period = 500us

static struct rt_device_pwm *pwm_dev = RT_NULL;
static rt_thread_t pwm_thread = RT_NULL;
static void pwm_init(void);
#endif

int main(void)
{
    int count = 1;

    /* set LED pin mode to output */
    rt_pin_mode(LED2_PIN, PIN_MODE_OUTPUT);

    rt_kprintf("Hello GD32H77DI!\n");
    rt_kprintf("RT-Thread BSP adaptation successful!\n");
    rt_kprintf("System Clock: %d Hz\n", SystemCoreClock);

#ifdef GD32_I2C_EEPROM_TEST
    rt_kprintf("\n--- I2C EEPROM Test ---\n");
    if (i2c_24c02_test() != 0) {
        rt_kprintf("I2C-AT24C02 test passed!\n");
    } else {
        rt_kprintf("I2C-AT24C02 test failed!\n");
    }
#endif

#if defined(GD32_SPI_POLL_TEST) || defined(GD32_SPI_DMA_TEST)
    rt_kprintf("\n--- SPI Flash Test ---\n");
    spi_init_device();
#endif

#ifdef GD32_SPI_POLL_TEST
    spi_poll_sample();
#endif

#ifdef GD32_SPI_DMA_TEST
    spi_dma_sample();
#endif

#ifdef GD32_UART_TEST
    rt_kprintf("\n--- UART Test ---\n");
    uart_sample(0, 0);
#endif

#ifdef GD32_UART_DMA_TEST
    rt_kprintf("\n--- UART DMA Test ---\n");
    uart_dma_sample(0, RT_NULL);
#endif

#ifdef GD32_GPIO_EXTI_TEST
    rt_kprintf("\n--- GPIO EXTI Test ---\n");
    pin_irq_sample();
#endif

#ifdef GD32_HWTIMER_TEST
    rt_kprintf("\n--- HWTIMER Test ---\n");
    hwtimer_sample();
#endif

#ifdef GD32_PWM_TEST
    rt_kprintf("\n--- PWM Breath LED Test (PC7 -> LED1) ---\n");
    pwm_init();
#endif

    while (count++)
    {
        /* turn on LED2 */
        rt_pin_write(LED2_PIN, PIN_HIGH);
        rt_thread_mdelay(500);

        /* turn off LED2 */
        rt_pin_write(LED2_PIN, PIN_LOW);
        rt_thread_mdelay(500);

#ifdef GD32_ADC_TEST
        adc_vol_sample();
#endif
    }

    return RT_EOK;
}

#ifdef GD32_I2C_EEPROM_TEST
/**
 * @brief I2C EEPROM (AT24C02) read/write test
 * @return 1 on success, 0 on failure
 */
static uint8_t i2c_24c02_test(void)
{
    at24cxx_device_t ati2c;
    uint16_t i;

    ati2c = at24cxx_init(I2C_SERIAL, 0x00);
    if (ati2c == RT_NULL) {
        rt_kprintf("Failed to find EEPROM device!\n");
        return 0;
    }
    rt_kprintf("Found EEPROM device on %s\n", I2C_SERIAL);

    /* initialize write buffer */
    for (i = 0; i < BUFFER_SIZE; i++) {
        i2c_buffer_write[i] = i + 8;
    }

    rt_kprintf("I2C-AT24C02 writing %d bytes...\n", BUFFER_SIZE);
    if (at24cxx_page_write(ati2c, 0x00, i2c_buffer_write, BUFFER_SIZE) != RT_EOK) {
        rt_kprintf("I2C-AT24C02 write failed!\n");
        return 0;
    }
    rt_kprintf("I2C-AT24C02 write complete.\n");

    rt_kprintf("I2C-AT24C02 reading %d bytes...\n", BUFFER_SIZE);
    if (at24cxx_page_read(ati2c, 0x00, i2c_buffer_read, BUFFER_SIZE) != RT_EOK) {
        rt_kprintf("I2C-AT24C02 read failed!\n");
        return 0;
    }
    rt_kprintf("I2C-AT24C02 read complete.\n");

    /* compare read buffer with write buffer */
    for (i = 0; i < BUFFER_SIZE; i++) {
        if (i2c_buffer_read[i] != i2c_buffer_write[i]) {
            rt_kprintf("Data mismatch at offset %d: wrote 0x%02X, read 0x%02X\n",
                       i, i2c_buffer_write[i], i2c_buffer_read[i]);
            return 0;
        }
    }
    return 1;
}
#endif

#if defined(GD32_SPI_POLL_TEST) || defined(GD32_SPI_DMA_TEST)
/**
 * @brief Initialize SPI device - shared by polling and DMA tests
 */
static void spi_init_device(void)
{
    struct rt_spi_device *spi_dev = RT_NULL;
    struct rt_spi_configuration cfg;

    /* attach SPI device to bus */
    if (rt_hw_spi_device_attach(SPI_BUS_NAME, SPI_DEV_NAME, SPI_CS_PIN) != RT_EOK) {
        rt_kprintf("SPI device attach failed!\n");
        return;
    }

    /* find SPI device */
    spi_dev = (struct rt_spi_device *)rt_device_find(SPI_DEV_NAME);
    if (spi_dev == RT_NULL) {
        rt_kprintf("SPI device %s not found!\n", SPI_DEV_NAME);
        return;
    }

    /* configure SPI */
    cfg.data_width = 8;
    cfg.mode = RT_SPI_MASTER | RT_SPI_MODE_0 | RT_SPI_MSB;
    cfg.max_hz = 2 * 1000 * 1000;  /* 2 MHz */
    rt_spi_configure(spi_dev, &cfg);

    /* Read Flash ID */
    rt_spi_send_then_recv(spi_dev, &cmd_read_id, 1, id_buf, 3);
    rt_kprintf("SPI Flash ID: 0x%02X 0x%02X 0x%02X\n", id_buf[0], id_buf[1], id_buf[2]);
}
#endif

#ifdef GD32_SPI_POLL_TEST
/**
 * @brief SPI Flash (GD25Q16) polling mode test - transfer < 16 bytes
 */
static void spi_poll_sample(void)
{
    uint8_t erase_cmd[4] = {0x20, 0x00, 0x10, 0x00};   /* Sector Erase at 0x001000 */
    uint8_t write_cmd[4] = {0x02, 0x00, 0x10, 0x00};   /* Page Program at 0x001000 */
    uint8_t read_cmd[4]  = {0x03, 0x00, 0x10, 0x00};   /* Read Data at 0x001000 */
    uint8_t poll_tx[SPI_POLL_TEST_SIZE];
    uint8_t poll_rx[SPI_POLL_TEST_SIZE];

    struct rt_spi_device *spi_dev = RT_NULL;
    rt_tick_t start, end;
    int i;

    /* initialize poll test buffer */
    for (i = 0; i < SPI_POLL_TEST_SIZE; i++) {
        poll_tx[i] = i + 0x10;
    }
    rt_memset(poll_rx, 0, SPI_POLL_TEST_SIZE);

    /* find SPI device */
    spi_dev = (struct rt_spi_device *)rt_device_find(SPI_DEV_NAME);
    if (spi_dev == RT_NULL) {
        rt_kprintf("[Poll] SPI device %s not found!\n", SPI_DEV_NAME);
        return;
    }

    /* Write Enable */
    rt_spi_transfer(spi_dev, &cmd_wren, id_buf, 1);

    /* Erase Sector */
    rt_spi_transfer(spi_dev, erase_cmd, id_buf, 4);
    rt_thread_mdelay(100);  /* wait for erase to complete */

    /* Write Enable */
    rt_spi_transfer(spi_dev, &cmd_wren, id_buf, 1);

    /* Write data using polling mode (< 16 bytes) */
    start = rt_tick_get();
    rt_spi_send_then_send(spi_dev, write_cmd, 4, poll_tx, SPI_POLL_TEST_SIZE);
    end = rt_tick_get();
    rt_kprintf("[Poll] SPI Write %d bytes: %d ticks\n", SPI_POLL_TEST_SIZE, end - start);
    rt_thread_mdelay(50);   /* wait for write to complete */

    /* Read data using polling mode */
    start = rt_tick_get();
    rt_spi_send_then_recv(spi_dev, read_cmd, 4, poll_rx, SPI_POLL_TEST_SIZE);
    end = rt_tick_get();
    rt_kprintf("[Poll] SPI Read %d bytes: %d ticks\n", SPI_POLL_TEST_SIZE, end - start);

    /* Verify data */
    if (memcmp(poll_rx, poll_tx, SPI_POLL_TEST_SIZE) == 0) {
        rt_kprintf("[Poll] SPI Flash test passed!\n");
    } else {
        rt_kprintf("[Poll] SPI Flash test failed!\n");
        rt_kprintf("[Poll] TX: ");
        for (i = 0; i < SPI_POLL_TEST_SIZE; i++) {
            rt_kprintf("%02X ", poll_tx[i]);
        }
        rt_kprintf("\n[Poll] RX: ");
        for (i = 0; i < SPI_POLL_TEST_SIZE; i++) {
            rt_kprintf("%02X ", poll_rx[i]);
        }
        rt_kprintf("\n");
    }
}

MSH_CMD_EXPORT(spi_poll_sample, SPI Flash polling mode test);
#endif

#ifdef GD32_SPI_DMA_TEST
/**
 * @brief SPI Flash (GD25Q16) DMA mode test - transfer >= 16 bytes
 */
static void spi_dma_sample(void)
{
#ifndef BSP_SPI3_USING_DMA
    rt_kprintf("[DMA] Warning: BSP_SPI3_USING_DMA not enabled!\n");
    rt_kprintf("[DMA] Test will use polling mode instead.\n");
    rt_kprintf("[DMA] Enable 'Enable SPI3 DMA' in menuconfig to use DMA.\n\n");
#endif

    uint8_t erase_cmd[4] = {0x20, 0x00, 0x00, 0x00};   /* Sector Erase at 0x000000 */
    uint8_t write_cmd[4] = {0x02, 0x00, 0x00, 0x00};   /* Page Program at 0x000000 */
    uint8_t read_cmd[4]  = {0x03, 0x00, 0x00, 0x00};   /* Read Data at 0x000000 */

    struct rt_spi_device *spi_dev = RT_NULL;
    rt_tick_t start, end;
    int i;

    /* initialize tx buffer with test pattern */
    for (i = 0; i < SPI_DMA_TEST_SIZE; i++) {
        tx_buffer[i] = i;
    }
    rt_memset(rx_buffer, 0, SPI_DMA_TEST_SIZE);

    /* find SPI device */
    spi_dev = (struct rt_spi_device *)rt_device_find(SPI_DEV_NAME);
    if (spi_dev == RT_NULL) {
        rt_kprintf("[DMA] SPI device %s not found!\n", SPI_DEV_NAME);
        return;
    }

    /* Write Enable */
    rt_spi_transfer(spi_dev, &cmd_wren, id_buf, 1);

    /* Erase Sector */
    rt_spi_transfer(spi_dev, erase_cmd, id_buf, 4);
    rt_thread_mdelay(100);  /* wait for erase to complete */

    /* Write Enable */
    rt_spi_transfer(spi_dev, &cmd_wren, id_buf, 1);

    /* Write data using DMA mode (>= 16 bytes) */
    start = rt_tick_get();
    rt_spi_send_then_send(spi_dev, write_cmd, 4, tx_buffer, SPI_DMA_TEST_SIZE);
    end = rt_tick_get();
#ifdef BSP_SPI3_USING_DMA
    rt_kprintf("[DMA] SPI Write %d bytes: %d ticks\n", SPI_DMA_TEST_SIZE, end - start);
#else
    rt_kprintf("[Poll] SPI Write %d bytes: %d ticks\n", SPI_DMA_TEST_SIZE, end - start);
#endif
    rt_thread_mdelay(50);   /* wait for write to complete */

    /* Read data using DMA mode */
    start = rt_tick_get();
    rt_spi_send_then_recv(spi_dev, read_cmd, 4, rx_buffer, SPI_DMA_TEST_SIZE);
    end = rt_tick_get();
#ifdef BSP_SPI3_USING_DMA
    rt_kprintf("[DMA] SPI Read %d bytes: %d ticks\n", SPI_DMA_TEST_SIZE, end - start);
#else
    rt_kprintf("[Poll] SPI Read %d bytes: %d ticks\n", SPI_DMA_TEST_SIZE, end - start);
#endif

    /* Verify data */
    if (memcmp(rx_buffer, tx_buffer, SPI_DMA_TEST_SIZE) == 0) {
#ifdef BSP_SPI3_USING_DMA
        rt_kprintf("[DMA] SPI Flash test passed! (DMA mode)\n");
#else
        rt_kprintf("[Poll] SPI Flash test passed! (DMA not enabled)\n");
#endif
    } else {
        rt_kprintf("[DMA] SPI Flash test failed!\n");
        rt_kprintf("[DMA] First 16 bytes - TX: ");
        for (i = 0; i < 16; i++) {
            rt_kprintf("%02X ", tx_buffer[i]);
        }
        rt_kprintf("\n[DMA] First 16 bytes - RX: ");
        for (i = 0; i < 16; i++) {
            rt_kprintf("%02X ", rx_buffer[i]);
        }
        rt_kprintf("\n");
    }
}

MSH_CMD_EXPORT(spi_dma_sample, SPI Flash DMA mode test);
#endif

#ifdef GD32_UART_TEST
/* receive callback */
static rt_err_t uart_input(rt_device_t dev, rt_size_t size)
{
    rt_sem_release(&rx_sem);

    return RT_EOK;
}

static void serial_thread_entry(void *parameter)
{
    char ch;

    while (1) {
        while (rt_device_read(serial, -1, &ch, 1) != 1) {
            rt_sem_take(&rx_sem, RT_WAITING_FOREVER);
        }
        /* echo the received character */
        rt_device_write(serial, 0, &ch, 1);
    }
}

static int uart_sample(int argc, char *argv[])
{
    rt_err_t ret = RT_EOK;
    char uart_name[RT_NAME_MAX];
    char str[] = "Hello RT-Thread UART Test!\r\n";

    if (argc == 2) {
        rt_strncpy(uart_name, argv[1], RT_NAME_MAX);
    } else {
        rt_strncpy(uart_name, SAMPLE_UART_NAME, RT_NAME_MAX);
    }

    serial = rt_device_find(uart_name);
    if (!serial) {
        rt_kprintf("UART device %s not found!\n", uart_name);
        return RT_ERROR;
    }

    rt_sem_init(&rx_sem, "rx_sem", 0, RT_IPC_FLAG_FIFO);
    rt_device_open(serial, RT_DEVICE_FLAG_INT_RX);
    rt_device_set_rx_indicate(serial, uart_input);
    rt_device_write(serial, 0, str, (sizeof(str) - 1));

    rt_thread_t thread = rt_thread_create("serial", serial_thread_entry, RT_NULL, 1024, 25, 10);
    if (thread != RT_NULL) {
        rt_thread_startup(thread);
        rt_kprintf("UART %s echo test started. Type to see echo.\n", uart_name);
    } else {
        ret = RT_ERROR;
    }

    return ret;
}

MSH_CMD_EXPORT(uart_sample, UART echo test sample);
#endif

#ifdef GD32_UART_DMA_TEST
/* TX complete callback */
static rt_err_t uart_dma_tx_done(rt_device_t dev, void *buffer)
{
    rt_sem_release(&uart_dma_tx_sem);
    return RT_EOK;
}

static rt_err_t uart_dma_rx_indicate(rt_device_t dev, rt_size_t size)
{
    rt_sem_release(&uart_dma_rx_sem);
    return RT_EOK;
}

/* DMA TX send with mutex and completion wait */
static rt_ssize_t uart_dma_send(const rt_uint8_t *buf, rt_size_t len)
{
    rt_ssize_t sent;
    rt_err_t ret;

    rt_mutex_take(&uart_dma_tx_mutex, RT_WAITING_FOREVER);

    if (len > TX_BUF_SIZE)
    {
        len = TX_BUF_SIZE;
    }
    rt_memcpy(tx_buf, buf, len);

    sent = rt_device_write(uart_dma_serial, 0, tx_buf, len);
    if (sent < 0)
    {
        /* Device write error */
        rt_kprintf("[UART DMA] TX write error! ret=%d\n", sent);
        rt_mutex_release(&uart_dma_tx_mutex);
        return sent;
    }
    else if (sent > 0)
    {
        /* Wait for TX completion with timeout to avoid infinite blocking */
        ret = rt_sem_take(&uart_dma_tx_sem, DMA_TX_TIMEOUT);
        if (ret == -RT_ETIMEOUT)
        {
            tx_timeout_count++;
            rt_kprintf("[UART DMA] TX timeout! count=%d\n", tx_timeout_count);
            sent = -RT_ETIMEOUT;  /* Indicate failure */
        }
        else
        {
            tx_count++;
            total_tx_bytes += sent;
        }
    }

    rt_mutex_release(&uart_dma_tx_mutex);

    return sent;
}

static void uart_dma_thread_entry(void *parameter)
{
    rt_ssize_t len;

    while (1)
    {
        rt_sem_take(&uart_dma_rx_sem, RT_WAITING_FOREVER);

        /* drain all available data from ring buffer */
        while ((len = rt_device_read(uart_dma_serial, 0, rx_buf, RX_BUF_SIZE)) > 0)
        {
            rx_count++;
            total_rx_bytes += len;
            uart_dma_send(rx_buf, (rt_size_t)len);
        }
    }
}

/**
 * @brief UART DMA sample - DMA RX + DMA TX echo test
 * @param argc argument count
 * @param argv argument vector, argv[1] = uart name (optional, default "uart3")
 * @return RT_EOK on success, RT_ERROR on failure
 */
static int uart_dma_sample(int argc, char *argv[])
{
    char uart_name[RT_NAME_MAX];
    char str[] = "hello RT-Thread UART DMA!\r\n";
    rt_err_t ret;
    rt_thread_t thread;

    /* Prevent re-initialization */
    if (uart_dma_initialized)
    {
        rt_kprintf("UART DMA sample already initialized!\n\r");
        return RT_EOK;
    }

    if (argc >= 2) {
        rt_strncpy(uart_name, argv[1], RT_NAME_MAX);
    } else {
        rt_strncpy(uart_name, UART_DMA_NAME, RT_NAME_MAX);
    }

    /* find uart device */
    uart_dma_serial = rt_device_find(uart_name);
    if (!uart_dma_serial)
    {
        rt_kprintf("UART device %s not found!\n\r", uart_name);
        return RT_ERROR;
    }

    /* Initialize semaphores and mutex */
    ret = rt_sem_init(&uart_dma_rx_sem, "dmarxsem", 0, RT_IPC_FLAG_FIFO);
    if (ret != RT_EOK)
    {
        rt_kprintf("Failed to init rx semaphore!\n\r");
        return RT_ERROR;
    }

    ret = rt_sem_init(&uart_dma_tx_sem, "dmatxsem", 0, RT_IPC_FLAG_FIFO);
    if (ret != RT_EOK)
    {
        rt_kprintf("Failed to init tx semaphore!\n\r");
        goto err_detach_rx_sem;
    }

    ret = rt_mutex_init(&uart_dma_tx_mutex, "dmatxmtx", RT_IPC_FLAG_PRIO);
    if (ret != RT_EOK)
    {
        rt_kprintf("Failed to init tx mutex!\n\r");
        goto err_detach_tx_sem;
    }

    /* Open with DMA RX + DMA TX */
    ret = rt_device_open(uart_dma_serial, RT_DEVICE_FLAG_DMA_RX | RT_DEVICE_FLAG_DMA_TX);
    if (ret != RT_EOK)
    {
        rt_kprintf("open %s failed! ret=%d\n\r", uart_name, ret);
        goto err_detach_mutex;
    }

    rt_device_set_rx_indicate(uart_dma_serial, uart_dma_rx_indicate);
    rt_device_set_tx_complete(uart_dma_serial, uart_dma_tx_done);

    /* Send initial message via DMA */
    uart_dma_send((const rt_uint8_t *)str, sizeof(str) - 1);

    /* Create echo thread */
    thread = rt_thread_create("dmauart", uart_dma_thread_entry, RT_NULL, 1024, 25, 10);
    if (thread == RT_NULL)
    {
        rt_kprintf("Failed to create dmauart thread!\n\r");
        goto err_close_device;
    }

    rt_thread_startup(thread);
    uart_dma_initialized = RT_TRUE;
    rt_kprintf("UART DMA RX + DMA TX on %s (115200,8N1)\n\r", uart_name);
    rt_kprintf("Commands: dma_tx <data>, loopback [n], uart_stat, uart_clear\n\r");

    return RT_EOK;

err_close_device:
    rt_device_set_rx_indicate(uart_dma_serial, RT_NULL);
    rt_device_set_tx_complete(uart_dma_serial, RT_NULL);
    rt_device_close(uart_dma_serial);
err_detach_mutex:
    rt_mutex_detach(&uart_dma_tx_mutex);
err_detach_tx_sem:
    rt_sem_detach(&uart_dma_tx_sem);
err_detach_rx_sem:
    rt_sem_detach(&uart_dma_rx_sem);
    uart_dma_serial = RT_NULL;
    return RT_ERROR;
}

MSH_CMD_EXPORT(uart_dma_sample, UART DMA echo test sample);

/* DMA TX test command: dma_tx <data> */
static void uart_dma_tx_test(int argc, char *argv[])
{
    const char *data;
    rt_size_t len;

    if (!uart_dma_initialized)
    {
        rt_kprintf("Error: UART DMA not initialized! Run uart_dma_sample first.\n");
        return;
    }

    if (argc < 2)
    {
        rt_kprintf("Usage: dma_tx <data>\n");
        return;
    }

    data = argv[1];
    len = strlen(data);

    rt_kprintf("DMA TX: sending %d bytes\n", len);
    uart_dma_send((const rt_uint8_t *)data, len);
    uart_dma_send((const rt_uint8_t *)"\r\n", 2);
    rt_kprintf("DMA TX done!\n");
}
MSH_CMD_EXPORT_ALIAS(uart_dma_tx_test, dma_tx, DMA TX test <data>);

/* Loopback test: send data and verify echo */
static void uart_loopback_test(int argc, char *argv[])
{
    rt_uint8_t test_buf[64];
    int i, count = 10;

    if (!uart_dma_initialized)
    {
        rt_kprintf("Error: UART DMA not initialized! Run uart_dma_sample first.\n");
        return;
    }

    if (argc > 1)
    {
        count = atoi(argv[1]);
    }

    for (i = 0; i < count; i++)
    {
        /* Fill with pattern */
        rt_snprintf((char *)test_buf, sizeof(test_buf), "TEST%04d\r\n", i);

        /* Send via DMA */
        uart_dma_send(test_buf, strlen((char *)test_buf));

        /* Small delay for echo processing */
        rt_thread_mdelay(50);
    }

    rt_kprintf("Loopback test done! Check uart_stat for results.\n");
}
MSH_CMD_EXPORT_ALIAS(uart_loopback_test, loopback, Loopback test [count]);

/* Show statistics */
static void uart_stat(int argc, char *argv[])
{
    if (!uart_dma_initialized)
    {
        rt_kprintf("Error: UART DMA not initialized! Run uart_dma_sample first.\n");
        return;
    }

    rt_kprintf("UART Statistics (DMA RX + DMA TX):\n");
    rt_kprintf("  RX count: %d, bytes: %d\n", rx_count, total_rx_bytes);
    rt_kprintf("  TX count: %d, bytes: %d\n", tx_count, total_tx_bytes);
    rt_kprintf("  TX timeout: %d\n", tx_timeout_count);
}
MSH_CMD_EXPORT_ALIAS(uart_stat, uart_stat, Show UART statistics);

/* Clear statistics */
static void uart_stat_clear(int argc, char *argv[])
{
    if (!uart_dma_initialized)
    {
        rt_kprintf("Error: UART DMA not initialized! Run uart_dma_sample first.\n");
        return;
    }

    total_rx_bytes = 0;
    total_tx_bytes = 0;
    rx_count = 0;
    tx_count = 0;
    tx_timeout_count = 0;
    rt_kprintf("Statistics cleared.\n");
}
MSH_CMD_EXPORT_ALIAS(uart_stat_clear, uart_clear, Clear UART statistics);
#endif /* GD32_UART_DMA_TEST */

#ifdef GD32_GPIO_EXTI_TEST

void wakeup_key_pin_cb(void *args)
{
    rt_kprintf("Wakeup key pin pressed!\n");
}

void tamper_key_pin_cb(void *args)
{
    rt_kprintf("Tamper key pin pressed!\n");
}

void user_key_pin_cb(void *args)
{
    rt_kprintf("User key pin pressed!\n");
}

static void pin_irq_sample(void)
{
    /* Wakeup key interrupt - PA0 */
    rt_pin_mode(WAKEUP_PIN_NUM, PIN_MODE_INPUT_PULLUP);
    rt_pin_attach_irq(WAKEUP_PIN_NUM, PIN_IRQ_MODE_FALLING, wakeup_key_pin_cb, RT_NULL);
    rt_pin_irq_enable(WAKEUP_PIN_NUM, PIN_IRQ_ENABLE);

    /* Tamper key interrupt - PC13 */
    rt_pin_mode(TAMPER_PIN, PIN_MODE_INPUT_PULLUP);
    rt_pin_attach_irq(TAMPER_PIN, PIN_IRQ_MODE_FALLING, tamper_key_pin_cb, RT_NULL);
    rt_pin_irq_enable(TAMPER_PIN, PIN_IRQ_ENABLE);

    /* User key interrupt - PA3 */
    rt_pin_mode(USER_PIN, PIN_MODE_INPUT_PULLUP);
    rt_pin_attach_irq(USER_PIN, PIN_IRQ_MODE_FALLING, user_key_pin_cb, RT_NULL);
    rt_pin_irq_enable(USER_PIN, PIN_IRQ_ENABLE);
}
#endif

#ifdef GD32_ADC_TEST
static int adc_vol_sample(void)
{
    rt_adc_device_t adc_dev;
    rt_uint32_t value, vol;
    rt_err_t ret = RT_EOK;

    adc_dev = (rt_adc_device_t)rt_device_find(ADC_DEV_NAME);
    if (adc_dev == RT_NULL)
    {
        rt_kprintf("adc sample run failed! can't find %s device!\n", ADC_DEV_NAME);
        return RT_ERROR;
    }

    ret = rt_adc_enable(adc_dev, ADC_DEV_CHANNEL);

    value = rt_adc_read(adc_dev, ADC_DEV_CHANNEL);
    rt_kprintf("the value is :%d \n", value);

    ret = rt_adc_disable(adc_dev, ADC_DEV_CHANNEL);

    return ret;
}
#endif

#ifdef GD32_HWTIMER_TEST

static rt_err_t timeout_cb(rt_device_t dev, rt_size_t size)
{
    rt_kprintf("this is hwtimer timeout callback fucntion!\n");
    rt_kprintf("tick is :%d !\n", rt_tick_get());

    return 0;
}

static int hwtimer_sample(void)
{
    rt_err_t ret = RT_EOK;
    rt_hwtimerval_t timeout_s;
    rt_device_t hw_dev = RT_NULL;
    rt_hwtimer_mode_t mode;
    rt_uint32_t freq = 10000;

    hw_dev = rt_device_find(HWTIMER_DEV_NAME);
    if (hw_dev == RT_NULL)
    {
        rt_kprintf("hwtimer sample run failed! can't find %s device!\n", HWTIMER_DEV_NAME);
        return RT_ERROR;
    }

    ret = rt_device_open(hw_dev, RT_DEVICE_OFLAG_RDWR);
    if (ret != RT_EOK)
    {
        rt_kprintf("open %s device failed!\n", HWTIMER_DEV_NAME);
        return ret;
    }

    rt_device_set_rx_indicate(hw_dev, timeout_cb);

    rt_device_control(hw_dev, HWTIMER_CTRL_FREQ_SET, &freq);

    mode = HWTIMER_MODE_PERIOD;
    ret = rt_device_control(hw_dev, HWTIMER_CTRL_MODE_SET, &mode);
    if (ret != RT_EOK)
    {
        rt_kprintf("set mode failed! ret is :%d\n", ret);
        return ret;
    }

    timeout_s.sec = 5;
    timeout_s.usec = 0;
    if (rt_device_write(hw_dev, 0, &timeout_s, sizeof(timeout_s)) != sizeof(timeout_s))
    {
        rt_kprintf("set timeout value failed\n");
        return RT_ERROR;
    }

    rt_thread_mdelay(3500);

    rt_device_read(hw_dev, 0, &timeout_s, sizeof(timeout_s));
    rt_kprintf("Read: Sec = %d, Usec = %d\n", timeout_s.sec, timeout_s.usec);
    return ret;
}
#endif

#ifdef GD32_PWM_TEST
static void pwm_thread_entry(void *parameter)
{
    rt_uint32_t pulse;
    rt_uint8_t duty_cycle;

    rt_kprintf("PWM breathing started \n");

    while (1)
    {
        for (duty_cycle = 1; duty_cycle <= 100; duty_cycle++)
        {
            pulse = (PWM_PERIOD * duty_cycle) / 100;
            rt_pwm_set(pwm_dev, PWM_DEV_CHANNEL, PWM_PERIOD, pulse);
            rt_thread_mdelay(30);
        }

        for (duty_cycle = 100; duty_cycle >= 1; duty_cycle--)
        {
            pulse = (PWM_PERIOD * duty_cycle) / 100;
            rt_pwm_set(pwm_dev, PWM_DEV_CHANNEL, PWM_PERIOD, pulse);
            rt_thread_mdelay(30);
        }
    }
}

static void pwm_init(void)
{
    pwm_dev = (struct rt_device_pwm *)rt_device_find(PWM_DEV_NAME);
    if (pwm_dev == RT_NULL)
    {
        rt_kprintf("Cannot find PWM device: %s \n", PWM_DEV_NAME);
        return;
    }

    if (rt_pwm_enable(pwm_dev, PWM_DEV_CHANNEL) != RT_EOK)
    {
        rt_kprintf("Failed to enable PWM \n");
        return;
    }

    pwm_thread = rt_thread_create("pwm_breath",
                                 pwm_thread_entry,
                                 RT_NULL,
                                 1024,
                                 RT_THREAD_PRIORITY_MAX / 2,
                                 20);

    if (pwm_thread != RT_NULL)
    {
        rt_thread_startup(pwm_thread);
        rt_kprintf("PWM breathing initialized \n");
    }
    else
    {
        rt_kprintf("Failed to create PWM thread \n");
        rt_pwm_disable(pwm_dev, PWM_DEV_CHANNEL);
    }
}
MSH_CMD_EXPORT(pwm_init, Enable pwm breath app);
#endif
