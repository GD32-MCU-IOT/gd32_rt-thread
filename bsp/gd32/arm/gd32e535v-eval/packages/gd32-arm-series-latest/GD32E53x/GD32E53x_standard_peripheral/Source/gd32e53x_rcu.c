/*!
    \file    gd32e53x_rcu.c
    \brief   RCU driver

    \version 2026-11-17, V1.0.0, firmware for GD32E53x
*/

/*
    Copyright (c) 2026, GigaDevice Semiconductor Inc.

    All rights reserved.

    Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

    1. Redistributions of source code must retain the above copyright notice, this
       list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright notice,
       this list of conditions and the following disclaimer in the documentation
       and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the names of its contributors
       may be used to endorse or promote products derived from this software without
       specific prior written permission.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
OF SUCH DAMAGE.
*/

#include "gd32e53x_rcu.h"

/* define clock source */
#define SEL_IRC8M                   ((uint16_t)0U)  /* IRC8M is selected as CK_SYS */
#define SEL_HXTAL                   ((uint16_t)1U)  /* HXTAL is selected as CK_SYS */
#define SEL_PLL0P                   ((uint16_t)2U)  /* PLL is selected as CK_SYS */

/* define startup timeout count */
#define OSC_STARTUP_TIMEOUT         ((uint32_t)0x000FFFFFU)
#define LXTAL_STARTUP_TIMEOUT       ((uint32_t)0x03FFFFFFU)

/* ADC clock prescaler offset */
#define RCU_ADC_PSC_OFFSET          ((uint32_t)14U)

/* RCU IRC8M adjust value mask and offset*/
#define RCU_IRC8M_ADJUST_MASK       ((uint8_t)0x1FU)
#define RCU_IRC8M_ADJUST_OFFSET     ((uint32_t)3U)

/* RCU PLL1 clock multiplication factor offset */
#define RCU_CFG1_PLL1MF_OFFSET      ((uint32_t)8U)
/* RCU PREDIV1 division factor offset*/
#define RCU_CFG1_PREDIV1_OFFSET     ((uint32_t)4U)

/*!
    \brief      deinitialize the RCU (API_ID(0x0001U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void rcu_deinit(void)
{
    /* enable IRC8M */
    RCU_CTL |= RCU_CTL_IRC8MEN;
    while(0U == (RCU_CTL & RCU_CTL_IRC8MSTB)) {
    }
    RCU_CFG0 &= ~RCU_CFG0_SCS;
    /* reset CTL register */
    RCU_CTL &= ~(RCU_CTL_HXTALEN | RCU_CTL_CKMEN | RCU_CTL_PLL0EN | RCU_CTL_PLL1EN);
    RCU_CTL &= ~RCU_CTL_HXTALBPS;

    /* reset CFG0 register */
    RCU_CFG0 &= ~(RCU_CFG0_SCS | RCU_CFG0_AHBPSC | RCU_CFG0_APB1PSC | RCU_CFG0_APB2PSC |
                  RCU_CFG0_PLL1SEL | RCU_CFG0_ADCPSC_0_1 | RCU_CFG0_ADCPSC_2 |
                  RCU_CFG0_USBFSPSC_0_1 | RCU_CFG0_USBFSPSC_2 |
                  RCU_CFG0_CKOUTSEL_0_2 | RCU_CFG0_CKOUTSEL_3 |
                  RCU_CFG0_PLL0MF_0_3 | RCU_CFG0_PLL0MF_4 | RCU_CFG0_PLL0MF_5_6);
    /* reset INT and CFG1 register */
    RCU_INT = 0x00FF0000U;
    RCU_ADDINT = 0x00C00000U;
    RCU_ADDCTL &= ~(RCU_ADDCTL_CK48MSEL  | RCU_ADDCTL_IRC48MEN);
    RCU_CFG1 &= ~(RCU_CFG1_PREDIV0 | RCU_CFG1_PREDIV1 | RCU_CFG1_PLL1MF | RCU_CFG1_PLL1MF | RCU_CFG1_I2S1SEL | RCU_CFG1_I2S2SEL  | RCU_CFG1_ADCPSC_3 |
                  RCU_CFG1_PLL0SEL);
    RCU_CFG2 &= ~(RCU_CFG2_USART5SEL | RCU_CFG2_I2C2SEL);
}

/*!
    \brief      enable the peripherals clock (API_ID(0x0002U))
    \param[in]  periph: RCU peripherals, refer to rcu_periph_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_DMAx (x = 0,1): DMA clock
      \arg        RCU_SRAMSP: SRAMSP clock
      \arg        RCU_FMCSP: FMCSP clock
      \arg        RCU_CRC: CRC clock
      \arg        RCU_EXMC: EXMC clock
      \arg        RCU_DMAMUX: DMAMUX clock
      \arg        RCU_USBFS: USBFS clock
      \arg        RCU_CAU: CAU clock
      \arg        RCU_HAU: HAU clock
      \arg        RCU_TRNG: TRNG clock
      \arg        RCU_OSPI: OSPI clock
      \arg        RCU_TIMERx (x = 1,2,3,4,5,6,12,13,42,43,44,50,51): TIMER clock
      \arg        RCU_WWDGT: WWDGT clock
      \arg        RCU_SPI1: SPI1 clock
      \arg        RCU_SPI2: SPI2 clock
      \arg        RCU_USARTx (x = 1,2): USART clock
      \arg        RCU_UARTx (x = 3,4): UART clock
      \arg        RCU_I2Cx (x = 0,1,2): I2C clock
      \arg        RCU_BKPI: BKP interface clock
      \arg        RCU_PMU: PMU clock
      \arg        RCU_DAC: DAC clock
      \arg        RCU_RTC: RTC clock
      \arg        RCU_CTC0: CTC 48M clock
      \arg        RCU_CTC1: CTC 8M clock
      \arg        RCU_AF: alternate function clock
      \arg        RCU_GPIOx (x = A,B,C,D,E): GPIO ports clock
      \arg        RCU_ADCx (x = 0,1,2): ADC clock
      \arg        RCU_TIMER0: TIMER0 clock
      \arg        RCU_SPI0: SPI0 clock
      \arg        RCU_TIMER7: TIMER7 clock
      \arg        RCU_USART0: USART0 clock
      \arg        RCU_SPI3: SPI3 clock
      \arg        RCU_SDIO: SDIO clock
      \arg        RCU_TRIGSEL: TRIGSEL clock
      \arg        RCU_TIMER40: TIMER40 clock
      \arg        RCU_TIMER9: TIMER9 clock
      \arg        RCU_TIMER10: TIMER10 clock
      \arg        RCU_CANx (x = 0,1,2): CAN clock
      \arg        RCU_SYSCFG: SYSCFG clock
      \arg        RCU_TIMER14: TIMER14 clock
      \arg        RCU_TIMER41: TIMER41 clock
      \arg        RCU_TIMER19: TIMER19 clock
      \arg        RCU_USART5: USART5 clock
      \arg        RCU_CMP: CMP clock
    \param[out] none
    \retval     none
*/
void rcu_periph_clock_enable(rcu_periph_enum periph)
{
    RCU_REG_VAL(periph) |= BIT(RCU_BIT_POS(periph));
}

/*!
    \brief      disable the peripherals clock (API_ID(0x0003U))
    \param[in]  periph: RCU peripherals, refer to rcu_periph_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_DMAx (x = 0,1): DMA clock
      \arg        RCU_SRAMSP: SRAMSP clock
      \arg        RCU_FMCSP: FMCSP clock
      \arg        RCU_CRC: CRC clock
      \arg        RCU_EXMC: EXMC clock
      \arg        RCU_DMAMUX: DMAMUX clock
      \arg        RCU_USBFS: USBFS clock
      \arg        RCU_CAU: CAU clock
      \arg        RCU_HAU: HAU clock
      \arg        RCU_TRNG: TRNG clock
      \arg        RCU_OSPI: OSPI clock
      \arg        RCU_TIMERx (x = 1,2,3,4,5,6,12,13,42,43,44,50,51): TIMER clock
      \arg        RCU_WWDGT: WWDGT clock
      \arg        RCU_SPI1: SPI1 clock
      \arg        RCU_SPI2: SPI2 clock
      \arg        RCU_USARTx (x = 1,2): USART clock
      \arg        RCU_UARTx (x = 3,4): UART clock
      \arg        RCU_I2Cx (x = 0,1,2): I2C clock
      \arg        RCU_BKPI: BKP interface clock
      \arg        RCU_PMU: PMU clock
      \arg        RCU_DAC: DAC clock
      \arg        RCU_RTC: RTC clock
      \arg        RCU_CTC0: CTC 48M clock
      \arg        RCU_CTC1: CTC 8M clock
      \arg        RCU_AF: alternate function clock
      \arg        RCU_GPIOx (x = A,B,C,D,E): GPIO ports clock
      \arg        RCU_ADCx (x = 0,1,2): ADC clock
      \arg        RCU_TIMER0: TIMER0 clock
      \arg        RCU_SPI0: SPI0 clock
      \arg        RCU_TIMER7: TIMER7 clock
      \arg        RCU_USART0: USART0 clock
      \arg        RCU_SPI3: SPI3 clock
      \arg        RCU_SDIO: SDIO clock
      \arg        RCU_TRIGSEL: TRIGSEL clock
      \arg        RCU_TIMER40: TIMER40 clock
      \arg        RCU_TIMER9: TIMER9 clock
      \arg        RCU_TIMER10: TIMER10 clock
      \arg        RCU_CANx (x = 0,1,2): CAN clock
      \arg        RCU_SYSCFG: SYSCFG clock
      \arg        RCU_TIMER14: TIMER14 clock
      \arg        RCU_TIMER41: TIMER41 clock
      \arg        RCU_TIMER19: TIMER19 clock
      \arg        RCU_USART5: USART5 clock
      \arg        RCU_CMP: CMP clock
    \param[out] none
    \retval     none
*/
void rcu_periph_clock_disable(rcu_periph_enum periph)
{
    RCU_REG_VAL(periph) &= ~BIT(RCU_BIT_POS(periph));
}

/*!
    \brief      enable the peripherals clock when sleep mode (API_ID(0x0004U))
    \param[in]  periph: RCU peripherals, refer to rcu_periph_sleep_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_FMC_SLP: FMC clock
      \arg        RCU_SRAM_SLP: SRAM clock
    \param[out] none
    \retval     none
*/
void rcu_periph_clock_sleep_enable(rcu_periph_sleep_enum periph)
{
    RCU_REG_VAL(periph) |= BIT(RCU_BIT_POS(periph));
}

/*!
    \brief      disable the peripherals clock when sleep mode (API_ID(0x0005U))
    \param[in]  periph: RCU peripherals, refer to rcu_periph_sleep_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_FMC_SLP: FMC clock
      \arg        RCU_SRAM_SLP: SRAM clock
    \param[out] none
    \retval     none
*/
void rcu_periph_clock_sleep_disable(rcu_periph_sleep_enum periph)
{
    RCU_REG_VAL(periph) &= ~BIT(RCU_BIT_POS(periph));
}

/*!
    \brief      reset the peripherals (API_ID(0x0006U))
    \param[in]  periph_reset: RCU peripherals reset, refer to rcu_periph_reset_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_DMAxRST (x = 0,1): reset DMA
      \arg        RCU_CRCRST: reset CRC
      \arg        RCU_EXMCRST: reset EXMC
      \arg        RCU_DMAMUXRST: reset DMAMUX
      \arg        RCU_USBFSRST: reset USBFS
      \arg        RCU_CAURST: reset CAU
      \arg        RCU_HAURST: reset HAU
      \arg        RCU_TRNGRST: reset TRNG
      \arg        RCU_OSPIRST: reset OSPI
      \arg        RCU_TIMERxRST (x = 1,2,3,4,5,6,12,13,42,43,44,50,51): reset TIMER
      \arg        RCU_WWDGTRST: reset WWDGT
      \arg        RCU_SPI1RST: reset SPI1
      \arg        RCU_SPI2RST: reset SPI2
      \arg        RCU_USARTxRST (x = 1,2): reset USART
      \arg        RCU_UARTxRST (x = 3,4): reset UART
      \arg        RCU_I2CxRST (x = 0,1,2): reset I2C
      \arg        RCU_BKPIRST: reset BKPI
      \arg        RCU_PMURST: reset PMU
      \arg        RCU_DACRST: reset DAC
      \arg        RCU_CTC0RST: reset CTC0
      \arg        RCU_CTC1RST: reset CTC1
      \arg        RCU_AFRST: reset alternate function clock
      \arg        RCU_GPIOxRST (x = A,B,C,D,E): reset GPIO ports
      \arg        RCU_ADCxRST (x = 0,1,2): reset ADC
      \arg        RCU_TIMER0RST: reset TIMER0
      \arg        RCU_SPI0RST: reset SPI0
      \arg        RCU_TIMER7RST: reset TIMER7
      \arg        RCU_USART0RST: reset USART0
      \arg        RCU_SPI3RST: reset SPI3
      \arg        RCU_SDIORST: reset SDIO
      \arg        RCU_TRIGSELRST: reset TRIGSEL
      \arg        RCU_TIMER40RST: reset TIMER40
      \arg        RCU_TIMER9RST: reset TIMER9
      \arg        RCU_TIMER10RST: reset TIMER10
      \arg        RCU_CANxRST (x = 0,1,2): reset CAN
      \arg        RCU_SYSCFGRST: reset SYSCFG
      \arg        RCU_TIMER14RST: reset TIMER14
      \arg        RCU_TIMER41RST: reset TIMER41
      \arg        RCU_TIMER19RST: reset TIMER19
      \arg        RCU_USART5RST: reset USART5
      \arg        RCU_CMPRST: reset CMP
    \param[out] none
    \retval     none
*/
void rcu_periph_reset_enable(rcu_periph_reset_enum periph_reset)
{
    RCU_REG_VAL(periph_reset) |= BIT(RCU_BIT_POS(periph_reset));
}

/*!
    \brief      disable reset the peripheral (API_ID(0x0007U))
    \param[in]  periph_reset: RCU peripherals reset, refer to rcu_periph_reset_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_DMAxRST (x = 0,1): reset DMA
      \arg        RCU_CRCRST: reset CRC
      \arg        RCU_EXMCRST: reset EXMC
      \arg        RCU_DMAMUXRST: reset DMAMUX
      \arg        RCU_USBFSRST: reset USBFS
      \arg        RCU_CAURST: reset CAU
      \arg        RCU_HAURST: reset HAU
      \arg        RCU_TRNGRST: reset TRNG
      \arg        RCU_OSPIRST: reset OSPI
      \arg        RCU_TIMERxRST (x = 1,2,3,4,5,6,12,13,42,43,44,50,51): reset TIMER
      \arg        RCU_WWDGTRST: reset WWDGT
      \arg        RCU_SPI1RST: reset SPI1
      \arg        RCU_SPI2RST: reset SPI2
      \arg        RCU_USARTxRST (x = 1,2): reset USART
      \arg        RCU_UARTxRST (x = 3,4): reset UART
      \arg        RCU_I2CxRST (x = 0,1,2): reset I2C
      \arg        RCU_BKPIRST: reset BKPI
      \arg        RCU_PMURST: reset PMU
      \arg        RCU_DACRST: reset DAC
      \arg        RCU_CTC0RST: reset CTC0
      \arg        RCU_CTC1RST: reset CTC1
      \arg        RCU_AFRST: reset alternate function clock
      \arg        RCU_GPIOxRST (x = A,B,C,D,E): reset GPIO ports
      \arg        RCU_ADCxRST (x = 0,1,2): reset ADC
      \arg        RCU_TIMER0RST: reset TIMER0
      \arg        RCU_SPI0RST: reset SPI0
      \arg        RCU_TIMER7RST: reset TIMER7
      \arg        RCU_USART0RST: reset USART0
      \arg        RCU_SPI3RST: reset SPI3
      \arg        RCU_SDIORST: reset SDIO
      \arg        RCU_TRIGSELRST: reset TRIGSEL
      \arg        RCU_TIMER40RST: reset TIMER40
      \arg        RCU_TIMER9RST: reset TIMER9
      \arg        RCU_TIMER10RST: reset TIMER10
      \arg        RCU_CANxRST (x = 0,1,2): reset CAN
      \arg        RCU_SYSCFGRST: reset SYSCFG
      \arg        RCU_TIMER14RST: reset TIMER14
      \arg        RCU_TIMER41RST: reset TIMER41
      \arg        RCU_TIMER19RST: reset TIMER19
      \arg        RCU_USART5RST: reset USART5
      \arg        RCU_CMPRST: reset CMP
    \param[out] none
    \retval     none
*/
void rcu_periph_reset_disable(rcu_periph_reset_enum periph_reset)
{
    RCU_REG_VAL(periph_reset) &= ~BIT(RCU_BIT_POS(periph_reset));
}

/*!
    \brief      reset the BKP domain (API_ID(0x0008U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void rcu_bkp_reset_enable(void)
{
    RCU_BDCTL |= RCU_BDCTL_BKPRST;
}

/*!
    \brief      disable the BKP domain reset (API_ID(0x0009U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void rcu_bkp_reset_disable(void)
{
    RCU_BDCTL &= ~RCU_BDCTL_BKPRST;
}

/*!
    \brief      configure the system clock source (API_ID(0x000AU))
    \param[in]  ck_sys: system clock source select
                only one parameter can be selected which is shown as below:
      \arg        RCU_CKSYSSRC_IRC8M: select CK_IRC8M as the CK_SYS source
      \arg        RCU_CKSYSSRC_HXTAL: select CK_HXTAL as the CK_SYS source
      \arg        RCU_CKSYSSRC_PLL0P: select CK_PLL0P as the CK_SYS source
    \param[out] none
    \retval     none
*/
void rcu_system_clock_source_config(uint32_t ck_sys)
{
    uint32_t reg;

    reg = RCU_CFG0;
    /* reset the SCS bits and set according to ck_sys */
    reg &= ~RCU_CFG0_SCS;
    RCU_CFG0 = (reg | (ck_sys & RCU_CFG0_SCS));
}

/*!
    \brief      get the system clock source (API_ID(0x000BU))
    \param[in]  none
    \param[out] none
    \retval     uint32_t: which clock is selected as CK_SYS source
      \arg        RCU_SCSS_IRC8M: CK_IRC8M is selected as the CK_SYS source
      \arg        RCU_SCSS_HXTAL: CK_HXTAL is selected as the CK_SYS source
      \arg        RCU_SCSS_PLL0P: CK_PLL0P is selected as the CK_SYS source
*/
uint32_t rcu_system_clock_source_get(void)
{
    return (RCU_CFG0 & RCU_CFG0_SCSS);
}

/*!
    \brief      configure the AHB clock prescaler selection (API_ID(0x000CU))
    \param[in]  ck_ahb: AHB clock prescaler selection
                only one parameter can be selected which is shown as below:
      \arg        RCU_AHB_CKSYS_DIVx (x = 1, 2, 4, 8, 16, 64, 128, 256, 512): select CK_SYS / x as CK_AHB
    \param[out] none
    \retval     none
*/
void rcu_ahb_clock_config(uint32_t ck_ahb)
{
    uint32_t reg;

    reg = RCU_CFG0;

    /* reset the AHBPSC bits and set according to ck_ahb */
    reg &= ~RCU_CFG0_AHBPSC;
    RCU_CFG0 = (reg | (ck_ahb & RCU_CFG0_AHBPSC));
}

/*!
    \brief      configure the APB1 clock prescaler selection (API_ID(0x000DU))
    \param[in]  ck_apb1: APB1 clock prescaler selection
                only one parameter can be selected which is shown as below:
      \arg        RCU_APB1_CKAHB_DIV1: select CK_AHB as CK_APB1
      \arg        RCU_APB1_CKAHB_DIV2: select CK_AHB / 2 as CK_APB1
      \arg        RCU_APB1_CKAHB_DIV4: select CK_AHB / 4 as CK_APB1
      \arg        RCU_APB1_CKAHB_DIV8: select CK_AHB / 8 as CK_APB1
      \arg        RCU_APB1_CKAHB_DIV16: select CK_AHB / 16 as CK_APB1
    \param[out] none
    \retval     none
*/
void rcu_apb1_clock_config(uint32_t ck_apb1)
{
    uint32_t reg;

    reg = RCU_CFG0;

    /* reset the APB1PSC and set according to ck_apb1 */
    reg &= ~RCU_CFG0_APB1PSC;
    RCU_CFG0 = (reg | (ck_apb1 & RCU_CFG0_APB1PSC));
}

/*!
    \brief      configure the APB2 clock prescaler selection (API_ID(0x000EU))
    \param[in]  ck_apb2: APB2 clock prescaler selection
                only one parameter can be selected which is shown as below:
      \arg        RCU_APB2_CKAHB_DIV1: select CK_AHB as CK_APB2
      \arg        RCU_APB2_CKAHB_DIV2: select CK_AHB/2 as CK_APB2
      \arg        RCU_APB2_CKAHB_DIV4: select CK_AHB/4 as CK_APB2
      \arg        RCU_APB2_CKAHB_DIV8: select CK_AHB/8 as CK_APB2
      \arg        RCU_APB2_CKAHB_DIV16: select CK_AHB/16 as CK_APB2
    \param[out] none
    \retval     none
*/
void rcu_apb2_clock_config(uint32_t ck_apb2)
{
    uint32_t reg;

    reg = RCU_CFG0;

    /* reset the APB2PSC and set according to ck_apb2 */
    reg &= ~RCU_CFG0_APB2PSC;
    RCU_CFG0 = (reg | (ck_apb2 & RCU_CFG0_APB2PSC));
}

/*!
    \brief      configure the CK_OUT clock source (API_ID(0x000FU))
    \param[in]  ckout_src: CK_OUT clock source selection
                only one parameter can be selected which is shown as below:
      \arg        RCU_CKOUTSRC_NONE: no clock selected
      \arg        RCU_CKOUTSRC_CKSYS: system clock selected
      \arg        RCU_CKOUTSRC_IRC8M: high speed 8M internal oscillator clock selected
      \arg        RCU_CKOUTSRC_HXTAL: HXTAL selected
      \arg        RCU_CKOUTSRC_CKPLL0_DIV2: CK_PLL0/2 selected
      \arg        RCU_CKOUTSRC_CKPLL1_DIV2: CK_PLL1/2 selected
      \arg        RCU_CKOUTSRC_CKLXTAL: LXTAL clock selected
      \arg        RCU_CKOUTSRC_CKIRC48M: CK_IRC48M clock selected
      \arg        RCU_CKOUTSRC_CKIRC48M_DIV8: CK_IRC48M/8 clock selected
      \arg        RCU_CKOUTSRC_CKIRC40K: CK_IRC40K clock selected
    \param[out] none
    \retval     none
*/
void rcu_ckout_config(uint32_t ckout_src)
{
    uint32_t reg;

    reg = RCU_CFG0;

    /* reset the CKOUTSRC, set according to ckout_src */
    reg &= ~(RCU_CFG0_CKOUTSEL_0_2 | RCU_CFG0_CKOUTSEL_3);
    RCU_CFG0 = (reg | (ckout_src & (RCU_CFG0_CKOUTSEL_0_2 | RCU_CFG0_CKOUTSEL_3)));
}

/*!
    \brief      configure the PLL0 clock (API_ID(0x0010U))
    \param[in]  pll_src: PLL0 clock source selection
                only one parameter can be selected which is shown as below:
      \arg        RCU_PLL0SRC_IRC8M: IRC8M clock selected as source clock of PLL0
      \arg        RCU_PLL0SRC_IRC48M: IRC48M selected as source clock of PLL0
      \arg        RCU_PLL0SRC_HXTAL: HXTAL selected as source clock of PLL0
      \arg        RCU_PLL0SRC_CKPLL1: CK_PLL1 selected as source clock of PLL0
    \param[in]  pll0_psc: PLL0 clock prescaler
      \arg        this parameter should be selected between 1 and 16
    \param[in]  pll_mul: PLL0 clock multiplication factor
      \arg        this parameter should be selected between 5 and 128
    \param[in]  pll0_div: PLL0 clock division factor
      \arg        this parameter should be selected between 1 and 16
    \param[out] none
    \retval     ErrStatus: SUCCESS or ERROR
*/
ErrStatus rcu_pll0_config(uint32_t pll_src, uint32_t pll0_psc, uint32_t pll_mul, uint32_t pll0_div)
{
    ErrStatus status = SUCCESS;
    uint32_t reg = 0U;

    /* check the function parameter */
    if(CHECK_PLL0_PSC_VALID(pll0_psc) && CHECK_PLL0_MF_VALID(pll_mul) && CHECK_PLL0_DIV_VALID(pll0_div)) {
        reg = RCU_CFG0;

        /* PLL0 clock multiplication factor configuration */
        reg &= ~(RCU_CFG0_PLL0MF_0_3 | RCU_CFG0_PLL0MF_4 | RCU_CFG0_PLL0MF_5_6);
        reg |= CFG0_PLLMF(pll_mul - 1U);

        RCU_CFG0 = reg;

        reg = RCU_CFG1;

        /* PLL0 clock source, prescaler and division factor configuration */
        reg &= ~(RCU_CFG1_PREDIV0 | RCU_CFG1_PLL0SEL | RCU_CFG1_PLL0DIV);
        reg |= (pll_src | CFG1_PREDIV0(pll0_psc - 1U) | CFG1_PLL0DIV(pll0_div - 1U));

        RCU_CFG1 = reg;
    } else {
        /* return status */
        status = ERROR;
    }

    /* return status */
    return status;
}

/*!
    \brief      configure the PLL1 clock (API_ID(0x0011U))
    \param[in]  pll_src: PLL1 clock source selection
                only one parameter can be selected which is shown as below:
      \arg        RCU_PLL1SRC_HXTAL: HXTAL clock selected as source clock of PLL1
      \arg        RCU_PLL1SRC_IRC48M: IRC48M selected as source clock of PLL1
    \param[in]  pll1_psc: PLL1 clock prescaler
      \arg        this parameter should be selected between 1 and 16
    \param[in]  pll_mul: PLL1 clock multiplication factor
      \arg        this parameter should be selected between 4 and 63
    \param[out] none
    \retval     ErrStatus: SUCCESS or ERROR
*/
ErrStatus rcu_pll1_config(uint32_t pll_src, uint32_t pll1_psc, uint32_t pll_mul)
{
    ErrStatus status = SUCCESS;
    uint32_t reg = 0U;

    /* check the function parameter */
    if(CHECK_PLL1_PSC_VALID(pll1_psc) && CHECK_PLL1_MF_VALID(pll_mul)) {
        reg = RCU_CFG0;
        reg &= ~(RCU_CFG0_PLL1SEL);
        RCU_CFG0 = (reg | pll_src);

        reg = RCU_CFG1;
        reg &= ~(RCU_CFG1_PREDIV1 | RCU_CFG1_PLL1MF);
        reg |= (CFG1_PREDIV1(pll1_psc - 1U) | CFG1_PLL1MF(pll_mul));
        RCU_CFG1 = reg;
    } else {
        /* return status */
        status = ERROR;
    }

    /* return status */
    return status;
}

/*!
    \brief      configure the ADC prescaler factor (API_ID(0x0012U))
    \param[in]  adc_psc: ADC prescaler factor
                only one parameter can be selected which is shown as below:
      \arg        RCU_CKADC_CKAPB2_DIV2: ADC prescaler select CK_APB2 / 2
      \arg        RCU_CKADC_CKAPB2_DIV4: ADC prescaler select CK_APB2 / 4
      \arg        RCU_CKADC_CKAPB2_DIV6: ADC prescaler select CK_APB2 / 6
      \arg        RCU_CKADC_CKAPB2_DIV8: ADC prescaler select CK_APB2 / 8
      \arg        RCU_CKADC_CKAPB2_DIV12: ADC prescaler select CK_APB2 / 12
      \arg        RCU_CKADC_CKAPB2_DIV16: ADC prescaler select CK_APB2 / 16
      \arg        RCU_CKADC_CKAHB_DIV5: ADC prescaler select CK_AHB / 5
      \arg        RCU_CKADC_CKAHB_DIV6: ADC prescaler select CK_AHB / 6
      \arg        RCU_CKADC_CKAHB_DIV10: ADC prescaler select CK_AHB / 10
      \arg        RCU_CKADC_CKAHB_DIV20: ADC prescaler select CK_AHB / 20
    \param[out] none
    \retval     none
*/
void rcu_adc_clock_config(uint32_t adc_psc)
{
    uint32_t reg0, reg1;
    /* reset the ADCPSC bits */
    reg0 = RCU_CFG0;
    reg0 &= ~(RCU_CFG0_ADCPSC_2 | RCU_CFG0_ADCPSC_0_1);
    reg1 = RCU_CFG1;
    reg1 &= ~RCU_CFG1_ADCPSC_3;
    /* set the ADC prescaler factor */
    switch(adc_psc) {
    case RCU_CKADC_CKAPB2_DIV2:
    case RCU_CKADC_CKAPB2_DIV4:
    case RCU_CKADC_CKAPB2_DIV6:
    case RCU_CKADC_CKAPB2_DIV8:
        reg0 |= (adc_psc << RCU_ADC_PSC_OFFSET);
        break;
    case RCU_CKADC_CKAPB2_DIV12:
    case RCU_CKADC_CKAPB2_DIV16:
        adc_psc &= ~BIT(2);
        reg0 |= ((adc_psc << RCU_ADC_PSC_OFFSET) | RCU_CFG0_ADCPSC_2);
        break;
    case RCU_CKADC_CKAHB_DIV5:
    case RCU_CKADC_CKAHB_DIV6:
    case RCU_CKADC_CKAHB_DIV10:
    case RCU_CKADC_CKAHB_DIV20:
        adc_psc &= ~BITS(2, 3);
        reg0 |= (adc_psc << RCU_ADC_PSC_OFFSET);
        reg1 |= RCU_CFG1_ADCPSC_3;
        break;
    default:
        break;
    }
    /* set the register */
    RCU_CFG0 = reg0;
    RCU_CFG1 = reg1;
}

/*!
    \brief      configure the USBFS prescaler factor (API_ID(0x0013U))
    \param[in]  usb_pll_source: USB pll source select
                only one parameter can be selected which is shown as below:
      \arg        RCU_CKPLLUSBSRC_CKPLL0: PLL0 select as usb pll
      \arg        RCU_CKPLL48MSRC_CKPLL1: PLL1 select as usb pll
    \param[in]  usb_psc: USB prescaler factor
                only one parameter can be selected which is shown as below:
      \arg        RCU_CKPLLUSB_DIV2: USBFS prescaler select CK_PLLUSB / 2
      \arg        RCU_CKPLLUSB_DIV3: USBFS prescaler select CK_PLLUSB / 3
      \arg        RCU_CKPLLUSB_DIV4: USBFS prescaler select CK_PLLUSB / 4
      \arg        RCU_CKPLLUSB_DIV5: USBFS prescaler select CK_PLLUSB / 5
      \arg        RCU_CKPLLUSB_DIV6: USBFS prescaler select CK_PLLUSB / 6
      \arg        RCU_CKPLLUSB_DIV7: USBFS prescaler select CK_PLLUSB / 7
      \arg        RCU_CKPLLUSB_DIV8: USBFS prescaler select CK_PLLUSB / 8
    \param[out] none
    \retval     none
*/
void rcu_usb_clock_config(uint32_t usb_pll_source, uint32_t usb_psc)
{
    uint32_t reg;
    reg = RCU_ADDCTL;
    reg &= ~RCU_ADDCTL_PLLUSBSEL;
    RCU_ADDCTL = (reg | (usb_pll_source & RCU_ADDCTL_PLLUSBSEL));
    reg = RCU_CFG0;
    /* configure the USBFS prescaler factor */
    reg &= ~(RCU_CFG0_USBFSPSC_0_1 | RCU_CFG0_USBFSPSC_2);
    RCU_CFG0 = (reg | (usb_psc & (RCU_CFG0_USBFSPSC_0_1 | RCU_CFG0_USBFSPSC_2)));
}

/*!
    \brief      configure the CK48M clock source selection (API_ID(0x0014U))
    \param[in]  ck48m_clock_source: CK48M clock source selection
                only one parameter can be selected which is shown as below:
      \arg        RCU_CK48MSRC_CKPLL: CK_PLL selected as CK48M source clock
      \arg        RCU_CK48MSRC_IRC48M: CK_IRC48M selected as CK48M source clock
    \param[out] none
    \retval     none
*/
void rcu_ck48m_clock_config(uint32_t ck48m_clock_source)
{
    uint32_t reg;
    reg = RCU_ADDCTL;
    /* reset the CK48MSEL bit and set according to ck48m_clock_source */
    reg &= ~RCU_ADDCTL_CK48MSEL;
    RCU_ADDCTL = (reg | (ck48m_clock_source & RCU_ADDCTL_CK48MSEL));
}

/*!
    \brief      configure the RTC clock source selection (API_ID(0x0015U))
    \param[in]  rtc_clock_source: RTC clock source selection
                only one parameter can be selected which is shown as below:
      \arg        RCU_RTCSRC_NONE: no clock selected
      \arg        RCU_RTCSRC_LXTAL: CK_LXTAL selected as RTC source clock
      \arg        RCU_RTCSRC_IRC40K: CK_IRC40K selected as RTC source clock
      \arg        RCU_RTCSRC_HXTAL_DIV_128: CK_HXTAL/128 selected as RTC source clock
    \param[out] none
    \retval     none
*/
void rcu_rtc_clock_config(uint32_t rtc_clock_source)
{
    uint32_t reg;
    reg = RCU_BDCTL;
    /* reset the RTCSRC bits and set according to rtc_clock_source */
    reg &= ~RCU_BDCTL_RTCSRC;
    RCU_BDCTL = (reg | (rtc_clock_source & RCU_BDCTL_RTCSRC));
}

/*!
    \brief      configure the RTCH prescaler factor (API_ID(0x0016U))
    \param[in]  rtch_source: rtch source select
                only one parameter can be selected which is shown as below:
      \arg        RCU_RTCHSRC_IRC8M: IRC8M select as RTCH irc8m
      \arg        RCU_RTCHSRC_CKPLL0: PLL select as RTCH pll0
      \arg        RCU_RTCHSRC_CKPLL1: PLL1 select as RTCH pll1
      \arg        RCU_RTCHSRC_IRC48M: IRC48M select as RTCH irc48m
    \param[in]  rtch_psc: RTCH prescaler factor
                only one parameter can be selected which is shown as below:
      \arg        RCU_RTCH_DIVx(x= 1,2,3...32): RTCH prescaler select RCU_RTCH_DIVx
    \param[out] none
    \retval     none
*/
void rcu_rtch_clock_config(uint32_t rtch_source, uint32_t rtch_psc)
{
    uint32_t reg;
    reg = RCU_CFG2;
    reg &= ~(RCU_CFG2_RTCHSEL | RCU_CFG2_RTCHDIV);
    reg |= (rtch_source & RCU_CFG2_RTCHSEL) | (rtch_psc & RCU_CFG2_RTCHDIV);
    RCU_CFG2 = reg;
}

/*!
    \brief      configure the USART5 clock source selection (API_ID(0x0017U))
    \param[in]  usart5_clock_source: USART5 clock source selection
                only one parameter can be selected which is shown as below:
      \arg        RCU_USART5SRC_CKAPB2: APB2 clock selected as USART5 source clock
      \arg        RCU_USART5SRC_CKSYS: system clock selected as USART5 source clock
      \arg        RCU_USART5SRC_LXTAL: LXTAL clock selected as USART5 source clock
      \arg        RCU_USART5SRC_IRC8M: IRC8M clock selected as USART5 source clock
    \param[out] none
    \retval     none
*/
void rcu_usart5_clock_config(uint32_t usart5_clock_source)
{
    uint32_t reg;
    reg = RCU_CFG2;
    /* reset the USART5SEL bit and set according to usart5_clock_source */
    reg &= ~RCU_CFG2_USART5SEL;
    RCU_CFG2 = (reg | (usart5_clock_source & RCU_CFG2_USART5SEL));
}

/*!
    \brief      configure the I2C2 clock source selection (API_ID(0x0018U))
    \param[in]  i2c2_clock_source: I2C2 clock source selection
                only one parameter can be selected which is shown as below:
      \arg        RCU_I2C2SRC_CKAPB1: APB1 clock selected as I2C2 source clock
      \arg        RCU_I2C2SRC_CKSYS: System clock selected as I2C2 source clock
      \arg        RCU_I2C2SRC_CKIRC8M: CK_IRC8M clock selected as I2C2 source clock
    \param[out] none
    \retval     none
*/
void rcu_i2c2_clock_config(uint32_t i2c2_clock_source)
{
    uint32_t reg;
    reg = RCU_CFG2;
    /* reset the I2C2SEL bit and set according to i2c2_clock_source */
    reg &= ~RCU_CFG2_I2C2SEL;
    RCU_CFG2 = (reg | (i2c2_clock_source & RCU_CFG2_I2C2SEL));
}

/*!
    \brief      configure the I2S1 clock source selection (API_ID(0x0019U))
    \param[in]  i2s1_clock_source: I2S1 clock source selection
                only one parameter can be selected which is shown as below:
      \arg        RCU_I2S1SRC_CKSYS: System clock selected as I2S1 source clock
      \arg        RCU_I2S1SRC_CKPLL1: CK_PLL1 selected as I2S1 source clock
    \param[in]  i2s1_clock_div: i2s1 clock division factor
                only one parameter can be selected which is shown as below:
      \arg        RCU_I2S1_DIVx: (x = 1...31)
    \param[out] none
    \retval     none
*/
void rcu_i2s1_clock_config(uint32_t i2s1_clock_source, uint32_t i2s1_clock_div)
{
    uint32_t reg;
    reg = RCU_CFG1;
    /* reset the I2S1SEL bit and set according to i2s1_clock_source */
    reg &= ~RCU_CFG1_I2S1SEL;
    RCU_CFG1 = (reg | (i2s1_clock_source & RCU_CFG1_I2S1SEL));
    reg = RCU_CFG2;
    reg &= ~(RCU_CFG2_I2S1DIV);
    RCU_CFG2 = (reg | (i2s1_clock_div & RCU_CFG2_I2S1DIV));
}

/*!
    \brief      configure the I2S2 clock source selection (API_ID(0x001AU))
    \param[in]  i2s2_clock_source: I2S2 clock source selection
                only one parameter can be selected which is shown as below:
      \arg        RCU_I2S2SRC_CKSYS: system clock selected as I2S2 source clock
      \arg        RCU_I2S2SRC_CKPLL1: CK_PLL1 selected as I2S2 source clock
    \param[in]  i2s2_clock_div: i2s2 clock division factor
                only one parameter can be selected which is shown as below:
      \arg        RCU_I2S2_DIVx: (x = 1...31)
    \param[out] none
    \retval     none
*/
void rcu_i2s2_clock_config(uint32_t i2s2_clock_source, uint32_t i2s2_clock_div)
{
    uint32_t reg;

    reg = RCU_CFG1;
    /* reset the I2S2SEL bit and set according to i2s2_clock_source */
    reg &= ~(RCU_CFG1_I2S2SEL);
    RCU_CFG1 = (reg | (i2s2_clock_source & RCU_CFG1_I2S2SEL));

    reg = RCU_CFG2;
    reg &= ~(RCU_CFG2_I2S2DIV);
    RCU_CFG2 = (reg | (i2s2_clock_div & RCU_CFG2_I2S2DIV));
}

/*!
    \brief      configure the OSPI clock source selection (API_ID(0x001BU))
    \param[in]  ospi_clock_source: ospi clock source selection
                only one parameter can be selected which is shown as below:
      \arg        RCU_OSPISRC_HCLK: HCLK clock selected as OSPI source clock
      \arg        RCU_OSPISRC_PLL0: PLL_VCO selected as OSPI source clock
      \arg        RCU_OSPISRC_PLL1: PLL_VCO2 clock selected as OSPI source clock
      \arg        RCU_OSPISRC_IRC8M: IRC8M selected as OSPI source clock
    \param[out] none
    \retval     none
*/
void rcu_ospi_clock_config(uint32_t ospi_clock_source)
{
    uint32_t reg;
    reg = RCU_CFG2;
    /* reset the OSPISEL bit and set according to ospi_clock_source */
    reg &= ~RCU_CFG2_OSPISEL;
    RCU_CFG2 = (reg | (ospi_clock_source & RCU_CFG2_OSPISEL));
}

/*!
    \brief      configure the LXTAL drive capability (API_ID(0x001CU))
    \param[in]  lxtal_dricap: drive capability of LXTAL
                only one parameter can be selected which is shown as below:
      \arg        RCU_LXTAL_LOWDRI: lower driving capability
      \arg        RCU_LXTAL_MED_LOWDRI: medium low driving capability
      \arg        RCU_LXTAL_MED_HIGHDRI: medium high driving capability
      \arg        RCU_LXTAL_HIGHDRI: higher driving capability
    \param[out] none
    \retval     none
*/
void rcu_lxtal_drive_capability_config(uint32_t lxtal_dricap)
{
    uint32_t reg;

    reg = RCU_BDCTL;

    /* reset the LXTALDRI bits and set according to lxtal_dricap */
    reg &= ~RCU_BDCTL_LXTALDRI;
    RCU_BDCTL = (reg | (lxtal_dricap & RCU_BDCTL_LXTALDRI));
}

/*!
    \brief      wait for oscillator stabilization flags is SET or oscillator startup is timeout (API_ID(0x001DU))
    \param[in]  osci: oscillator types, refer to rcu_osci_type_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_HXTAL: high speed crystal oscillator(HXTAL)
      \arg        RCU_LXTAL: low speed crystal oscillator(LXTAL)
      \arg        RCU_IRC8M: internal 8M RC oscillators(IRC8M)
      \arg        RCU_IRC48M: internal 48M RC oscillators(IRC48M)
      \arg        RCU_IRC40K: internal 40K RC oscillator(IRC40K)
      \arg        RCU_PLL0_CK: phase locked loop 0(PLL0)
      \arg        RCU_PLL1_CK: phase locked loop 1(PLL1)
    \param[out] none
    \retval     ErrStatus: SUCCESS or ERROR
*/
ErrStatus rcu_osci_stab_wait(rcu_osci_type_enum osci)
{
    uint32_t stb_cnt = 0U;
    ErrStatus reval = ERROR;
    FlagStatus osci_stat = RESET;

    switch(osci) {
    /* wait HXTAL stable */
    case RCU_HXTAL:
        while((RESET == osci_stat) && (HXTAL_STARTUP_TIMEOUT != stb_cnt)) {
            osci_stat = rcu_flag_get(RCU_FLAG_HXTALSTB);
            stb_cnt++;
        }

        /* check whether flag is set or not */
        if(RESET != rcu_flag_get(RCU_FLAG_HXTALSTB)) {
            reval = SUCCESS;
        }
        break;

    /* wait LXTAL stable */
    case RCU_LXTAL:
        while((RESET == osci_stat) && (LXTAL_STARTUP_TIMEOUT != stb_cnt)) {
            osci_stat = rcu_flag_get(RCU_FLAG_LXTALSTB);
            stb_cnt++;
        }

        /* check whether flag is set or not */
        if(RESET != rcu_flag_get(RCU_FLAG_LXTALSTB)) {
            reval = SUCCESS;
        }
        break;

    /* wait IRC8M stable */
    case RCU_IRC8M:
        while((RESET == osci_stat) && (IRC8M_STARTUP_TIMEOUT != stb_cnt)) {
            osci_stat = rcu_flag_get(RCU_FLAG_IRC8MSTB);
            stb_cnt++;
        }

        /* check whether flag is set or not */
        if(RESET != rcu_flag_get(RCU_FLAG_IRC8MSTB)) {
            reval = SUCCESS;
        }
        break;

    /* wait IRC48M stable */
    case RCU_IRC48M:
        while((RESET == osci_stat) && (OSC_STARTUP_TIMEOUT != stb_cnt)) {
            osci_stat = rcu_flag_get(RCU_FLAG_IRC48MSTB);
            stb_cnt++;
        }

        /* check whether flag is set or not */
        if(RESET != rcu_flag_get(RCU_FLAG_IRC48MSTB)) {
            reval = SUCCESS;
        }
        break;

    /* wait IRC40K stable */
    case RCU_IRC40K:
        while((RESET == osci_stat) && (OSC_STARTUP_TIMEOUT != stb_cnt)) {
            osci_stat = rcu_flag_get(RCU_FLAG_IRC40KSTB);
            stb_cnt++;
        }

        /* check whether flag is set or not */
        if(RESET != rcu_flag_get(RCU_FLAG_IRC40KSTB)) {
            reval = SUCCESS;
        }
        break;

    /* wait PLL stable */
    case RCU_PLL0_CK:
        while((RESET == osci_stat) && (OSC_STARTUP_TIMEOUT != stb_cnt)) {
            osci_stat = rcu_flag_get(RCU_FLAG_PLL0STB);
            stb_cnt++;
        }

        /* check whether flag is set or not */
        if(RESET != rcu_flag_get(RCU_FLAG_PLL0STB)) {
            reval = SUCCESS;
        }
        break;
    /* wait PLL1 stable */
    case RCU_PLL1_CK:
        while((RESET == osci_stat) && (OSC_STARTUP_TIMEOUT != stb_cnt)) {
            osci_stat = rcu_flag_get(RCU_FLAG_PLL1STB);
            stb_cnt++;
        }

        /* check whether flag is set or not */
        if(RESET != rcu_flag_get(RCU_FLAG_PLL1STB)) {
            reval = SUCCESS;
        }
        break;
    default:
        break;
    }

    /* return value */
    return reval;
}

/*!
    \brief      turn on the oscillator (API_ID(0x001EU))
    \param[in]  osci: oscillator types, refer to rcu_osci_type_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_HXTAL: high speed crystal oscillator(HXTAL)
      \arg        RCU_LXTAL: low speed crystal oscillator(LXTAL)
      \arg        RCU_IRC8M: internal 8M RC oscillators(IRC8M)
      \arg        RCU_IRC48M: internal 48M RC oscillators(IRC48M)
      \arg        RCU_IRC40K: internal 40K RC oscillator(IRC40K)
      \arg        RCU_PLL0_CK: phase locked loop 0(PLL0)
      \arg        RCU_PLL1_CK: phase locked loop 1(PLL1)
    \param[out] none
    \retval     none
*/
void rcu_osci_on(rcu_osci_type_enum osci)
{
    RCU_REG_VAL(osci) |= BIT(RCU_BIT_POS(osci));
}

/*!
    \brief      turn off the oscillator (API_ID(0x001FU))
    \param[in]  osci: oscillator types, refer to rcu_osci_type_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_HXTAL: high speed crystal oscillator(HXTAL)
      \arg        RCU_LXTAL: low speed crystal oscillator(LXTAL)
      \arg        RCU_IRC8M: internal 8M RC oscillators(IRC8M)
      \arg        RCU_IRC48M: internal 48M RC oscillators(IRC48M)
      \arg        RCU_IRC40K: internal 40K RC oscillator(IRC40K)
      \arg        RCU_PLL0_CK: phase locked loop 0(PLL0)
      \arg        RCU_PLL1_CK: phase locked loop 1(PLL1)
    \param[out] none
    \retval     none
*/
void rcu_osci_off(rcu_osci_type_enum osci)
{
    RCU_REG_VAL(osci) &= ~BIT(RCU_BIT_POS(osci));
}

/*!
    \brief      enable the oscillator bypass mode, HXTALEN or LXTALEN must be reset before it (API_ID(0x0020U))
    \param[in]  osci: oscillator types, refer to rcu_osci_type_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_HXTAL: high speed crystal oscillator(HXTAL)
      \arg        RCU_LXTAL: low speed crystal oscillator(LXTAL)
    \param[out] none
    \retval     none
*/
void rcu_osci_bypass_mode_enable(rcu_osci_type_enum osci)
{
    uint32_t reg;

    switch(osci) {
    /* enable HXTAL to bypass mode */
    case RCU_HXTAL:
        reg = RCU_CTL;
        RCU_CTL &= ~RCU_CTL_HXTALEN;
        RCU_CTL = (reg | RCU_CTL_HXTALBPS);
        break;
    /* enable LXTAL to bypass mode */
    case RCU_LXTAL:
        reg = RCU_BDCTL;
        RCU_BDCTL &= ~RCU_BDCTL_LXTALEN;
        RCU_BDCTL = (reg | RCU_BDCTL_LXTALBPS);
        break;
    case RCU_IRC8M:
    case RCU_IRC48M:
    case RCU_IRC40K:
    case RCU_PLL0_CK:
    case RCU_PLL1_CK:
        break;
    default:
        break;
    }
}

/*!
    \brief      disable the oscillator bypass mode, HXTALEN or LXTALEN must be reset before it (API_ID(0x0021U))
    \param[in]  osci: oscillator types, refer to rcu_osci_type_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_HXTAL: high speed crystal oscillator(HXTAL)
      \arg        RCU_LXTAL: low speed crystal oscillator(LXTAL)
    \param[out] none
    \retval     none
*/
void rcu_osci_bypass_mode_disable(rcu_osci_type_enum osci)
{
    uint32_t reg;

    switch(osci) {
    /* disable HXTAL to bypass mode */
    case RCU_HXTAL:
        reg = RCU_CTL;
        RCU_CTL &= ~RCU_CTL_HXTALEN;
        RCU_CTL = (reg & ~RCU_CTL_HXTALBPS);
        break;
    /* disable LXTAL to bypass mode */
    case RCU_LXTAL:
        reg = RCU_BDCTL;
        RCU_BDCTL &= ~RCU_BDCTL_LXTALEN;
        RCU_BDCTL = (reg & ~RCU_BDCTL_LXTALBPS);
        break;
    case RCU_IRC8M:
    case RCU_IRC48M:
    case RCU_IRC40K:
    case RCU_PLL0_CK:
    case RCU_PLL1_CK:
        break;
    default:
        break;
    }
}

/*!
    \brief      enable the HXTAL clock monitor (API_ID(0x0022U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void rcu_hxtal_clock_monitor_enable(void)
{
    RCU_CTL |= RCU_CTL_CKMEN;
}

/*!
    \brief      disable the HXTAL clock monitor (API_ID(0x0023U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void rcu_hxtal_clock_monitor_disable(void)
{
    RCU_CTL &= ~RCU_CTL_CKMEN;
}

/*!
    \brief      enable the LXTAL clock monitor (API_ID(0x0024U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void rcu_lxtal_clock_monitor_enable(void)
{
    RCU_BDCTL |= RCU_BDCTL_LCKMEN;
}

/*!
    \brief      disable the LXTAL clock monitor (API_ID(0x0025U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void rcu_lxtal_clock_monitor_disable(void)
{
    RCU_BDCTL &= ~RCU_BDCTL_LCKMEN;
}

/*!
    \brief      enable the clock frequency monitor (API_ID(0x0026U))
    \param[in]  ckfm: clock frequency monitor
                only one parameter can be selected which is shown as below:
      \arg        RCU_IRC8MCKFM: IRC8M clock frequency monitor
      \arg        RCU_HXTALCKFM: HXTAL clock frequency monitor
      \arg        RCU_PLL0PCKFM: PLL0P clock frequency monitor
      \arg        RCU_PLL1CKFM: PLL1 clock frequency monitor
      \arg        RCU_SYSCLKCKFM: SYSCLK clock frequency monitor
    \param[out] none
    \retval     none
*/
void rcu_clock_freq_monitor_enable(rcu_ckfm_enum ckfm)
{
    RCU_REG_VAL(ckfm) |= BIT(RCU_BIT_POS(ckfm));
}

/*!
    \brief      disable the clock frequency monitor (API_ID(0x0027U))
    \param[in]  ckfm: clock frequency monitor
                only one parameter can be selected which is shown as below:
      \arg        RCU_IRC8MCKFM: IRC8M clock frequency monitor
      \arg        RCU_HXTALCKFM: HXTAL clock frequency monitor
      \arg        RCU_PLL0PCKFM: PLL0P clock frequency monitor
      \arg        RCU_PLL1CKFM: PLL1 clock frequency monitor
      \arg        RCU_SYSCLKCKFM: SYSCLK clock frequency monitor
    \param[out] none
    \retval     none
*/
void rcu_clock_freq_monitor_disable(rcu_ckfm_enum ckfm)
{
    RCU_REG_VAL(ckfm) &= ~BIT(RCU_BIT_POS(ckfm));
}

/*!
    \brief      IRC8M clock frequency monitor range configuration (API_ID(0x0028U))
    \param[in]  range: IRC8M clock monitoring range
      \arg        RCU_IRC8MCKFMC_5_PERCENT: the IRC8M clock frequency monitoring range is +/-5%
      \arg        RCU_IRC8MCKFMC_10_PERCENT: the IRC8M clock frequency monitoring range is +/-10%
      \arg        RCU_IRC8MCKFMC_15_PERCENT: the IRC8M clock frequency monitoring range is +/-15%
      \arg        RCU_IRC8MCKFMC_20_PERCENT: the IRC8M clock frequency monitoring range is +/-20%
    \param[out] none
    \retval     none
*/
void rcu_irc8m_freq_monitor_config(uint32_t range)
{
    RCU_CKFMCFG0 &= ~RCU_CKFMCFG0_IRC8MCKFMC;
    RCU_CKFMCFG0 |= (range & RCU_CKFMCFG0_IRC8MCKFMC);
}

/*!
    \brief      HXTAL clock frequency monitor threshold configuration (API_ID(0x0029U))
    \param[in]  lthreshold: HXTAL clock monitoring minimum threshold (0~4095)
    \param[in]  hthreshold: HXTAL clock monitoring maximum threshold (0~4095)
    \param[out] none
    \retval     none
*/
void rcu_hxtal_monitor_threshold_config(uint32_t lthreshold, uint32_t hthreshold)
{
    RCU_CKFMCFG1 &= ~(RCU_CKFMCFG1_HXTALCKFMIN | RCU_CKFMCFG1_HXTALCKFMAX);
    RCU_CKFMCFG1 |= (((hthreshold << 1U) & RCU_CKFMCFG1_HXTALCKFMAX) | ((lthreshold << 13U) & RCU_CKFMCFG1_HXTALCKFMIN));
}

/*!
    \brief      PLL0P clock frequency monitor threshold configuration (API_ID(0x002AU))
    \param[in]  lthreshold: PLL0P clock monitoring minimum threshold (0~1023)
    \param[in]  hthreshold: PLL0P clock monitoring maximum threshold (0~1023)
    \param[out] none
    \retval     none
*/
void rcu_pll0p_monitor_threshold_config(uint32_t lthreshold, uint32_t hthreshold)
{
    RCU_CKFMCFG2 &= ~(RCU_CKFMCFG2_PLL0PCKFMIN | RCU_CKFMCFG2_PLL0PCKFMAX);
    RCU_CKFMCFG2 |= (((hthreshold << 1U) & RCU_CKFMCFG2_PLL0PCKFMAX) | ((lthreshold << 12U) & RCU_CKFMCFG2_PLL0PCKFMIN));
}

/*!
    \brief      PLL1 clock frequency monitor threshold configuration (API_ID(0x002BU))
    \param[in]  lthreshold: PLL1 clock monitoring minimum threshold (0~1023)
    \param[in]  hthreshold: PLL1 clock monitoring maximum threshold (0~1023)
    \param[out] none
    \retval     none
*/
void rcu_pll1_monitor_threshold_config(uint32_t lthreshold, uint32_t hthreshold)
{
    RCU_CKFMCFG3 &= ~(RCU_CKFMCFG3_PLL1CKFMIN | RCU_CKFMCFG3_PLL1CKFMAX);
    RCU_CKFMCFG3 |= (((hthreshold << 1U) & RCU_CKFMCFG3_PLL1CKFMAX) | ((lthreshold << 12U) & RCU_CKFMCFG3_PLL1CKFMIN));
}

/*!
    \brief      SYSCLK clock frequency monitor threshold configuration (API_ID(0x002CU))
    \param[in]  lthreshold: SYSCLK clock monitoring minimum threshold (0~1023)
    \param[in]  hthreshold: SYSCLK clock monitoring maximum threshold (0~1023)
    \param[out] none
    \retval     none
*/
void rcu_sysclk_monitor_threshold_config(uint32_t lthreshold, uint32_t hthreshold)
{
    RCU_CKFMCFG4 &= ~(RCU_CKFMCFG4_SYSCKFMIN | RCU_CKFMCFG4_SYSCKFMAX);
    RCU_CKFMCFG4 |= (((hthreshold << 1U) & RCU_CKFMCFG4_SYSCKFMAX) | ((lthreshold << 12U) & RCU_CKFMCFG4_SYSCKFMIN));
}

/*!
    \brief      deep-sleep mode voltage select (API_ID(0x002DU))
    \param[in]  dslpvsmd: deep sleep mode voltage selection mode
                only one parameter can be selected which is shown as below:
      \arg        RCU_DSLPVSMD_SYSTEM: select system default value
      \arg        RCU_DSLPVSMD_USER: select DSLPVS[2:0] value
    \param[in]  dsvol: deep sleep mode voltage
                only one parameter can be selected which is shown as below:
      \arg        RCU_DEEPSLEEP_V_1_2: core voltage is 1.2V in deep-sleep mode
      \arg        RCU_DEEPSLEEP_V_1_15: core voltage is 1.15V in deep-sleep mode
      \arg        RCU_DEEPSLEEP_V_1_1: core voltage is 1.1V in deep-sleep mode
      \arg        RCU_DEEPSLEEP_V_1_05: core voltage is 1.05V in deep-sleep mode
      \arg        RCU_DEEPSLEEP_V_1_0: core voltage is 1.0V in deep-sleep mode
      \arg        RCU_DEEPSLEEP_V_0_95: core voltage is 0.95V in deep-sleep mode
      \arg        RCU_DEEPSLEEP_V_0_9: core voltage is 0.9V in deep-sleep mode
      \arg        RCU_DEEPSLEEP_V_0_85: core voltage is 0.85V in deep-sleep mode
    \param[out] none
    \retval     none
*/
void rcu_deepsleep_voltage_set(uint32_t dslpvsmd, uint32_t dsvol)
{
    RCU_DSV &= ~(RCU_DSV_DSLPVSMD | RCU_DSV_DSLPVS);
    RCU_DSV |= ((dslpvsmd & RCU_DSV_DSLPVSMD) | (dsvol & RCU_DSV_DSLPVS));
}

/*!
    \brief      configure deep-sleep wakeup mode and startup wait time (API_ID(0x002EU))
    \param[in]  dslpwkmd: deep sleep wakeup mode
                only one parameter can be selected which is shown as below:
      \arg        RCU_DSLPWKMD_SLOW: slow wake-up mode
      \arg        RCU_DSLPWKMD_FAST: fast wake-up mode
    \param[in]  irc40kcnt: deep-sleep mode startup wait time (IRC40K cycles, 0-31)
    \param[out] none
    \retval     none
*/
void rcu_deepsleep_wakeup_config(uint32_t dslpwkmd, uint32_t irc40kcnt)
{
    RCU_DSV &= ~(RCU_DSV_DSLPWKMD | RCU_DSV_IRC40KCNT);
    RCU_DSV |= ((dslpwkmd & RCU_DSV_DSLPWKMD) | DSV_IRC40KCNT(irc40kcnt));
}

/*!
    \brief      lock RCU register (API_ID(0x002FU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void rcu_reg_lock(void)
{
    RCU_LOCK |= RCU_LOCK_LOCK;
}

/*!
    \brief      unlock RCU register (API_ID(0x0030U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void rcu_reg_unlock(void)
{
    RCU_LOCK &= ~RCU_LOCK_LOCK;
}

/*!
    \brief      get the system clock, bus and peripheral clock frequency (API_ID(0x0031U))
    \param[in]  clock: the clock frequency which to get
                only one parameter can be selected which is shown as below:
      \arg        CK_SYS: system clock frequency
      \arg        CK_AHB: AHB clock frequency
      \arg        CK_APB1: APB1 clock frequency
      \arg        CK_APB2: APB2 clock frequency
      \arg        CK_USART5: USART5 clock frequency
    \param[out] none
    \retval     uint32_t: clock frequency of system, AHB, APB1, APB2
*/
uint32_t rcu_clock_freq_get(rcu_clock_freq_enum clock)
{
    uint32_t sws, ck_freq = 0U;
    uint32_t cksys_freq, ahb_freq, apb1_freq, apb2_freq;
    uint32_t usart_freq = 0U;
    uint32_t pll0sel, pll0mf, ck_src, idx, clk_exp;
    uint32_t prediv0, prediv1, pll1mf, pll0div;

    /* exponent of AHB, APB1 and APB2 clock divider */
    uint8_t ahb_exp[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 6, 7, 8, 9};
    uint8_t apb1_exp[8] = {0, 0, 0, 0, 1, 2, 3, 4};
    uint8_t apb2_exp[8] = {0, 0, 0, 0, 1, 2, 3, 4};

    sws = GET_BITS(RCU_CFG0, 2, 3);
    switch(sws) {
    /* IRC8M is selected as CK_SYS */
    case SEL_IRC8M:
        cksys_freq = IRC8M_VALUE;
        break;
    /* HXTAL is selected as CK_SYS */
    case SEL_HXTAL:
        cksys_freq = HXTAL_VALUE;
        break;
    /* PLL0 is selected as CK_SYS */
    case SEL_PLL0P:
        /* get PLL0 clock source selection: RCU_CFG1 bits[31:30] */
        pll0sel = GET_BITS(RCU_CFG1, 30, 31);

        switch(pll0sel) {
        case 0U:
            /* IRC8M clock selected as source clock of PLL0 */
            ck_src = IRC8M_VALUE;
            break;
        case 1U:
            /* IRC48M clock selected as source clock of PLL0 */
            ck_src = IRC48M_VALUE;
            break;
        case 2U:
            /* HXTAL clock selected as source clock of PLL0 */
            ck_src = HXTAL_VALUE;
            break;
        case 3U:
            /* CK_PLL1 clock selected as source clock of PLL0 */
            /* PLL1 source is HXTAL or IRC48M, determined by PLL1SEL (RCU_CFG0 bit16) */
            if(0U != (RCU_CFG0 & RCU_CFG0_PLL1SEL)) {
                /* IRC48M selected as PLL1 source */
                ck_src = IRC48M_VALUE;
            } else {
                /* HXTAL selected as PLL1 source */
                ck_src = HXTAL_VALUE;
            }
            /* PREDIV1 division factor: RCU_CFG1 bits[7:4], divider = PREDIV1 + 1 */
            prediv1 = GET_BITS(RCU_CFG1, 4, 7) + 1U;
            ck_src /= prediv1;
            /* PLL1MF: RCU_CFG1 bits[13:8], multiplier = PLL1MF + 1 (min 4) */
            pll1mf = GET_BITS(RCU_CFG1, 8, 13);
            if(pll1mf < 4U) {
                pll1mf = 4U;
            }
            ck_src *= pll1mf;
            break;
        default:
            ck_src = IRC8M_VALUE;
            break;
        }

        /* PREDIV0 division factor: RCU_CFG1 bits[3:0], divider = PREDIV0 + 1 */
        prediv0 = GET_BITS(RCU_CFG1, 0, 3) + 1U;
        ck_src /= prediv0;

        /* PLL0MF: multiplication factor
         * PLL0MF[6:0] = {RCU_CFG0[30:29], RCU_CFG0[27], RCU_CFG0[21:18]}
         * 0x00~0x04: x5
         * 0x05~0x7F: multiplier = PLL0MF + 1 (i.e., x6 ~ x128)
         */
        pll0mf = GET_BITS(RCU_CFG0, 18, 21);
        if(0U != (RCU_CFG0 & RCU_CFG0_PLL0MF_4)) {
            pll0mf |= 0x10U;
        }
        /* Get bits 5-6 of PLL0MF from bits 29-30 of CFG0 */
        pll0mf |= (GET_BITS(RCU_CFG0, 29, 30) << 5U);

        /* calculate multiplication factor value */
        if(pll0mf < 5U) {
            /* 0x00~0x04: x5 */
            pll0mf = 5U;
        } else {
            /* 0x05~0x7F: multiplier = PLL0MF + 1 */
            pll0mf = pll0mf + 1U;
        }

        ck_src *= pll0mf;

        /* PLL0DIV: division factor, RCU_CFG1 bits[22:19], divider = PLL0DIV + 1 */
        pll0div = GET_BITS(RCU_CFG1, 19, 22) + 1U;
        cksys_freq = ck_src / pll0div;

        break;
    /* IRC8M is selected as CK_SYS */
    default:
        cksys_freq = IRC8M_VALUE;
        break;
    }

    /* calculate AHB clock frequency */
    idx = GET_BITS(RCU_CFG0, 4, 7);
    clk_exp = ahb_exp[idx];
    ahb_freq = cksys_freq >> clk_exp;

    /* calculate APB1 clock frequency */
    idx = GET_BITS(RCU_CFG0, 8, 10);
    clk_exp = apb1_exp[idx];
    apb1_freq = ahb_freq >> clk_exp;

    /* calculate APB2 clock frequency */
    idx = GET_BITS(RCU_CFG0, 11, 13);
    clk_exp = apb2_exp[idx];
    apb2_freq = ahb_freq >> clk_exp;

    /* return the clocks frequency */
    switch(clock) {
    case CK_SYS:
        ck_freq = cksys_freq;
        break;
    case CK_AHB:
        ck_freq = ahb_freq;
        break;
    case CK_APB1:
        ck_freq = apb1_freq;
        break;
    case CK_APB2:
        ck_freq = apb2_freq;
        break;
    case CK_USART5:
        /* calculate USART5 clock frequency */
        if(RCU_USART5SRC_CKAPB2 == (RCU_CFG2 & RCU_CFG2_USART5SEL)) {
            usart_freq = apb2_freq;
        } else if(RCU_USART5SRC_CKSYS == (RCU_CFG2 & RCU_CFG2_USART5SEL)) {
            usart_freq = cksys_freq;
        } else if(RCU_USART5SRC_LXTAL == (RCU_CFG2 & RCU_CFG2_USART5SEL)) {
            usart_freq = LXTAL_VALUE;
        } else if(RCU_USART5SRC_IRC8M == (RCU_CFG2 & RCU_CFG2_USART5SEL)) {
            usart_freq = IRC8M_VALUE;
        } else {
            /* do nothing */
        }
        ck_freq = usart_freq;
        break;
    default:
        break;
    }
    return ck_freq;
}

/*!
    \brief      get the clock stabilization and peripheral reset flags (API_ID(0x0032U))
    \param[in]  flag: the clock stabilization and periphral reset flags, refer to rcu_flag_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_FLAG_IRC8MSTB: IRC8M stabilization flag
      \arg        RCU_FLAG_HXTALSTB: HXTAL stabilization flag
      \arg        RCU_FLAG_PLL0STB: PLL0 stabilization flag
      \arg        RCU_FLAG_PLL1STB: PLL1 stabilization flag
      \arg        RCU_FLAG_LXTALSTB: LXTAL stabilization flag
      \arg        RCU_FLAG_RTCHENF: RTC high frequency clock enable flag
      \arg        RCU_FLAG_IRC40KSTB: IRC40K stabilization flag
      \arg        RCU_FLAG_IRC48MSTB: IRC48M stabilization flag
      \arg        RCU_FLAG_BORRST: BOR reset flag
      \arg        RCU_FLAG_EPRST: external PIN reset flag
      \arg        RCU_FLAG_PORRST: power reset flag
      \arg        RCU_FLAG_SWRST: software reset flag
      \arg        RCU_FLAG_FWDGTRST: free watchdog timer reset flag
      \arg        RCU_FLAG_WWDGTRST: window watchdog timer reset flag
      \arg        RCU_FLAG_LPRST: low-power reset flag
      \arg        RCU_FLAG_IRC8MCKFFF: IRC8M clock frequency failure flag
      \arg        RCU_FLAG_HXTALCKFFF: HXTAL clock frequency failure flag
      \arg        RCU_FLAG_PLL0PCKFFF: PLL0P clock frequency failure flag
      \arg        RCU_FLAG_PLL1CKFFF: PLL1 clock frequency failure flag
      \arg        RCU_FLAG_SYSCKFFF: SYSCLK clock frequency failure flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus rcu_flag_get(rcu_flag_enum flag)
{
    FlagStatus ret_status = RESET;
    /* get the rcu flag */
    if(RESET != (RCU_REG_VAL(flag) & BIT(RCU_BIT_POS(flag)))) {
        ret_status = SET;
    }
    return ret_status;
}

/*!
    \brief      clear all the reset flag (API_ID(0x0033U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void rcu_all_reset_flag_clear(void)
{
    RCU_RSTSCK |= RCU_RSTSCK_RSTFC;
}

/*!
    \brief      enable the stabilization interrupt (API_ID(0x0034U))
    \param[in]  interrupt clock stabilization interrupt, refer to rcu_int_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_INT_IRC40KSTB: IRC40K stabilization interrupt enable
      \arg        RCU_INT_LXTALSTB: LXTAL stabilization interrupt enable
      \arg        RCU_INT_IRC8MSTB: IRC8M stabilization interrupt enable
      \arg        RCU_INT_HXTALSTB: HXTAL stabilization interrupt enable
      \arg        RCU_INT_PLL0STB: PLL0 stabilization interrupt enable
      \arg        RCU_INT_PLL1STB: PLL1 stabilization interrupt enable
      \arg        RCU_INT_LCKM: LXTAL clock stuck interrupt enable
      \arg        RCU_INT_IRC48MSTB: IRC48M stabilization interrupt enable
      \arg        RCU_INT_IRC8MCKFFIE: IRC8M clock frequency failure interrupt enable
      \arg        RCU_INT_HXTALCKFFIE: HXTAL clock frequency failure interrupt enable
      \arg        RCU_INT_PLL0PCKFFIE: PLL0P clock frequency failure interrupt enable
      \arg        RCU_INT_PLL1CKFFIE: PLL1 clock frequency failure interrupt enable
      \arg        RCU_INT_SYSCKFFIE: SYSCLK clock frequency failure interrupt enable
    \param[out] none
    \retval     none
*/
void rcu_interrupt_enable(rcu_int_enum interrupt)
{
    RCU_REG_VAL(interrupt) |= BIT(RCU_BIT_POS(interrupt));
}

/*!
    \brief      disable the stabilization interrupt (API_ID(0x0035U))
    \param[in]  interrupt: clock stabilization interrupt, refer to rcu_int_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_INT_IRC40KSTB: IRC40K stabilization interrupt disable
      \arg        RCU_INT_LXTALSTB: LXTAL stabilization interrupt disable
      \arg        RCU_INT_IRC8MSTB: IRC8M stabilization interrupt disable
      \arg        RCU_INT_HXTALSTB: HXTAL stabilization interrupt disable
      \arg        RCU_INT_PLL0STB: PLL0 stabilization interrupt disable
      \arg        RCU_INT_PLL1STB: PLL1 stabilization interrupt disable
      \arg        RCU_INT_LCKM: LXTAL clock stuck interrupt disable
      \arg        RCU_INT_IRC48MSTB: IRC48M stabilization interrupt disable
      \arg        RCU_INT_IRC8MCKFFIE: IRC8M clock frequency failure interrupt disable
      \arg        RCU_INT_HXTALCKFFIE: HXTAL clock frequency failure interrupt disable
      \arg        RCU_INT_PLL0PCKFFIE: PLL0P clock frequency failure interrupt disable
      \arg        RCU_INT_PLL1CKFFIE: PLL1 clock frequency failure interrupt disable
      \arg        RCU_INT_SYSCKFFIE: SYSCLK clock frequency failure interrupt disable
    \param[out] none
    \retval     none
*/
void rcu_interrupt_disable(rcu_int_enum interrupt)
{
    RCU_REG_VAL(interrupt) &= ~BIT(RCU_BIT_POS(interrupt));
}

/*!
    \brief      get the clock stabilization interrupt and ckm flags (API_ID(0x0036U))
    \param[in]  int_flag: interrupt and ckm flags, refer to rcu_int_flag_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_INT_FLAG_IRC40KSTB: IRC40K stabilization interrupt flag
      \arg        RCU_INT_FLAG_LXTALSTB: LXTAL stabilization interrupt flag
      \arg        RCU_INT_FLAG_IRC8MSTB: IRC8M stabilization interrupt flag
      \arg        RCU_INT_FLAG_HXTALSTB: HXTAL stabilization interrupt flag
      \arg        RCU_INT_FLAG_PLL0STB: PLL0 stabilization interrupt flag
      \arg        RCU_INT_FLAG_PLL1STB: PLL1 stabilization interrupt flag
      \arg        RCU_INT_FLAG_LCKM: LXTAL clock stuck interrupt flag
      \arg        RCU_INT_FLAG_CKM: HXTAL clock stuck interrupt flag
      \arg        RCU_INT_FLAG_IRC48MSTB: IRC48M stabilization interrupt flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus rcu_interrupt_flag_get(rcu_int_flag_enum int_flag)
{
    FlagStatus ret_status = RESET;
    /* get the rcu interrupt flag */
    if(RESET != (RCU_REG_VAL(int_flag) & BIT(RCU_BIT_POS(int_flag)))) {
        ret_status = SET;
    }
    return ret_status;
}

/*!
    \brief      clear the interrupt flags (API_ID(0x0037U))
    \param[in]  int_flag: clock stabilization and stuck interrupt flags clear, refer to rcu_int_flag_clear_enum
                only one parameter can be selected which is shown as below:
      \arg        RCU_INT_FLAG_IRC40KSTB_CLR: IRC40K stabilization interrupt flag clear
      \arg        RCU_INT_FLAG_LXTALSTB_CLR: LXTAL stabilization interrupt flag clear
      \arg        RCU_INT_FLAG_IRC8MSTB_CLR: IRC8M stabilization interrupt flag clear
      \arg        RCU_INT_FLAG_HXTALSTB_CLR: HXTAL stabilization interrupt flag clear
      \arg        RCU_INT_FLAG_PLL0STB_CLR: PLL0 stabilization interrupt flag clear
      \arg        RCU_INT_FLAG_PLL1STB_CLR: PLL1 stabilization interrupt flag clear
      \arg        RCU_INT_FLAG_LCKM_CLR: LXTAL clock stuck interrupt flag clear
      \arg        RCU_INT_FLAG_CKM_CLR: HXTAL clock stuck interrupt flag clear
      \arg        RCU_INT_FLAG_IRC48MSTB_CLR: IRC48M stabilization interrupt flag clear
      \arg        RCU_INT_IRC8MCKFFC: IRC8M clock frequency failure flag clear
      \arg        RCU_INT_HXTALCKFFC: HXTAL clock frequency failure flag clear
      \arg        RCU_INT_PLL0PCKFFC: PLL0P clock frequency failure flag clear
      \arg        RCU_INT_PLL1CKFFC: PLL1 clock frequency failure flag clear
      \arg        RCU_INT_SYSCKFFC: SYSCLK clock frequency failure flag clear
    \param[out] none
    \retval     none
*/
void rcu_interrupt_flag_clear(rcu_int_flag_clear_enum int_flag)
{
    RCU_REG_VAL(int_flag) |= BIT(RCU_BIT_POS(int_flag));
}
