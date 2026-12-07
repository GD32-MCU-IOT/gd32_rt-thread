/*
 * Copyright (c) 2006-2026, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 */

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>
#include <string.h>

/* Peripheral test blocks, disabled by default */
//#define GD32_UART_TEST
//#define GD32_GPIO_EXTI_TEST
//#define GD32_I2C_EEPROM_TEST
//#define GD32_SPI_TEST

/* LED1 on PC9, active high */
#define LED1_PIN    GET_PIN(C, 9)

#ifdef GD32_UART_TEST
#define SAMPLE_UART_NAME    "uart2"
static struct rt_semaphore rx_sem;
static rt_device_t serial;
static int uart_sample(int argc, char *argv[]);
#endif

#ifdef GD32_GPIO_EXTI_TEST
#define WAKEUP_KEY_PIN      GET_PIN(A, 0)
#define TAMPER_KEY_PIN      GET_PIN(C, 13)
static int pin_irq_sample(void);
#endif

#ifdef GD32_I2C_EEPROM_TEST
#ifndef BSP_USING_HARD_I2C0
#error "GD32_I2C_EEPROM_TEST requires BSP_USING_HARD_I2C0"
#endif
#define EEPROM_I2C_BUS      "hwi2c0"
#define EEPROM_ADDR         0x50
#define EEPROM_PAGE_SIZE    8
static int i2c_eeprom_sample(void);
#endif

#ifdef GD32_SPI_TEST
#ifndef BSP_USING_SPI1
#error "GD32_SPI_TEST requires BSP_USING_SPI1"
#endif
#include "drv_spi.h"
#define SPI_BUS_NAME        "spi1"
#define SPI_DEVICE_NAME     "spi10"
#define SPI_TEST_LEN        32
static int spi_loopback_sample(void);
#endif

int main(void)
{
    rt_pin_mode(LED1_PIN, PIN_MODE_OUTPUT);

    rt_kprintf("Hello GD32E535V-EVAL!\n");
    rt_kprintf("RT-Thread BSP adaptation successful!\n");
    rt_kprintf("System Clock: %d Hz\n", SystemCoreClock);

#ifdef GD32_UART_TEST
    uart_sample(0, 0);
#endif

#ifdef GD32_GPIO_EXTI_TEST
    pin_irq_sample();
#endif

#ifdef GD32_I2C_EEPROM_TEST
    i2c_eeprom_sample();
#endif

#ifdef GD32_SPI_TEST
    spi_loopback_sample();
#endif

    while (1)
    {
        rt_pin_write(LED1_PIN, PIN_HIGH);
        rt_thread_mdelay(500);
        rt_pin_write(LED1_PIN, PIN_LOW);
        rt_thread_mdelay(500);
    }
}

#ifdef GD32_UART_TEST
static rt_err_t uart_input(rt_device_t dev, rt_size_t size)
{
    rt_sem_release(&rx_sem);
    return RT_EOK;
}

static void serial_thread_entry(void *parameter)
{
    char ch;

    while (1)
    {
        while (rt_device_read(serial, -1, &ch, 1) != 1)
        {
            rt_sem_take(&rx_sem, RT_WAITING_FOREVER);
        }
        rt_device_write(serial, 0, &ch, 1);
    }
}

static int uart_sample(int argc, char *argv[])
{
    rt_err_t ret = RT_EOK;
    char uart_name[RT_NAME_MAX];
    rt_thread_t thread;

    if (argc == 2)
    {
        rt_strncpy(uart_name, argv[1], RT_NAME_MAX);
    }
    else
    {
        rt_strncpy(uart_name, SAMPLE_UART_NAME, RT_NAME_MAX);
    }

    serial = rt_device_find(uart_name);
    if (!serial)
    {
        rt_kprintf("find %s failed!\n", uart_name);
        return -RT_ERROR;
    }

    rt_sem_init(&rx_sem, "rx_sem", 0, RT_IPC_FLAG_FIFO);
    rt_device_open(serial, RT_DEVICE_FLAG_INT_RX);
    rt_device_set_rx_indicate(serial, uart_input);

    thread = rt_thread_create("serial", serial_thread_entry, RT_NULL, 1024, 25, 10);
    if (thread != RT_NULL)
    {
        rt_thread_startup(thread);
        rt_kprintf("%s echo test started\n", uart_name);
    }
    else
    {
        ret = -RT_ERROR;
    }

    return ret;
}
#endif /* GD32_UART_TEST */

#ifdef GD32_GPIO_EXTI_TEST
static void key_irq_cb(void *args)
{
    rt_kprintf("%s key pressed\n", (const char *)args);
}

static int pin_irq_sample(void)
{
    /* WAKEUP is active high with a board pull-down, TAMPER is active low */
    rt_pin_mode(WAKEUP_KEY_PIN, PIN_MODE_INPUT_PULLDOWN);
    /* rt_pin_mode does not set the E53x input filter, PA0 glitches cause false triggers without it */
    gpio_input_filter_set(GPIOA, 10, GPIO_IFTYPE_3_SAMPLE, GPIO_PIN_0);
    if (rt_pin_attach_irq(WAKEUP_KEY_PIN, PIN_IRQ_MODE_RISING, key_irq_cb, "WAKEUP") != RT_EOK)
    {
        rt_kprintf("attach WAKEUP key irq failed\n");
        return -RT_ERROR;
    }
    rt_pin_irq_enable(WAKEUP_KEY_PIN, PIN_IRQ_ENABLE);

    rt_pin_mode(TAMPER_KEY_PIN, PIN_MODE_INPUT_PULLUP);
    if (rt_pin_attach_irq(TAMPER_KEY_PIN, PIN_IRQ_MODE_FALLING, key_irq_cb, "TAMPER") != RT_EOK)
    {
        rt_kprintf("attach TAMPER key irq failed\n");
        return -RT_ERROR;
    }
    rt_pin_irq_enable(TAMPER_KEY_PIN, PIN_IRQ_ENABLE);

    rt_kprintf("key irq test started, press WAKEUP or TAMPER\n");
    return RT_EOK;
}
#endif /* GD32_GPIO_EXTI_TEST */

#ifdef GD32_I2C_EEPROM_TEST
static int i2c_eeprom_sample(void)
{
    struct rt_i2c_bus_device *bus;
    struct rt_i2c_msg msgs[2];
    rt_uint8_t wr_buf[1 + EEPROM_PAGE_SIZE];
    rt_uint8_t rd_buf[EEPROM_PAGE_SIZE];
    rt_uint8_t word_addr = 0x00;
    rt_uint8_t seed;
    int i;

    bus = rt_i2c_bus_device_find(EEPROM_I2C_BUS);
    if (bus == RT_NULL)
    {
        rt_kprintf("%s not found\n", EEPROM_I2C_BUS);
        return -RT_ERROR;
    }

    /* new pattern every run, so stale EEPROM content cannot fake a pass */
    seed = (rt_uint8_t)rt_tick_get();
    wr_buf[0] = word_addr;
    for (i = 0; i < EEPROM_PAGE_SIZE; i++)
    {
        wr_buf[1 + i] = (rt_uint8_t)(seed + i);
    }

    msgs[0].addr  = EEPROM_ADDR;
    msgs[0].flags = RT_I2C_WR;
    msgs[0].buf   = wr_buf;
    msgs[0].len   = sizeof(wr_buf);
    if (rt_i2c_transfer(bus, msgs, 1) != 1)
    {
        rt_kprintf("eeprom write failed\n");
        return -RT_ERROR;
    }

    /* AT24Cxx internal write cycle, max 5 ms */
    rt_thread_mdelay(10);

    rt_memset(rd_buf, 0, sizeof(rd_buf));
    msgs[0].addr  = EEPROM_ADDR;
    msgs[0].flags = RT_I2C_WR;
    msgs[0].buf   = &word_addr;
    msgs[0].len   = 1;
    msgs[1].addr  = EEPROM_ADDR;
    msgs[1].flags = RT_I2C_RD;
    msgs[1].buf   = rd_buf;
    msgs[1].len   = EEPROM_PAGE_SIZE;
    if (rt_i2c_transfer(bus, msgs, 2) != 2)
    {
        rt_kprintf("eeprom read failed\n");
        return -RT_ERROR;
    }

    if (memcmp(&wr_buf[1], rd_buf, EEPROM_PAGE_SIZE) == 0)
    {
        rt_kprintf("i2c eeprom test passed\n");
        return RT_EOK;
    }

    rt_kprintf("i2c eeprom test failed\n");
    return -RT_ERROR;
}
MSH_CMD_EXPORT(i2c_eeprom_sample, i2c eeprom write and read back one page);
#endif /* GD32_I2C_EEPROM_TEST */

#ifdef GD32_SPI_TEST
static int spi_loopback_sample(void)
{
    struct rt_spi_device *dev;
    struct rt_spi_configuration cfg;
    rt_uint8_t tx_buf[SPI_TEST_LEN];
    rt_uint8_t rx_buf[SPI_TEST_LEN];
    int i;

    dev = (struct rt_spi_device *)rt_device_find(SPI_DEVICE_NAME);
    if (dev == RT_NULL)
    {
        if (rt_hw_spi_device_attach(SPI_BUS_NAME, SPI_DEVICE_NAME, PIN_NONE) != RT_EOK)
        {
            rt_kprintf("attach %s to %s failed\n", SPI_DEVICE_NAME, SPI_BUS_NAME);
            return -RT_ERROR;
        }
        dev = (struct rt_spi_device *)rt_device_find(SPI_DEVICE_NAME);
        if (dev == RT_NULL)
        {
            rt_kprintf("%s not found\n", SPI_DEVICE_NAME);
            return -RT_ERROR;
        }
    }

    cfg.data_width = 8;
    cfg.mode = RT_SPI_MASTER | RT_SPI_MODE_0 | RT_SPI_MSB | RT_SPI_NO_CS;
    cfg.max_hz = 1000000;
    rt_spi_configure(dev, &cfg);

    for (i = 0; i < SPI_TEST_LEN; i++)
    {
        tx_buf[i] = (rt_uint8_t)(0xA5 ^ i);
    }
    rt_memset(rx_buf, 0, sizeof(rx_buf));

    /* MISO (PB14) must be shorted to MOSI (PB15) */
    if (rt_spi_transfer(dev, tx_buf, rx_buf, SPI_TEST_LEN) == SPI_TEST_LEN
        && memcmp(tx_buf, rx_buf, SPI_TEST_LEN) == 0)
    {
        rt_kprintf("spi loopback test passed\n");
        return RT_EOK;
    }

    rt_kprintf("spi loopback test failed\n");
    return -RT_ERROR;
}
MSH_CMD_EXPORT(spi_loopback_sample, spi1 loopback test with PB14 shorted to PB15);
#endif /* GD32_SPI_TEST */