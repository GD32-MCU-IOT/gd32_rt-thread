/*
 * Copyright (c) 2006-2026 RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-12-08     RT-Thread    first implementation for GD32H77DI-EVAL
 */

#include <stdint.h>
#include <rthw.h>
#include <rtthread.h>
#include <board.h>

#ifdef BSP_USING_EMMC
#include "drv_emmc_h7.h"
#endif
#ifdef BSP_USING_SD
#include "drv_sd_h7.h"
#endif
#ifdef BSP_USING_OSPI
#include "drv_ospi.h"
#endif
#ifdef RT_USING_ADC
#include "drv_adc.h"
#endif

#ifdef RT_USING_I2C
/**
  * @brief  This function initializes the i2c pin.
  * @param  i2c
  * @retval None
  */
void gd32_i2c_gpio_init(const struct gd32_i2c_bus *i2c)
{
    /* enable I2C clock */
    rcu_periph_clock_enable(i2c->i2c_clk);

    switch (i2c->i2c_periph) {
#ifdef BSP_USING_HARD_I2C0
    case I2C0:
        /* enable I2C clock */
        rcu_periph_clock_enable(RCU_GPIOB);

        /* GPIO pin configuration: PB6(SCL), PB7(SDA) */
        gpio_af_set(GPIOB, GPIO_AF_4, GPIO_PIN_6);
        gpio_af_set(GPIOB, GPIO_AF_4, GPIO_PIN_7);
        gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_6);
        gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_7);
        gpio_output_options_set(GPIOB, GPIO_OTYPE_OD, GPIO_OSPEED_60MHZ, GPIO_PIN_6);
        gpio_output_options_set(GPIOB, GPIO_OTYPE_OD, GPIO_OSPEED_60MHZ, GPIO_PIN_7);
        break;
#endif
#ifdef BSP_USING_HARD_I2C1
    case I2C1:
        /* enable I2C clock */
        rcu_periph_clock_enable(RCU_GPIOH);

        /* GPIO pin configuration: PH4(SCL), PH5(SDA) */
        gpio_af_set(GPIOH, GPIO_AF_4, GPIO_PIN_4);
        gpio_af_set(GPIOH, GPIO_AF_4, GPIO_PIN_5);
        gpio_mode_set(GPIOH, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_4);
        gpio_mode_set(GPIOH, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_5);
        gpio_output_options_set(GPIOH, GPIO_OTYPE_OD, GPIO_OSPEED_60MHZ, GPIO_PIN_4);
        gpio_output_options_set(GPIOH, GPIO_OTYPE_OD, GPIO_OSPEED_60MHZ, GPIO_PIN_5);
        break;
#endif
#ifdef BSP_USING_HARD_I2C2
    case I2C2:
        /* enable I2C clock */
        rcu_periph_clock_enable(RCU_GPIOA);
        rcu_periph_clock_enable(RCU_GPIOC);

        /* GPIO pin configuration: PA8(SCL), PC9(SDA) */
        gpio_af_set(GPIOA, GPIO_AF_4, GPIO_PIN_8);
        gpio_af_set(GPIOC, GPIO_AF_4, GPIO_PIN_9);
        gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_8);
        gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_9);
        gpio_output_options_set(GPIOA, GPIO_OTYPE_OD, GPIO_OSPEED_60MHZ, GPIO_PIN_8);
        gpio_output_options_set(GPIOC, GPIO_OTYPE_OD, GPIO_OSPEED_60MHZ, GPIO_PIN_9);
        break;
#endif
#ifdef BSP_USING_HARD_I2C3
    case I2C3:
        /* enable I2C clock */
        rcu_periph_clock_enable(RCU_GPIOH);

        /* GPIO pin configuration: PH11(SCL), PH12(SDA) */
        gpio_af_set(GPIOH, GPIO_AF_4, GPIO_PIN_11);
        gpio_af_set(GPIOH, GPIO_AF_4, GPIO_PIN_12);
        gpio_mode_set(GPIOH, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_11);
        gpio_mode_set(GPIOH, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_12);
        gpio_output_options_set(GPIOH, GPIO_OTYPE_OD, GPIO_OSPEED_60MHZ, GPIO_PIN_11);
        gpio_output_options_set(GPIOH, GPIO_OTYPE_OD, GPIO_OSPEED_60MHZ, GPIO_PIN_12);
        break;
#endif
    default:
        rt_kprintf("invalid I2C peripheral. \r\n");
        break;
    }
}
#endif

#ifdef RT_USING_SPI
/**
 * @brief SPI GPIO Initialization for GD32H77DI-EVAL
 * @param gd32_spi: SPI BUS
 * @retval None
 */
void gd32_spi_init(struct gd32_spi *gd32_spi)
{
    /* enable SPI clock */
    rcu_periph_clock_enable(gd32_spi->spi_clk);

    switch (gd32_spi->spi_periph) {
#ifdef BSP_USING_SPI0
    case SPI0:
        /* enable GPIO clock */
        rcu_periph_clock_enable(RCU_GPIOA);

        /* GPIO pin configuration: PA5(SCK), PA6(MISO), PA7(MOSI) */
        gpio_af_set(GPIOA, GPIO_AF_5, GPIO_PIN_5);
        gpio_af_set(GPIOA, GPIO_AF_5, GPIO_PIN_6);
        gpio_af_set(GPIOA, GPIO_AF_5, GPIO_PIN_7);

        gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_5);
        gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_6);
        gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_7);

        gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_5);
        gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_6);
        gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_7);
        break;
#endif
#ifdef BSP_USING_SPI1
    case SPI1:
        /* enable GPIO clock */
        rcu_periph_clock_enable(RCU_GPIOI);

        /* GPIO pin configuration: PI1(SCK), PI2(MISO), PI3(MOSI) */
        gpio_af_set(GPIOI, GPIO_AF_5, GPIO_PIN_1);
        gpio_af_set(GPIOI, GPIO_AF_5, GPIO_PIN_2);
        gpio_af_set(GPIOI, GPIO_AF_5, GPIO_PIN_3);

        gpio_mode_set(GPIOI, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_1);
        gpio_mode_set(GPIOI, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_2);
        gpio_mode_set(GPIOI, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_3);

        gpio_output_options_set(GPIOI, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_1);
        gpio_output_options_set(GPIOI, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_2);
        gpio_output_options_set(GPIOI, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_3);
        break;
#endif
#ifdef BSP_USING_SPI2
    case SPI2:
        /* enable GPIO clock */
        rcu_periph_clock_enable(RCU_GPIOB);

        /* GPIO pin configuration: PB3(SCK), PB4(MISO), PB5(MOSI) */
        gpio_af_set(GPIOB, GPIO_AF_6, GPIO_PIN_3);
        gpio_af_set(GPIOB, GPIO_AF_6, GPIO_PIN_4);
        gpio_af_set(GPIOB, GPIO_AF_7, GPIO_PIN_5);

        gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_3);
        gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_4);
        gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_5);

        gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_3);
        gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_4);
        gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_5);
        break;
#endif
#ifdef BSP_USING_SPI3
    case SPI3:
        /* enable GPIO clock */
        rcu_periph_clock_enable(RCU_GPIOE);

        /* GD32H77DI-EVAL SPI Flash GPIO configuration:
         * PE3 - SCK  (AF5)
         * PE5 - MISO (AF5)
         * PE6 - MOSI (AF5)
         * PE4 - CS   (handled by rt_hw_spi_device_attach as GPIO)
         */
        gpio_af_set(GPIOE, GPIO_AF_5, GPIO_PIN_3);
        gpio_af_set(GPIOE, GPIO_AF_5, GPIO_PIN_5);
        gpio_af_set(GPIOE, GPIO_AF_5, GPIO_PIN_6);

        gpio_mode_set(GPIOE, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_3);
        gpio_mode_set(GPIOE, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_5);
        gpio_mode_set(GPIOE, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_6);

        gpio_output_options_set(GPIOE, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_3);
        gpio_output_options_set(GPIOE, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_5);
        gpio_output_options_set(GPIOE, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_6);

        rt_kprintf("SPI3 GPIO initialized: PE3(SCK), PE5(MISO), PE6(MOSI)\n");
        break;
#endif
#ifdef BSP_USING_SPI4
    case SPI4:
        /* enable GPIO clock */
        rcu_periph_clock_enable(RCU_GPIOF);

        /* GPIO pin configuration: PF7(SCK), PF8(MISO), PF9(MOSI) */
        gpio_af_set(GPIOF, GPIO_AF_5, GPIO_PIN_7);
        gpio_af_set(GPIOF, GPIO_AF_5, GPIO_PIN_8);
        gpio_af_set(GPIOF, GPIO_AF_5, GPIO_PIN_9);

        gpio_mode_set(GPIOF, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_7);
        gpio_mode_set(GPIOF, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_8);
        gpio_mode_set(GPIOF, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_9);

        gpio_output_options_set(GPIOF, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_7);
        gpio_output_options_set(GPIOF, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_8);
        gpio_output_options_set(GPIOF, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_9);
        break;
#endif
#ifdef BSP_USING_SPI5
    case SPI5:
        /* enable GPIO clock */
        rcu_periph_clock_enable(RCU_GPIOG);

        /* GPIO pin configuration: PG12(SCK), PG13(MISO), PG14(MOSI) */
        gpio_af_set(GPIOG, GPIO_AF_5, GPIO_PIN_12);
        gpio_af_set(GPIOG, GPIO_AF_5, GPIO_PIN_13);
        gpio_af_set(GPIOG, GPIO_AF_5, GPIO_PIN_14);

        gpio_mode_set(GPIOG, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_12);
        gpio_mode_set(GPIOG, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_13);
        gpio_mode_set(GPIOG, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_14);

        gpio_output_options_set(GPIOG, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_12);
        gpio_output_options_set(GPIOG, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_13);
        gpio_output_options_set(GPIOG, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_14);
        break;
#endif
    default:
        rt_kprintf("invalid SPI peripheral. \r\n");
        break;
    }
}
#endif

#if defined RT_USING_SERIAL
/**
 * @brief UART GPIO Initialization for GD32H77DI-EVAL
 * @param uart: UART handle pointer
 * @retval None
 */
void gd32_uart_gpio_init(struct gd32_uart *uart)
{
    /* enable USART clock */
    rcu_periph_clock_enable(uart->uart_clk);

    switch (uart->uart_periph) {
#ifdef BSP_USING_UART0
    case USART0:
        /* enable UART clock */
        rcu_periph_clock_enable(RCU_GPIOB);

        /* GPIO pin configuration: PB6(TX), PB7(RX) */
        gpio_af_set(GPIOB, GPIO_AF_7, GPIO_PIN_6);
        gpio_af_set(GPIOB, GPIO_AF_7, GPIO_PIN_7);

        gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_6);
        gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_7);
        gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_6);
        gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_7);
        break;
#endif
#ifdef BSP_USING_UART1
    case USART1:
        /* enable UART clock */
        rcu_periph_clock_enable(RCU_GPIOA);

        /* GPIO pin configuration: PA2(TX), PA3(RX) */
        gpio_af_set(GPIOA, GPIO_AF_7, GPIO_PIN_2);
        gpio_af_set(GPIOA, GPIO_AF_7, GPIO_PIN_3);

        gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_2);
        gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_3);

        gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_2);
        gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_3);
        break;
#endif
#ifdef BSP_USING_UART2
    case USART2:
        /* enable UART clock */
        rcu_periph_clock_enable(RCU_GPIOB);

        /* GPIO pin configuration: PB10(TX), PB11(RX) */
        gpio_af_set(GPIOB, GPIO_AF_7, GPIO_PIN_10);
        gpio_af_set(GPIOB, GPIO_AF_7, GPIO_PIN_11);

        gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_10);
        gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_11);

        gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_10);
        gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_11);
        break;
#endif
#ifdef BSP_USING_UART3
    case UART3:
        /* enable UART clock */
        rcu_periph_clock_enable(RCU_GPIOC);

        /* GPIO pin configuration: PC10(TX), PC11(RX) */
        gpio_af_set(GPIOC, GPIO_AF_8, GPIO_PIN_10);
        gpio_af_set(GPIOC, GPIO_AF_8, GPIO_PIN_11);

        gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_10);
        gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_11);

        gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_10);
        gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_11);
        break;
#endif
#ifdef BSP_USING_UART4
    case UART4:
        /* enable UART clock */
        rcu_periph_clock_enable(RCU_GPIOC);
        rcu_periph_clock_enable(RCU_GPIOD);

        /* GPIO pin configuration: PC12(TX), PD2(RX) */
        gpio_af_set(GPIOC, GPIO_AF_8, GPIO_PIN_12);
        gpio_af_set(GPIOD, GPIO_AF_8, GPIO_PIN_2);

        gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_12);
        gpio_mode_set(GPIOD, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_2);

        gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_12);
        gpio_output_options_set(GPIOD, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_2);
        break;
#endif
#ifdef BSP_USING_UART5
    case USART5:
        /* enable UART clock */
        rcu_periph_clock_enable(RCU_GPIOC);

        /* GPIO pin configuration: PC6(TX), PC7(RX) */
        gpio_af_set(GPIOC, GPIO_AF_7, GPIO_PIN_6);
        gpio_af_set(GPIOC, GPIO_AF_7, GPIO_PIN_7);

        gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_6);
        gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_7);

        gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_6);
        gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_7);
        break;
#endif
#ifdef BSP_USING_UART6
    case UART6:
        /* enable UART clock */
        rcu_periph_clock_enable(RCU_GPIOE);

        /* GPIO pin configuration: PE7(TX), PE8(RX) */
        gpio_af_set(GPIOE, GPIO_AF_7, GPIO_PIN_7);
        gpio_af_set(GPIOE, GPIO_AF_7, GPIO_PIN_8);

        gpio_mode_set(GPIOE, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_7);
        gpio_mode_set(GPIOE, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_8);

        gpio_output_options_set(GPIOE, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_7);
        gpio_output_options_set(GPIOE, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_8);
        break;
#endif
#ifdef BSP_USING_UART7
    case UART7:
        /* enable UART clock */
        rcu_periph_clock_enable(RCU_GPIOE);

        /* GPIO pin configuration: PE0(TX), PE1(RX) */
        gpio_af_set(GPIOE, GPIO_AF_8, GPIO_PIN_0);
        gpio_af_set(GPIOE, GPIO_AF_8, GPIO_PIN_1);

        gpio_mode_set(GPIOE, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_0);
        gpio_mode_set(GPIOE, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_1);

        gpio_output_options_set(GPIOE, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_0);
        gpio_output_options_set(GPIOE, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_1);
        break;
#endif
    default:
        rt_kprintf("invalid UART peripheral. \r\n");
        break;
    }

    NVIC_SetPriority(uart->irqn, 0);
    NVIC_EnableIRQ(uart->irqn);
}
#endif

#if defined BSP_USING_ETH
/*!
    \brief      configures the ENET GPIO
    \param[in]  none
    \param[out] none
    \retval     none
*/
void gd32_enet_gpio_config(void)
{
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_GPIOD);
    rcu_periph_clock_enable(RCU_GPIOE);
    rcu_periph_clock_enable(RCU_GPIOG);
    rcu_periph_clock_enable(RCU_GPIOH);

    /* enable SYSCFG clock */
    rcu_periph_clock_enable(RCU_SYSCFG);

    syscfg_enet_phy_interface_config(ENET0, SYSCFG_ENET_PHY_RMII);

    /* PA1: ETH_RMII_REF_CLK */
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_1);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_1);

    /* PA2: ETH_MDIO */
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_2);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_2);

    /* PA7: ETH_RMII_CRS_DV */
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_7);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_7);

    gpio_af_set(GPIOA, GPIO_AF_11, GPIO_PIN_1);
    gpio_af_set(GPIOA, GPIO_AF_11, GPIO_PIN_2);
    gpio_af_set(GPIOA, GPIO_AF_11, GPIO_PIN_7);

    /* PG11: ETH_RMII_TX_EN */
    gpio_mode_set(GPIOG, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_11);
    gpio_output_options_set(GPIOG, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_11);

    /* PB12: ETH_RMII_TXD0 */
    gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_12);
    gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_12);

    /* PG12: ETH_RMII_TXD1 */
    gpio_mode_set(GPIOG, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_12);
    gpio_output_options_set(GPIOG, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_12);

    gpio_af_set(GPIOG, GPIO_AF_11, GPIO_PIN_11);
    gpio_af_set(GPIOB, GPIO_AF_11, GPIO_PIN_12);
    gpio_af_set(GPIOG, GPIO_AF_11, GPIO_PIN_12);

    /* PC1: ETH_MDC */
    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_1);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_1);

    /* PC4: ETH_RMII_RXD0 */
    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_4);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_4);

    /* PC5: ETH_RMII_RXD1 */
    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_5);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_5);

    gpio_af_set(GPIOC, GPIO_AF_11, GPIO_PIN_1);
    gpio_af_set(GPIOC, GPIO_AF_11, GPIO_PIN_4);
    gpio_af_set(GPIOC, GPIO_AF_11, GPIO_PIN_5);
}


void gd32_enet1_gpio_init(void)
{
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_GPIOD);
    rcu_periph_clock_enable(RCU_GPIOE);
    rcu_periph_clock_enable(RCU_GPIOG);
    rcu_periph_clock_enable(RCU_GPIOH);


    /* enable SYSCFG clock */
    rcu_periph_clock_enable(RCU_SYSCFG);

    syscfg_enet_phy_interface_config(ENET1, SYSCFG_ENET_PHY_RMII);


    /* PD4: ETH1_RMII_RXD0 */
    gpio_mode_set(GPIOD, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_4);
    gpio_output_options_set(GPIOD, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_4);
    gpio_af_set(GPIOD, GPIO_AF_9, GPIO_PIN_4);

    /* PD5: ETH1_RMII_RXD1 */
    gpio_mode_set(GPIOD, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_5);
    gpio_output_options_set(GPIOD, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_5);
    gpio_af_set(GPIOD, GPIO_AF_6, GPIO_PIN_5);

    /* PD2: ETH1_RMII_CRS_DV */
    gpio_mode_set(GPIOD, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_2);
    gpio_output_options_set(GPIOD, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_2);
    gpio_af_set(GPIOD, GPIO_AF_6, GPIO_PIN_2);

    /* PC12: ETH1_RMII_REF_CLK */
    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_12);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_12);
    gpio_af_set(GPIOC, GPIO_AF_3, GPIO_PIN_12);

    /* PC6: ETH1_MDIO */
    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_6);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_6);
    gpio_af_set(GPIOC, GPIO_AF_6, GPIO_PIN_6);

    /* PG6: ETH1_MDC */
    gpio_mode_set(GPIOG, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_6);
    gpio_output_options_set(GPIOG, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_6);
    gpio_af_set(GPIOG, GPIO_AF_6, GPIO_PIN_6);

    /* PC7: ETH1_RMII_TX_EN */
    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_7);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_7);
    gpio_af_set(GPIOC, GPIO_AF_0, GPIO_PIN_7);

    /* PG13: ETH1_RMII_TXD0 */
    gpio_mode_set(GPIOG, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_13);
    gpio_output_options_set(GPIOG, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_13);
    gpio_af_set(GPIOG, GPIO_AF_6, GPIO_PIN_13);

    /* PG14: ETH1_RMII_TXD1 */
    gpio_mode_set(GPIOG, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_14);
    gpio_output_options_set(GPIOG, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_14);
    gpio_af_set(GPIOG, GPIO_AF_6, GPIO_PIN_14);

}

#endif

#ifdef BSP_USING_SD
/**
 * @brief SD card (SDIO0) GPIO Initialization for GD32H77DI-EVAL
 *        Overrides the rt_weak sdio_gpio_config() in drv_sd_h7.c.
 *        Pin mapping (4-bit):
 *          CLK : PC12    CMD : PD2
 *          D0  : PC8     D1  : PC9     D2  : PC10    D3  : PC11
 * @retval None
 */
void sdio_gpio_config(void)
{
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_GPIOD);

    /* SDIO_DAT0(PC8), DAT1(PC9), DAT2(PC10), DAT3(PC11), CLK(PC12) */
    gpio_af_set(GPIOC, GPIO_AF_12, GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12);
    gpio_af_set(GPIOD, GPIO_AF_12, GPIO_PIN_2);

    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11);

    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_12);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_12);

    /* SDIO_CMD(PD2) */
    gpio_mode_set(GPIOD, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_2);
    gpio_output_options_set(GPIOD, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_2);
}
#endif /* BSP_USING_SD */

#ifdef BSP_USING_EMMC
/**
 * @brief eMMC (SDIO0) GPIO Initialization for GD32H77DI-EVAL
 *        Overrides the rt_weak sdio_gpio_config() in drv_emmc_h7.c.
 *        Pin mapping:
 *          CLK : PC12    CMD : PD2
 *          D0  : PC8     D1  : PC9     D2  : PC10    D3  : PC11
 *          D4  : PB8     D5  : PB9     D6  : PC6     D7  : PC7  (8-bit only)
 * @retval None
 */
void sdio_gpio_config(void)
{
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_GPIOD);

    /* SDIO_DAT0(PC8), DAT1(PC9), DAT2(PC10), DAT3(PC11), CLK(PC12) */
    gpio_af_set(GPIOC, GPIO_AF_12, GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12);
    gpio_af_set(GPIOD, GPIO_AF_12, GPIO_PIN_2);

    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11);

    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_12);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_12);

    /* SDIO_CMD(PD2) */
    gpio_mode_set(GPIOD, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_2);
    gpio_output_options_set(GPIOD, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_2);

#if (EMMC_BUSWIDTH == 8)
    /* D4(PB8), D5(PB9) */
    gpio_af_set(GPIOB, GPIO_AF_12, GPIO_PIN_8 | GPIO_PIN_9);
    gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_8 | GPIO_PIN_9);
    gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_8 | GPIO_PIN_9);

    /* D6(PC6), D7(PC7) */
    gpio_af_set(GPIOC, GPIO_AF_12, GPIO_PIN_6 | GPIO_PIN_7);
    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_6 | GPIO_PIN_7);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_6 | GPIO_PIN_7);
#endif
}
#endif /* BSP_USING_EMMC */

#ifdef RT_USING_PWM
rt_err_t gd32_pwm_gpio_init(rt_uint32_t timer_periph, rt_uint8_t channel_mask)
{
    switch (timer_periph)
    {
#ifdef BSP_USING_PWM0
    case TIMER0:
        if ((channel_mask & (1U << 0)) != 0U)
        {
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_8);
            gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_8);
            gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_8);
        }
        if ((channel_mask & (1U << 1)) != 0U)
        {
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_9);
            gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_9);
            gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_9);
        }
        if ((channel_mask & (1U << 2)) != 0U)
        {
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_10);
            gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_10);
            gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_10);
        }
        if ((channel_mask & (1U << 3)) != 0U)
        {
            /* TIMER0_CH3=PC7, AF1
             * WARNING: Due to pin sharing conflict, PWM0 channel4 and PWM7 channel2 cannot be enabled simultaneously.
             * PC7 is also connected to ENET1_RMII_TX_EN on this board. */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_af_set(GPIOC, GPIO_AF_1, GPIO_PIN_7);
            gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_7);
            gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_7);
        }
        return RT_EOK;
#endif

#ifdef BSP_USING_PWM2
    case TIMER2:
        if ((channel_mask & (1U << 0)) != 0U)
        {
            /* TIMER2_CH0=PB4, AF2
             * WARNING: PB4 is also connected to USBFS_C (JP16) on this board. */
            rcu_periph_clock_enable(RCU_GPIOB);
            gpio_af_set(GPIOB, GPIO_AF_2, GPIO_PIN_4);
            gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_4);
            gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_4);
        }
        if ((channel_mask & (1U << 1)) != 0U)
        {
            /* TIMER2_CH1=PB5, AF2
             * WARNING: PB5 is also connected to CAN1_RX (JP6) on this board. */
            rcu_periph_clock_enable(RCU_GPIOB);
            gpio_af_set(GPIOB, GPIO_AF_2, GPIO_PIN_5);
            gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_5);
            gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_5);
        }
        if ((channel_mask & (1U << 2)) != 0U)
        {
            /* TIMER2_CH2=PB0, AF2
             * WARNING: PB0 is also connected to HPDF_CKOUT (JP2) on this board. */
            rcu_periph_clock_enable(RCU_GPIOB);
            gpio_af_set(GPIOB, GPIO_AF_2, GPIO_PIN_0);
            gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_0);
            gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_0);
        }
        if ((channel_mask & (1U << 3)) != 0U)
        {
            /* TIMER2_CH3=PB1, AF2
             * WARNING: PB1 is also connected to HPDF_DATA1 (JP1) on this board. */
            rcu_periph_clock_enable(RCU_GPIOB);
            gpio_af_set(GPIOB, GPIO_AF_2, GPIO_PIN_1);
            gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_1);
            gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_1);
        }
        return RT_EOK;
#endif

#ifdef BSP_USING_PWM7
    case TIMER7:
        if ((channel_mask & (1U << 0)) != 0U)
        {
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_af_set(GPIOC, GPIO_AF_3, GPIO_PIN_6);
            gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_6);
            gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_6);
        }
        if ((channel_mask & (1U << 1)) != 0U)
        {
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_af_set(GPIOC, GPIO_AF_3, GPIO_PIN_7);
            gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_7);
            gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_7);
        }
        if ((channel_mask & (1U << 2)) != 0U)
        {
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_af_set(GPIOC, GPIO_AF_3, GPIO_PIN_8);
            gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_8);
            gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_8);
        }
        if ((channel_mask & (1U << 3)) != 0U)
        {
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_af_set(GPIOC, GPIO_AF_3, GPIO_PIN_9);
            gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_9);
            gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_9);
        }
        return RT_EOK;
#endif

#ifdef BSP_USING_PWM14
    case TIMER14:
        if ((channel_mask & (1U << 0)) != 0U)
        {
            /* TIMER14_CH0=PE9, AF6
             * WARNING: PE9 is also connected to SDRAM (EXMC_D6) on this board. */
            rcu_periph_clock_enable(RCU_GPIOE);
            gpio_af_set(GPIOE, GPIO_AF_6, GPIO_PIN_9);
            gpio_mode_set(GPIOE, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_9);
            gpio_output_options_set(GPIOE, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_9);
        }
        if ((channel_mask & (1U << 1)) != 0U)
        {
            /* TIMER14_CH1=PE10, AF6
             * WARNING: PE10 is also connected to SDRAM (EXMC_D7) on this board. */
            rcu_periph_clock_enable(RCU_GPIOE);
            gpio_af_set(GPIOE, GPIO_AF_6, GPIO_PIN_10);
            gpio_mode_set(GPIOE, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_10);
            gpio_output_options_set(GPIOE, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_10);
        }
        return RT_EOK;
#endif

#ifdef BSP_USING_PWM15
    case TIMER15:
        if ((channel_mask & (1U << 0)) != 0U)
        {
            /* TIMER15_CH0=PB8, AF1
             * WARNING: Due to pin sharing conflict, PWM15 channel1 and eMMC D4 cannot be enabled simultaneously. */
            rcu_periph_clock_enable(RCU_GPIOB);
            gpio_af_set(GPIOB, GPIO_AF_1, GPIO_PIN_8);
            gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_8);
            gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_8);
        }
        return RT_EOK;
#endif

#ifdef BSP_USING_PWM16
    case TIMER16:
        if ((channel_mask & (1U << 0)) != 0U)
        {
            /* TIMER16_CH0=PB9, AF1
             * WARNING: Due to pin sharing conflict, PWM16 channel1 and eMMC D5 cannot be enabled simultaneously.
             *          PB9 net is adjacent to T_Reset on the schematic, verify with a scope if in doubt. */
            rcu_periph_clock_enable(RCU_GPIOB);
            gpio_af_set(GPIOB, GPIO_AF_1, GPIO_PIN_9);
            gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_9);
            gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_60MHZ, GPIO_PIN_9);
        }
        return RT_EOK;
#endif

    default:
        return -RT_EINVAL;
    }
}
#endif

#ifdef RT_USING_ADC
/**
 * @brief ADC GPIO Initialization for GD32H77DI-EVAL
 * @note  Channel 0/1 (Pxy_C dedicated analog pads) and internal channels are not supported.
 * @param adc_periph: ADCx
 * @param channel: ADC channel
 * @retval RT_EOK on success, -RT_EINVAL if the channel has no external pin
 */
rt_err_t gd32_adc_gpio_init(rt_uint32_t adc_periph, rt_int8_t channel)
{
    switch (adc_periph) {
#ifdef BSP_USING_ADC0
    case ADC0:
        switch (channel) {
        case 2:
            /* GPIO pin configuration: PF11(ADC0_IN2) */
            rcu_periph_clock_enable(RCU_GPIOF);
            gpio_mode_set(GPIOF, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_11);
            break;
        case 3:
            /* GPIO pin configuration: PA6(ADC0_IN3) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_6);
            break;
        case 4:
            /* GPIO pin configuration: PC4(ADC0_IN4) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_4);
            break;
        case 5:
            /* GPIO pin configuration: PB1(ADC0_IN5) */
            rcu_periph_clock_enable(RCU_GPIOB);
            gpio_mode_set(GPIOB, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_1);
            break;
        case 6:
            /* GPIO pin configuration: PF12(ADC0_IN6) */
            rcu_periph_clock_enable(RCU_GPIOF);
            gpio_mode_set(GPIOF, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_12);
            break;
        case 7:
            /* GPIO pin configuration: PA7(ADC0_IN7) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_7);
            break;
        case 8:
            /* GPIO pin configuration: PC5(ADC0_IN8) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_5);
            break;
        case 9:
            /* GPIO pin configuration: PB0(ADC0_IN9) */
            rcu_periph_clock_enable(RCU_GPIOB);
            gpio_mode_set(GPIOB, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_0);
            break;
        case 10:
            /* GPIO pin configuration: PC0(ADC0_IN10) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_0);
            break;
        case 11:
            /* GPIO pin configuration: PC1(ADC0_IN11) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_1);
            break;
        case 12:
            /* GPIO pin configuration: PC2(ADC0_IN12) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_2);
            break;
        case 13:
            /* GPIO pin configuration: PC3(ADC0_IN13) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_3);
            break;
        case 14:
            /* GPIO pin configuration: PA2(ADC0_IN14) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_2);
            break;
        case 15:
            /* GPIO pin configuration: PA3(ADC0_IN15) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_3);
            break;
        case 16:
            /* GPIO pin configuration: PA0(ADC0_IN16) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_0);
            break;
        case 17:
            /* GPIO pin configuration: PA1(ADC0_IN17) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_1);
            break;
        case 18:
            /* GPIO pin configuration: PA4(ADC0_IN18) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_4);
            break;
        case 19:
            /* GPIO pin configuration: PA5(ADC0_IN19) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_5);
            break;
        default:
            return -RT_EINVAL;
        }
        break;
#endif
#ifdef BSP_USING_ADC1
    case ADC1:
        switch (channel) {
        case 2:
            /* GPIO pin configuration: PF13(ADC1_IN2) */
            rcu_periph_clock_enable(RCU_GPIOF);
            gpio_mode_set(GPIOF, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_13);
            break;
        case 3:
            /* GPIO pin configuration: PA6(ADC1_IN3) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_6);
            break;
        case 4:
            /* GPIO pin configuration: PC4(ADC1_IN4) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_4);
            break;
        case 5:
            /* GPIO pin configuration: PB1(ADC1_IN5) */
            rcu_periph_clock_enable(RCU_GPIOB);
            gpio_mode_set(GPIOB, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_1);
            break;
        case 6:
            /* GPIO pin configuration: PF14(ADC1_IN6) */
            rcu_periph_clock_enable(RCU_GPIOF);
            gpio_mode_set(GPIOF, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_14);
            break;
        case 7:
            /* GPIO pin configuration: PA7(ADC1_IN7) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_7);
            break;
        case 8:
            /* GPIO pin configuration: PC5(ADC1_IN8) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_5);
            break;
        case 9:
            /* GPIO pin configuration: PB0(ADC1_IN9) */
            rcu_periph_clock_enable(RCU_GPIOB);
            gpio_mode_set(GPIOB, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_0);
            break;
        case 10:
            /* GPIO pin configuration: PC0(ADC1_IN10) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_0);
            break;
        case 11:
            /* GPIO pin configuration: PC1(ADC1_IN11) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_1);
            break;
        case 12:
            /* GPIO pin configuration: PC2(ADC1_IN12) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_2);
            break;
        case 13:
            /* GPIO pin configuration: PC3(ADC1_IN13) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_3);
            break;
        case 14:
            /* GPIO pin configuration: PA2(ADC1_IN14) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_2);
            break;
        case 15:
            /* GPIO pin configuration: PA3(ADC1_IN15) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_3);
            break;
        case 18:
            /* GPIO pin configuration: PA4(ADC1_IN18) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_4);
            break;
        case 19:
            /* GPIO pin configuration: PA5(ADC1_IN19) */
            rcu_periph_clock_enable(RCU_GPIOA);
            gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_5);
            break;
        default:
            return -RT_EINVAL;
        }
        break;
#endif
#ifdef BSP_USING_ADC2
    case ADC2:
        switch (channel) {
        case 2:
            /* GPIO pin configuration: PF9(ADC2_IN2) */
            rcu_periph_clock_enable(RCU_GPIOF);
            gpio_mode_set(GPIOF, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_9);
            break;
        case 3:
            /* GPIO pin configuration: PF7(ADC2_IN3) */
            rcu_periph_clock_enable(RCU_GPIOF);
            gpio_mode_set(GPIOF, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_7);
            break;
        case 4:
            /* GPIO pin configuration: PF5(ADC2_IN4) */
            rcu_periph_clock_enable(RCU_GPIOF);
            gpio_mode_set(GPIOF, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_5);
            break;
        case 5:
            /* GPIO pin configuration: PF3(ADC2_IN5) */
            rcu_periph_clock_enable(RCU_GPIOF);
            gpio_mode_set(GPIOF, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_3);
            break;
        case 6:
            /* GPIO pin configuration: PF10(ADC2_IN6) */
            rcu_periph_clock_enable(RCU_GPIOF);
            gpio_mode_set(GPIOF, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_10);
            break;
        case 7:
            /* GPIO pin configuration: PF8(ADC2_IN7) */
            rcu_periph_clock_enable(RCU_GPIOF);
            gpio_mode_set(GPIOF, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_8);
            break;
        case 8:
            /* GPIO pin configuration: PF6(ADC2_IN8) */
            rcu_periph_clock_enable(RCU_GPIOF);
            gpio_mode_set(GPIOF, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_6);
            break;
        case 9:
            /* GPIO pin configuration: PF4(ADC2_IN9) */
            rcu_periph_clock_enable(RCU_GPIOF);
            gpio_mode_set(GPIOF, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_4);
            break;
        case 10:
            /* GPIO pin configuration: PC0(ADC2_IN10) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_0);
            break;
        case 11:
            /* GPIO pin configuration: PC1(ADC2_IN11) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_1);
            break;
        case 12:
            /* GPIO pin configuration: PC2(ADC2_IN12) */
            rcu_periph_clock_enable(RCU_GPIOC);
            gpio_mode_set(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_2);
            break;
        case 13:
            /* GPIO pin configuration: PH2(ADC2_IN13) */
            rcu_periph_clock_enable(RCU_GPIOH);
            gpio_mode_set(GPIOH, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_2);
            break;
        case 14:
            /* GPIO pin configuration: PH3(ADC2_IN14) */
            rcu_periph_clock_enable(RCU_GPIOH);
            gpio_mode_set(GPIOH, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_3);
            break;
        case 15:
            /* GPIO pin configuration: PH4(ADC2_IN15) */
            rcu_periph_clock_enable(RCU_GPIOH);
            gpio_mode_set(GPIOH, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_4);
            break;
        case 16:
            /* GPIO pin configuration: PH5(ADC2_IN16) */
            rcu_periph_clock_enable(RCU_GPIOH);
            gpio_mode_set(GPIOH, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_5);
            break;
        default:
            return -RT_EINVAL;
        }
        break;
#endif
    default:
        return -RT_EINVAL;
    }

    return RT_EOK;
}
#endif

#ifdef BSP_USING_OSPI
/**
 * @brief OSPI GPIO and OSPIM Initialization for GD32H7xx PSRAM (GSR6W28AM)
 * @param ospi: pointer to OSPI driver structure
 * @retval None
 */
void gd32_ospi_gpio_init(const struct gd32_ospi *ospi)
{
    /* enable OSPI clock */
    rcu_periph_clock_enable(ospi->ospi_clk);
    /* enable OSPIM and GPIO clock */
    rcu_periph_clock_enable(RCU_OSPIM);
    rcu_periph_clock_enable(RCU_GPIOB);
    rcu_periph_clock_enable(RCU_GPIOD);
    rcu_periph_clock_enable(RCU_GPIOH);
    rcu_periph_clock_enable(RCU_GPIOF);

    /* configure OSPIM GPIO pin:
       OSPIM_P0_IO0(PF8)   AF10
       OSPIM_P0_IO1(PF9)   AF10
       OSPIM_P0_IO2(PF7)   AF10
       OSPIM_P0_IO3(PF6)   AF10
       OSPIM_P0_IO4(PH2)   AF9
       OSPIM_P0_IO5(PH3)   AF9
       OSPIM_P0_IO6(PD6)   AF10
       OSPIM_P0_IO7(PD7)   AF10
       OSPIM_P0_NCS(PB10)  AF9
       OSPIM_P0_CLK(PF10)  AF9
       OSPIM_P0_DQS(PB2)   AF10 */

    /* PF6/7/8/9: OSPIM_P0_IO3/2/0/1 (AF10), PF10: OSPIM_P0_CLK (AF9) */
    gpio_af_set(GPIOF, GPIO_AF_10, GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9);
    gpio_mode_set(GPIOF, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9);
    gpio_output_options_set(GPIOF, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9);
    gpio_af_set(GPIOF, GPIO_AF_9, GPIO_PIN_10);
    gpio_mode_set(GPIOF, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_10);
    gpio_output_options_set(GPIOF, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_10);

    /* PB2: OSPIM_P0_DQS (AF10), PB10: OSPIM_P0_NCS (AF9) */
    gpio_af_set(GPIOB, GPIO_AF_10, GPIO_PIN_2);
    gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_2);
    gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_2);
    gpio_af_set(GPIOB, GPIO_AF_9, GPIO_PIN_10);
    gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_10);
    gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_10);

    /* PH2: OSPIM_P0_IO4 (AF9), PH3: OSPIM_P0_IO5 (AF9) */
    gpio_af_set(GPIOH, GPIO_AF_9, GPIO_PIN_2 | GPIO_PIN_3);
    gpio_mode_set(GPIOH, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_2 | GPIO_PIN_3);
    gpio_output_options_set(GPIOH, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_2 | GPIO_PIN_3);

    /* PD6: OSPIM_P0_IO6 (AF10), PD7: OSPIM_P0_IO7 (AF10) */
    gpio_af_set(GPIOD, GPIO_AF_10, GPIO_PIN_6 | GPIO_PIN_7);
    gpio_mode_set(GPIOD, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_6 | GPIO_PIN_7);
    gpio_output_options_set(GPIOD, GPIO_OTYPE_PP, GPIO_OSPEED_100_220MHZ, GPIO_PIN_6 | GPIO_PIN_7);

    /* enable SCK, CSN, IO[3:0] and IO[7:4] for OSPIM port0 */
    ospim_port_sck_config(OSPIM_PORT0, OSPIM_PORT_SCK_ENABLE);
    ospim_port_csn_config(OSPIM_PORT0, OSPIM_PORT_CSN_ENABLE);
    ospim_port_io3_0_config(OSPIM_PORT0, OSPIM_IO_LOW_ENABLE);
    ospim_port_io7_4_config(OSPIM_PORT0, OSPIM_IO_HIGH_ENABLE);

    switch (ospi->ospi_periph)
    {
    case OSPI0:
        rcu_periph_clock_enable(RCU_OSPI0);
        ospim_port_sck_source_select(OSPIM_PORT0, OSPIM_SCK_SOURCE_OSPI0_SCK);
        ospim_port_csn_source_select(OSPIM_PORT0, OSPIM_CSN_SOURCE_OSPI0_CSN);
        ospim_port_io3_0_source_select(OSPIM_PORT0, OSPIM_SRCPLIO_OSPI0_IO_LOW);
        ospim_port_io7_4_source_select(OSPIM_PORT0, OSPIM_SRCPHIO_OSPI0_IO_HIGH);
        break;
    case OSPI1:
        rcu_periph_clock_enable(RCU_OSPI1);
        ospim_port_sck_source_select(OSPIM_PORT0, OSPIM_SCK_SOURCE_OSPI1_SCK);
        ospim_port_csn_source_select(OSPIM_PORT0, OSPIM_CSN_SOURCE_OSPI1_CSN);
        ospim_port_io3_0_source_select(OSPIM_PORT0, OSPIM_SRCPLIO_OSPI1_IO_LOW);
        ospim_port_io7_4_source_select(OSPIM_PORT0, OSPIM_SRCPHIO_OSPI1_IO_HIGH);
        break;
    default:
        break;
    }
}
#endif

/*@}*/
