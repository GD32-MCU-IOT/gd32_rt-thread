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
#ifdef RT_USING_FINSH
#include <finsh.h>
#endif

#ifdef BSP_USING_GPIO
#define GD32_GPIO_EXTI_TEST
#endif
#if defined(RT_USING_SERIAL_V1) && defined(BSP_USING_UART2)
#define GD32_USART_TEST
#endif
#if defined(RT_USING_I2C) && defined(BSP_USING_HARD_I2C0)
#define GD32_I2C_EEPROM_TEST
#endif
#if defined(RT_USING_SPI) && defined(BSP_USING_SPI3)
#define GD32_SPI_TEST
#endif

#define LED1_PIN    GET_PIN(C, 9) /* PC9, active high */

#ifdef GD32_GPIO_EXTI_TEST
#define WAKEUP_KEY_PIN      GET_PIN(A, 0)
#define TAMPER_KEY_PIN      GET_PIN(C, 13)
static int pin_irq_sample(void);
#endif

#ifdef GD32_USART_TEST
static void uart2_echo_start(void);
#endif
#ifdef GD32_I2C_EEPROM_TEST
static void i2c_eeprom_sample(void);
#endif
#ifdef GD32_SPI_TEST
static struct rt_spi_device *spi_flash_id_sample(void);
#endif

int main(void)
{
    rt_pin_mode(LED1_PIN, PIN_MODE_OUTPUT);

    rt_kprintf("Hello GD32E535V-EVAL!\n");
    rt_kprintf("RT-Thread BSP adaptation successful!\n");
    rt_kprintf("System Clock: %u Hz\n", (unsigned int)SystemCoreClock);

#ifdef GD32_GPIO_EXTI_TEST
    pin_irq_sample();
#endif
#ifdef GD32_USART_TEST
    uart2_echo_start();
#endif
#ifdef GD32_I2C_EEPROM_TEST
    i2c_eeprom_sample();
#endif
#ifdef GD32_SPI_TEST
    spi_flash_id_sample();
#endif

    while (1)
    {
        rt_pin_write(LED1_PIN, PIN_HIGH);
        rt_thread_mdelay(500);
        rt_pin_write(LED1_PIN, PIN_LOW);
        rt_thread_mdelay(500);
    }
}

#ifdef GD32_USART_TEST
static struct rt_semaphore uart2_rx_sem;

static rt_err_t uart2_rx_indicate(rt_device_t dev, rt_size_t size)
{
    (void)dev;
    (void)size;
    rt_sem_release(&uart2_rx_sem);
    return RT_EOK;
}

static void uart2_echo_thread(void *parameter)
{
    rt_device_t dev = (rt_device_t)parameter;
    rt_uint8_t data[32];
    rt_ssize_t count;

    while (1)
    {
        while ((count = rt_device_read(dev, 0, data, sizeof(data))) > 0)
        {
            rt_device_write(dev, 0, data, (rt_size_t)count);
        }
        rt_sem_take(&uart2_rx_sem, RT_WAITING_FOREVER);
    }
}

static void uart2_echo_start(void)
{
    rt_device_t dev = rt_device_find("uart2");
    rt_thread_t thread;

    if (dev == RT_NULL || rt_sem_init(&uart2_rx_sem, "u2rx", 0, RT_IPC_FLAG_FIFO) != RT_EOK)
    {
        rt_kprintf("UART2 echo: initialization failed\n");
        return;
    }
    if (rt_device_open(dev, RT_DEVICE_FLAG_INT_RX) != RT_EOK)
    {
        goto detach_sem;
    }
    if (rt_device_set_rx_indicate(dev, uart2_rx_indicate) != RT_EOK)
    {
        goto close_device;
    }

    thread = rt_thread_create("u2echo", uart2_echo_thread, dev, 1024, 25, 10);
    if (thread != RT_NULL)
    {
        if (rt_thread_startup(thread) == RT_EOK)
        {
            rt_kprintf("UART2 echo ready: use a separate serial adapter; do not short TX/RX\n");
            return;
        }
        rt_thread_delete(thread);
    }
    rt_device_set_rx_indicate(dev, RT_NULL);
close_device:
    rt_device_close(dev);
detach_sem:
    rt_sem_detach(&uart2_rx_sem);
    rt_kprintf("UART2 echo: startup failed\n");
}
#endif /* GD32_USART_TEST */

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
#define EEPROM_ADDRESS      0x50
#define EEPROM_TEST_PAGE    0xF0
#define EEPROM_PAGE_SIZE    8

static rt_bool_t eeprom_read(struct rt_i2c_bus_device *bus, rt_uint8_t offset,
                             rt_uint8_t *data, rt_uint16_t length)
{
    struct rt_i2c_msg msgs[] = {
        { .addr = EEPROM_ADDRESS, .flags = RT_I2C_WR, .len = 1, .buf = &offset },
        { .addr = EEPROM_ADDRESS, .flags = RT_I2C_RD, .len = length, .buf = data },
    };

    /* Writing only the address pointer does not program the EEPROM. */
    return bus != RT_NULL && rt_i2c_transfer(bus, msgs, 2) == 2;
}

static void i2c_eeprom_sample(void)
{
    struct rt_i2c_bus_device *bus = rt_i2c_bus_device_find("hwi2c0");
    rt_uint8_t data;

    if (eeprom_read(bus, 0, &data, 1))
    {
        rt_kprintf("I2C0 AT24C02[0x00] = 0x%02x\n", (unsigned int)data);
    }
    else
    {
        rt_kprintf("I2C0 AT24C02 read failed\n");
    }
}

#ifdef RT_USING_FINSH
static rt_bool_t eeprom_write_test_page(struct rt_i2c_bus_device *bus, const rt_uint8_t *data)
{
    rt_uint8_t frame[1 + EEPROM_PAGE_SIZE];
    struct rt_i2c_msg msg = {
        .addr = EEPROM_ADDRESS, .flags = RT_I2C_WR, .len = sizeof(frame), .buf = frame,
    };
    rt_ssize_t result;

    frame[0] = EEPROM_TEST_PAGE;
    rt_memcpy(frame + 1, data, EEPROM_PAGE_SIZE);
    result = rt_i2c_transfer(bus, &msg, 1);
    rt_thread_mdelay(10);
    return result == 1;
}

static int i2c_eeprom_test(int argc, char **argv)
{
    struct rt_i2c_bus_device *bus;
    rt_uint8_t original[EEPROM_PAGE_SIZE], pattern[EEPROM_PAGE_SIZE], readback[EEPROM_PAGE_SIZE];
    rt_bool_t matched;
    int i;

    if (argc != 2 || rt_strcmp(argv[1], "confirm") != 0)
    {
        rt_kprintf("Usage: i2c_eeprom_test confirm (temporarily writes 0xF0-0xF7)\n");
        return -RT_EINVAL;
    }

    bus = rt_i2c_bus_device_find("hwi2c0");
    if (!eeprom_read(bus, EEPROM_TEST_PAGE, original, sizeof(original)))
    {
        rt_kprintf("I2C0 EEPROM test: backup read failed; nothing written\n");
        return -RT_ERROR;
    }
    rt_kprintf("EEPROM original [0xF0-0xF7]:");
    for (i = 0; i < EEPROM_PAGE_SIZE; i++)
    {
        pattern[i] = original[i] ^ 0xFF;
        rt_kprintf(" %02x", (unsigned int)original[i]);
    }
    rt_kprintf("\n");

    matched = eeprom_write_test_page(bus, pattern) &&
              eeprom_read(bus, EEPROM_TEST_PAGE, readback, sizeof(readback)) &&
              rt_memcmp(pattern, readback, sizeof(pattern)) == 0;

    /* A failed transfer may still have changed the page. Try to restore it. */
    eeprom_write_test_page(bus, original);
    if (!eeprom_read(bus, EEPROM_TEST_PAGE, readback, sizeof(readback)) ||
        rt_memcmp(original, readback, sizeof(original)) != 0)
    {
        rt_kprintf("I2C0 EEPROM test failed: restore not verified; keep the backup bytes above\n");
        return -RT_ERROR;
    }
    if (!matched)
    {
        rt_kprintf("I2C0 EEPROM test failed: write/read error; original page restored\n");
        return -RT_ERROR;
    }
    rt_kprintf("I2C0 EEPROM test passed: 8/8 bytes matched; original page restored\n");
    return RT_EOK;
}
MSH_CMD_EXPORT(i2c_eeprom_test, Test AT24C02 page write and restore);
#endif
#endif /* GD32_I2C_EEPROM_TEST */

#ifdef GD32_SPI_TEST
static struct rt_spi_device *spi_flash_id_sample(void)
{
    struct rt_spi_device *dev = (struct rt_spi_device *)rt_device_find("spi30");
    struct rt_spi_configuration cfg = {0};
    rt_uint8_t cmd = 0x9F;
    rt_uint8_t id[3] = {0};

    if (dev == RT_NULL)
    {
        if (rt_hw_spi_device_attach("spi3", "spi30", BSP_SPI3_FLASH_CS_PIN) != RT_EOK)
        {
            rt_kprintf("SPI3: cannot attach spi30\n");
            return RT_NULL;
        }
        dev = (struct rt_spi_device *)rt_device_find("spi30");
    }

    cfg.data_width = 8;
    cfg.mode = RT_SPI_MASTER | RT_SPI_MODE_0 | RT_SPI_MSB;
    cfg.max_hz = 1000000;
    if (dev == RT_NULL || rt_spi_configure(dev, &cfg) != RT_EOK ||
        rt_spi_send_then_recv(dev, &cmd, 1, id, sizeof(id)) != RT_EOK)
    {
        rt_kprintf("SPI3 GD25Q16 JEDEC ID read failed\n");
        return RT_NULL;
    }

    rt_kprintf("SPI3 GD25Q16 JEDEC ID: %02x %02x %02x\n",
               (unsigned int)id[0], (unsigned int)id[1], (unsigned int)id[2]);
    if (id[0] != 0xC8 || id[1] != 0x40 || id[2] != 0x15)
    {
        rt_kprintf("SPI3: unexpected GD25Q16 JEDEC ID\n");
        return RT_NULL;
    }
    return dev;
}

#if defined(RT_USING_FINSH) && !defined(RT_USING_SFUD)
#define FLASH_TEST_SECTOR_SIZE   4096U
#define FLASH_TEST_PAGE_SIZE     256U
#define GD25Q16_CAPACITY         0x200000U

static rt_bool_t spi_flash_parse_sector(const char *text, rt_uint32_t *address)
{
    rt_uint32_t value = 0;
    rt_uint32_t digits = 0;

    if (text[0] != '0' || (text[1] != 'x' && text[1] != 'X'))
    {
        return RT_FALSE;
    }
    for (text += 2; *text != '\0'; text++)
    {
        rt_uint32_t digit;

        if (++digits > 6)
        {
            return RT_FALSE;
        }
        if (*text >= '0' && *text <= '9')
            digit = (rt_uint32_t)(*text - '0');
        else if (*text >= 'a' && *text <= 'f')
            digit = (rt_uint32_t)(*text - 'a') + 10U;
        else if (*text >= 'A' && *text <= 'F')
            digit = (rt_uint32_t)(*text - 'A') + 10U;
        else
            return RT_FALSE;

        value = (value << 4) | digit;
    }
    if (digits == 0 || value > GD25Q16_CAPACITY - FLASH_TEST_SECTOR_SIZE ||
        (value % FLASH_TEST_SECTOR_SIZE) != 0)
    {
        return RT_FALSE;
    }

    *address = value;
    return RT_TRUE;
}

static void spi_flash_address_cmd(rt_uint8_t cmd[4], rt_uint8_t opcode, rt_uint32_t address)
{
    cmd[0] = opcode;
    cmd[1] = (rt_uint8_t)(address >> 16);
    cmd[2] = (rt_uint8_t)(address >> 8);
    cmd[3] = (rt_uint8_t)address;
}

static rt_err_t spi_flash_wait_ready(struct rt_spi_device *dev)
{
    const rt_uint8_t cmd = 0x05;
    rt_uint8_t status;
    rt_tick_t start = rt_tick_get();

    do
    {
        if (rt_spi_send_then_recv(dev, &cmd, 1, &status, 1) != RT_EOK)
        {
            return -RT_EIO;
        }
        if ((status & 0x01) == 0)
        {
            return RT_EOK;
        }
        rt_thread_mdelay(5);
    } while (rt_tick_get() - start < rt_tick_from_millisecond(2000));

    return -RT_ETIMEOUT;
}

static rt_bool_t spi_flash_sector_blank(struct rt_spi_device *dev, rt_uint32_t base, rt_uint8_t *buf)
{
    rt_uint32_t offset;
    rt_size_t i;

    for (offset = 0; offset < FLASH_TEST_SECTOR_SIZE; offset += FLASH_TEST_PAGE_SIZE)
    {
        rt_uint32_t address = base + offset;
        rt_uint8_t cmd[4];

        spi_flash_address_cmd(cmd, 0x03, address);
        rt_memset(buf, 0, FLASH_TEST_PAGE_SIZE);
        if (rt_spi_send_then_recv(dev, cmd, sizeof(cmd), buf, FLASH_TEST_PAGE_SIZE) != RT_EOK)
        {
            rt_kprintf("SPI3 Flash: data read failed at 0x%06x\n", (unsigned int)address);
            return RT_FALSE;
        }
        for (i = 0; i < FLASH_TEST_PAGE_SIZE; i++)
        {
            if (buf[i] != 0xFF)
            {
                rt_kprintf("SPI3 Flash: first non-blank byte at 0x%06x = 0x%02x\n",
                           (unsigned int)(address + i), (unsigned int)buf[i]);
                return RT_FALSE;
            }
        }
    }
    return RT_TRUE;
}

static int spi_flash_check(int argc, char **argv)
{
    struct rt_spi_device *dev;
    rt_uint32_t base;
    rt_uint8_t readback[FLASH_TEST_PAGE_SIZE];
    rt_err_t ret;

    if (argc != 2 || !spi_flash_parse_sector(argv[1], &base))
    {
        rt_kprintf("Usage: spi_flash_check <hex sector base: 0x000000-0x1FF000, 4 KiB aligned>\n");
        return -RT_EINVAL;
    }

    dev = spi_flash_id_sample();
    if (dev == RT_NULL)
    {
        return -RT_ERROR;
    }

    ret = spi_flash_wait_ready(dev);
    if (ret == -RT_ETIMEOUT)
    {
        rt_kprintf("SPI3 Flash: wait ready timed out\n");
        return ret;
    }
    if (ret != RT_EOK)
    {
        rt_kprintf("SPI3 Flash: status read failed\n");
        return ret;
    }
    if (!spi_flash_sector_blank(dev, base, readback))
    {
        return -RT_ERROR;
    }

    rt_kprintf("SPI3 Flash: sector 0x%06x-0x%06x is blank\n",
               (unsigned int)base, (unsigned int)(base + FLASH_TEST_SECTOR_SIZE - 1));
    return RT_EOK;
}
MSH_CMD_EXPORT(spi_flash_check, Check a GD25Q16 sector without writing);

static rt_bool_t spi_flash_write_enable(struct rt_spi_device *dev)
{
    const rt_uint8_t wren = 0x06, read_status = 0x05;
    rt_uint8_t status;

    return rt_spi_transfer(dev, &wren, RT_NULL, 1) == 1 &&
           rt_spi_send_then_recv(dev, &read_status, 1, &status, 1) == RT_EOK &&
           (status & 0x03) == 0x02;
}

static rt_bool_t spi_flash_erase_test_sector(struct rt_spi_device *dev, rt_uint32_t base)
{
    rt_uint8_t erase_cmd[4];

    spi_flash_address_cmd(erase_cmd, 0x20, base);
    return spi_flash_write_enable(dev) &&
           rt_spi_transfer(dev, erase_cmd, RT_NULL, sizeof(erase_cmd)) == sizeof(erase_cmd) &&
           spi_flash_wait_ready(dev) == RT_EOK;
}

static int spi_flash_test(int argc, char **argv)
{
    rt_uint8_t program_cmd[4], read_cmd[4];
    struct rt_spi_device *dev;
    rt_uint32_t base;
    rt_uint8_t pattern[FLASH_TEST_PAGE_SIZE], readback[FLASH_TEST_PAGE_SIZE];
    rt_bool_t matched;
    rt_size_t i;

    if (argc != 3 || !spi_flash_parse_sector(argv[1], &base) || rt_strcmp(argv[2], "confirm") != 0)
    {
        rt_kprintf("Usage: spi_flash_test <4 KiB aligned hex sector base> confirm\n");
        return -RT_EINVAL;
    }
    if (base == 0)
    {
        rt_kprintf("SPI3 Flash test refused: sector zero is protected by this sample\n");
        return -RT_EINVAL;
    }

    dev = spi_flash_id_sample();
    if (dev == RT_NULL || spi_flash_wait_ready(dev) != RT_EOK ||
        !spi_flash_sector_blank(dev, base, readback))
    {
        rt_kprintf("SPI3 Flash test refused: cannot establish that the sector is blank\n");
        return -RT_ERROR;
    }
    if (!spi_flash_erase_test_sector(dev, base) || !spi_flash_sector_blank(dev, base, readback))
    {
        rt_kprintf("SPI3 Flash test failed: initial erase not verified\n");
        return -RT_ERROR;
    }

    spi_flash_address_cmd(program_cmd, 0x02, base);
    spi_flash_address_cmd(read_cmd, 0x03, base);
    for (i = 0; i < sizeof(pattern); i++)
    {
        pattern[i] = (rt_uint8_t)i;
    }
    matched = spi_flash_write_enable(dev) &&
              rt_spi_send_then_send(dev, program_cmd, sizeof(program_cmd), pattern, sizeof(pattern)) == RT_EOK &&
              spi_flash_wait_ready(dev) == RT_EOK &&
              rt_spi_send_then_recv(dev, read_cmd, sizeof(read_cmd), readback, sizeof(readback)) == RT_EOK &&
              rt_memcmp(pattern, readback, sizeof(pattern)) == 0;

    /* Verify the final erase returns the initially blank sector to all 0xFF. */
    if (spi_flash_wait_ready(dev) != RT_EOK || !spi_flash_erase_test_sector(dev, base) ||
        !spi_flash_sector_blank(dev, base, readback))
    {
        rt_kprintf("SPI3 Flash test failed: cleanup erase not verified\n");
        return -RT_ERROR;
    }
    if (!matched)
    {
        rt_kprintf("SPI3 Flash test failed: write/read error; sector blank again\n");
        return -RT_ERROR;
    }
    rt_kprintf("SPI3 Flash test passed: 256/256 bytes matched; sector blank again\n");
    return RT_EOK;
}
MSH_CMD_EXPORT(spi_flash_test, Test GD25Q16 sector erase and page program);
#endif /* RT_USING_FINSH && !RT_USING_SFUD */
#endif /* GD32_SPI_TEST */