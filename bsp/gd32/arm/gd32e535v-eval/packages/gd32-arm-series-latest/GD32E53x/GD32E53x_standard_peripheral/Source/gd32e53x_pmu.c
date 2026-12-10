/*!
    \file    gd32e53x_pmu.c
    \brief   PMU driver

    \version 2026-11-17, V1.0.0, firmware for GD32E53x
*/

/*
    Copyright (c) 2026, GigaDevice Semiconductor Inc.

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

#include "gd32e53x_pmu.h"

/* PMU register bit offset */
#define PMU_BLDORF_TIMEOUT              ((uint32_t)0x000020D0U)               /*!< backup voltage stabilizer ready timeout */

/*!
    \brief      reset PMU registers (API ID(0x0001U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_deinit(void)
{
    /* reset PMU */
    rcu_periph_reset_enable(RCU_PMURST);
    rcu_periph_reset_disable(RCU_PMURST);
}

/*!
    \brief      unlock the write protection of PMU registers (API ID(0x0002U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_unlock(void)
{
    /* set the unlock bit */
    PMU_CTL0 |= PMU_CTL0_UNLOCK;
}

/*!
    \brief      lock the write protection of PMU registers (API ID(0x0003U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_lock(void)
{
    /* reset the unlock bit */
    PMU_CTL0 &= ~PMU_CTL0_UNLOCK;
}

/*!
    \brief      select VDD low voltage detector threshold (API ID(0x0004U))
    \param[in]  lvdt_n:
                only one parameter can be selected which is shown as below:
      \arg        PMU_LVDT_0: low voltage threshold is 1.8V
      \arg        PMU_LVDT_1: low voltage threshold is 1.9V
      \arg        PMU_LVDT_2: low voltage threshold is 2.0V
      \arg        PMU_LVDT_3: low voltage threshold is 2.1V
      \arg        PMU_LVDT_4: low voltage threshold is 2.2V
      \arg        PMU_LVDT_5: low voltage threshold is 2.3V
      \arg        PMU_LVDT_6: low voltage threshold is 2.4V
      \arg        PMU_LVDT_7: low voltage threshold is 2.5V
      \arg        PMU_LVDT_8: low voltage threshold is 2.6V
      \arg        PMU_LVDT_9: low voltage threshold is 2.7V
      \arg        PMU_LVDT_10: low voltage threshold is 2.8V
      \arg        PMU_LVDT_11: low voltage threshold is 2.9V
      \arg        PMU_LVDT_12: low voltage threshold is 3.0V
      \arg        PMU_LVDT_13: low voltage threshold is 3.1V
      \arg        PMU_LVDT_14: low voltage threshold is 3.2V
      \arg        PMU_LVDT_15: low voltage threshold is 3.3V
    \param[out] none
    \retval     none
*/
void pmu_lvd_select(uint32_t lvdt_n)
{
    uint32_t temp;
    temp = PMU_CTL0;
    /* clear LVDT bits */
    temp &= ~PMU_CTL0_LVDT;
    /* set LVDT bits according to lvdt_n */
    temp |= lvdt_n;
    PMU_CTL0 = temp;
}

/*!
    \brief      enable PMU VDD low voltage detector (API ID(0x0005U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_lvd_enable(void)
{
    /* enable LVD */
    PMU_CTL0 |= PMU_CTL0_LVDEN;
}

/*!
    \brief      disable PMU VDD low voltage detector (API ID(0x0006U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_lvd_disable(void)
{
    /* disable LVD */
    PMU_CTL0 &= ~PMU_CTL0_LVDEN;
}

/*!
    \brief      select PMU VDDA low voltage detector threshold (API ID(0x0007U))
    \param[in]  avdt_n:
                only one parameter can be selected which is shown as below:
      \arg        PMU_VAUVDVC_0: VDDA low voltage threshold is 1.8V
      \arg        PMU_VAUVDVC_1: VDDA low voltage threshold is 1.9V
      \arg        PMU_VAUVDVC_2: VDDA low voltage threshold is 2.0V
      \arg        PMU_VAUVDVC_3: VDDA low voltage threshold is 2.1V
      \arg        PMU_VAUVDVC_4: VDDA low voltage threshold is 2.2V
      \arg        PMU_VAUVDVC_5: VDDA low voltage threshold is 2.3V
      \arg        PMU_VAUVDVC_6: VDDA low voltage threshold is 2.4V
      \arg        PMU_VAUVDVC_7: VDDA low voltage threshold is 2.5V
      \arg        PMU_VAUVDVC_8: VDDA low voltage threshold is 2.6V
      \arg        PMU_VAUVDVC_9: VDDA low voltage threshold is 2.7V
      \arg        PMU_VAUVDVC_10: VDDA low voltage threshold is 2.8V
      \arg        PMU_VAUVDVC_11: VDDA low voltage threshold is 2.9V
      \arg        PMU_VAUVDVC_12: VDDA low voltage threshold is 3.0V
      \arg        PMU_VAUVDVC_13: VDDA low voltage threshold is 3.1V
      \arg        PMU_VAUVDVC_14: VDDA low voltage threshold is 3.2V
      \arg        PMU_VAUVDVC_15: VDDA low voltage threshold is 3.3V
    \param[out] none
    \retval     none
*/
void pmu_vauvd_select(uint32_t vauvdt_n)
{
    uint32_t temp;
    temp = PMU_CTL0;
    /* clear VAUVDVC bits */
    temp &= ~PMU_CTL0_VAUVDVC;
    /* set VAUVDVC bits according to vauvdt_n */
    temp |= vauvdt_n;
    PMU_CTL0 = temp;
}

/*!
    \brief      enable PMU VDDA low voltage detector (API ID(0x0008U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_vauvd_enable(void)
{
    /* enable VAUVD */
    PMU_CTL0 |= PMU_CTL0_VAUVDEN;
}

/*!
    \brief      disable PMU VDDA low voltage detector (API ID(0x0009U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_vauvd_disable(void)
{
    /* disable VAUVD */
    PMU_CTL0 &= ~PMU_CTL0_VAUVDEN;
}

/*!
    \brief      select PMU vcore over voltage detector threshold (API ID(0x000AU))
    \param[in]  ovdt_n:
                only one parameter can be selected which is shown as below:
      \arg        PMU_VOVDVC_0: voltage threshold is 1.25V
      \arg        PMU_VOVDVC_1: voltage threshold is 1.30V
      \arg        PMU_VOVDVC_2: voltage threshold is 1.35V
      \arg        PMU_VOVDVC_3: voltage threshold is 1.40V
    \param[out] none
    \retval     none
*/
void pmu_vovd_select(uint32_t vovdt_n)
{
    uint32_t temp;
    temp = PMU_CTL0;
    /* clear VOVDVC bits */
    temp &= ~PMU_CTL0_VOVDVC;
    /* set VOVDVC bits according to ovdt_n */
    temp |= vovdt_n;
    PMU_CTL0 = temp;
}

/*!
    \brief      enable PMU vcore over voltage detector (API ID(0x000BU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_vovd_enable(void)
{
    PMU_CTL0 |= PMU_CTL0_VOVDEN;
}

/*!
    \brief      disable PMU vcore over voltage detector (API ID(0x000CU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_vovd_disable(void)
{
    PMU_CTL0 &= ~PMU_CTL0_VOVDEN;
}

/*!
    \brief      select PMU vcore under voltage detector threshold (API ID(0x000DU))
    \param[in]  uvdt_n:
                only one parameter can be selected which is shown as below:
      \arg        PMU_VUVDVC_0: voltage threshold is 1.075V
      \arg        PMU_VUVDVC_1: voltage threshold is 0.975V
      \arg        PMU_VUVDVC_2: voltage threshold is 0.875V
    \param[out] none
    \retval     none
*/
void pmu_vuvd_select(uint32_t vuvdt_n)
{
    uint32_t temp;
    temp = PMU_CTL0;
    /* clear VUVDVC bits */
    temp &= ~PMU_CTL0_VUVDVC;
    /* set VUVDVC bits according to uvdt_n */
    temp |= vuvdt_n;
    PMU_CTL0 = temp;
}

/*!
    \brief      enable PMU vcore under voltage detector (API ID(0x000EU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_vuvd_enable(void)
{
    PMU_CTL0 |= PMU_CTL0_VUVDEN;
}

/*!
    \brief      disable PMU vcore under voltage detector (API ID(0x000FU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_vuvd_disable(void)
{
    PMU_CTL0 &= ~PMU_CTL0_VUVDEN;
}

/*!
    \brief      PMU vcore over voltage digital noise filter (API ID(0x0010U))
    \param[in]  dnf: digital noise filter 0~255
    \param[out] none
    \retval     none
*/
void pmu_vovd_filter(uint32_t vovd_dnf)
{
    uint32_t temp;
    temp = PMU_CTL2;
    temp &= ~PMU_CTL2_VOVDO_DNF;
    temp |= vovd_dnf;
    PMU_CTL2 = temp;
}

/*!
    \brief      PMU vcore under voltage digital noise filter (API ID(0x0011U))
    \param[in]  dnf: digital noise filter 0~255
    \param[out] none
    \retval     none
*/
void pmu_vuvd_filter(uint32_t vuvd_dnf)
{
    uint32_t temp;
    temp = PMU_CTL2;
    temp &= ~PMU_CTL2_VUVDO_DNF;
    temp |= vuvd_dnf << 8U;
    PMU_CTL2 = temp;
}

/*!
    \brief      select vdd over voltage detector threshold (API ID(0x0012U))
    \param[in]  ovdt_n:
                only one parameter can be selected which is shown as below:
      \arg        PMU_OVDT_0: VDD over voltage threshold is 3.65V
      \arg        PMU_OVDT_1: VDD over voltage threshold is 3.75V
      \arg        PMU_OVDT_2: VDD over voltage threshold is 3.85V
      \arg        PMU_OVDT_3: VDD over voltage threshold is 3.95V
    \param[out] none
    \retval     none
*/
void pmu_ovd_select(uint32_t ovdt_n)
{
    uint32_t temp;
    temp = PMU_CTL3;
    /* clear OVDT bits */
    temp &= ~PMU_CTL3_OVDT;
    /* set OVDT bits according to ovdt_n */
    temp |= ovdt_n;
    PMU_CTL3 = temp;
}

/*!
    \brief      enable PMU vdd over voltage detector (API ID(0x0013U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_ovd_enable(void)
{
    /* enable OVD */
    PMU_CTL3 |= PMU_CTL3_OVDEN;
}

/*!
    \brief      disable PMU vdd over voltage detector (API ID(0x0014U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_ovd_disable(void)
{
    /* disable OVD */
    PMU_CTL3 &= ~PMU_CTL3_OVDEN;
}

/*!
    \brief      select vdda over voltage detector threshold (API ID(0x0015U))
    \param[in]  ovdt_n:
                only one parameter can be selected which is shown as below:
      \arg        PMU_VAOVDVC_0: VDDA over voltage threshold is 3.65V
      \arg        PMU_VAOVDVC_1: VDDA over voltage threshold is 3.75V
      \arg        PMU_VAOVDVC_2: VDDA over voltage threshold is 3.85V
      \arg        PMU_VAOVDVC_3: VDDA over voltage threshold is 3.95V
    \param[out] none
    \retval     none
*/
void pmu_vaovd_select(uint32_t vaovdt_n)
{
    uint32_t temp;
    temp = PMU_CTL3;
    /* clear VAOVDT bits */
    temp &= ~PMU_CTL3_VAOVDVC;
    /* set OVDT bits according to ovdt_n */
    temp |= vaovdt_n;
    PMU_CTL3 = temp;
}

/*!
    \brief      enable PMU vdda over voltage detector (API ID(0x0016U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_vaovd_enable(void)
{
    /* enable VAOVD */
    PMU_CTL3 |= PMU_CTL3_VAOVDEN;
}

/*!
    \brief      disable PMU vdda over voltage detector (API ID(0x0017U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_vaovd_disable(void)
{
    /* disable VAOVD */
    PMU_CTL3 &= ~PMU_CTL3_VAOVDEN;
}

/*!
    \brief      enter sleep mode (API ID(0x0018U))
    \param[in]  sleepmodecmd:
                only one parameter can be selected which is shown as below:
      \arg          WFI_CMD: use WFI command
      \arg          WFE_CMD: use WFE command
    \param[out] none
    \retval     none
*/
void pmu_to_sleepmode(uint8_t sleepmodecmd)
{
    /* clear sleepdeep bit of Cortex-M33 system control register */
    SCB->SCR &= ~((uint32_t)SCB_SCR_SLEEPDEEP_Msk);

    /* select WFI or WFE command to enter sleep mode */
    if(WFI_CMD == sleepmodecmd) {
        __WFI();
    } else {
        __SEV();
        __WFE();
        __WFE();
    }
}

/*!
    \brief      enter deepsleep mode (API ID(0x0019U))
    \param[in]  ldo:
                only one parameter can be selected which is shown as below:
      \arg        PMU_LDO_NORMAL: LDO operates normally when PMU enter deepsleep mode
      \arg        PMU_LDO_LOWPOWER: LDO work at low power mode when PMU enter deepsleep mode
    \param[in]  deepsleepmodecmd:
                only one parameter can be selected which is shown as below:
      \arg        WFI_CMD: use WFI command
      \arg        WFE_CMD: use WFE command
    \param[out] none
    \retval     none
*/
void pmu_to_deepsleepmode(uint32_t ldo, uint8_t deepsleepmodecmd)
{
    /* clear stbmod and ldolp bits */
    PMU_CTL0 &= ~((uint32_t)(PMU_CTL0_STBMOD | PMU_CTL0_LDOLP));

    /* clear deep-sleep 1 mode enable bit */
    PMU_CTL1 &= ~PMU_CTL1_DPMOD1;

    /* set ldolp bit according to ldo */
    PMU_CTL0 |= ldo;

    /* set sleepdeep bit of Cortex-M33 system control register */
    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;

    /* select WFI or WFE command to enter deepsleep mode */
    if(WFI_CMD == deepsleepmodecmd) {
        __WFI();
    } else {
        __SEV();
        __WFE();
        __WFE();
    }
    /* reset sleepdeep bit of Cortex-M33 system control register */
    SCB->SCR &= ~((uint32_t)SCB_SCR_SLEEPDEEP_Msk);
}

/*!
    \brief      enter deepsleep mode 1 (API ID(0x001AU))
    \param[in]  ldo:
                only one parameter can be selected which is shown as below:
      \arg        PMU_LDO_NORMAL: LDO operates normally when PMU enter deepsleep mode
      \arg        PMU_LDO_LOWPOWER: LDO work at low power mode when PMU enter deepsleep mode
    \param[in]  deepsleepmode1cmd:
                only one parameter can be selected which is shown as below:
      \arg        WFI_CMD: use WFI command
      \arg        WFE_CMD: use WFE command
    \param[out] none
    \retval     none
*/
void pmu_to_deepsleepmode_1(uint32_t ldo, uint8_t deepsleepmode1cmd)
{
    /* clear stbmod and ldolp bits */
    PMU_CTL0 &= ~((uint32_t)(PMU_CTL0_STBMOD | PMU_CTL0_LDOLP));

    /* enable deep-sleep 1 mode */
    PMU_CTL1 |= PMU_CTL1_DPMOD1;

    /* set ldolp bit according to ldo */
    PMU_CTL0 |= ldo;

    /* set sleepdeep bit of Cortex-M33 system control register */
    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;

    /* select WFI or WFE command to enter deepsleep mode 1 */
    if(WFI_CMD == deepsleepmode1cmd) {
        __WFI();
    } else {
        __SEV();
        __WFE();
        __WFE();
    }

    /* reset sleepdeep bit of Cortex-M33 system control register */
    SCB->SCR &= ~((uint32_t)SCB_SCR_SLEEPDEEP_Msk);
    PMU_CTL1 &= ~PMU_CTL1_DPMOD1;
}

/*!
    \brief      enter standby mode (API ID(0x001BU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_to_standbymode(void)
{
    /* set stbmod bit */
    PMU_CTL0 |= PMU_CTL0_STBMOD;

    /* reset wakeup flag */
    PMU_CTL0 |= PMU_CTL0_WURST;

    /* set sleepdeep bit of Cortex-M33 system control register */
    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;

    REG32(0xE000E010U) &= 0x00010004U;
    REG32(0xE000E180U)  = 0XFFFFFFF7U;
    REG32(0xE000E184U)  = 0XFFFFFDFFU;
    REG32(0xE000E188U)  = 0xFFFFFFFFU;
    REG32(0xE000E18CU)  = 0xFFFFFFFFU;

    /* select WFI command to enter standby mode */
    __WFI();
}

/*!
    \brief      enable PMU wakeup pin (API ID(0x001CU))
    \param[in]  wakeup_pin:
                one or more parameters can be selected which are shown as below:
      \arg        PMU_WAKEUP_PIN0: WKUP Pin 0 (PA0)
      \arg        PMU_WAKEUP_PIN1: WKUP Pin 1 (PC13)
      \arg        PMU_WAKEUP_PIN2: WKUP Pin 2 (PE6)
      \arg        PMU_WAKEUP_PIN3: WKUP Pin 3 (PA2)
      \arg        PMU_WAKEUP_PIN4: WKUP Pin 4 (PC5)
      \arg        PMU_WAKEUP_PIN5: WKUP Pin 5 (PB5)
      \arg        PMU_WAKEUP_PIN6: WKUP Pin 6 (PB15)
      \arg        PMU_WAKEUP_PIN7: WKUP Pin 7 (PB9)
      \arg        PMU_WAKEUP_PIN8: WKUP Pin 8 (PD4)
      \arg        PMU_WAKEUP_PIN9: WKUP Pin 9 (PD9)
    \param[out] none
    \retval     none
*/
void pmu_wakeup_pin_enable(uint32_t wakeup_pin)
{
    PMU_CS0 |= wakeup_pin;
}

/*!
    \brief      disable PMU wakeup pin (API ID(0x001DU))
    \param[in]  wakeup_pin:
                one or more parameters can be selected which are shown as below:
      \arg        PMU_WAKEUP_PIN0: WKUP Pin 0 (PA0)
      \arg        PMU_WAKEUP_PIN1: WKUP Pin 1 (PC13)
      \arg        PMU_WAKEUP_PIN2: WKUP Pin 2 (PE6)
      \arg        PMU_WAKEUP_PIN3: WKUP Pin 3 (PA2)
      \arg        PMU_WAKEUP_PIN4: WKUP Pin 4 (PC5)
      \arg        PMU_WAKEUP_PIN5: WKUP Pin 5 (PB5)
      \arg        PMU_WAKEUP_PIN6: WKUP Pin 6 (PB15)
      \arg        PMU_WAKEUP_PIN7: WKUP Pin 7 (PB9)
      \arg        PMU_WAKEUP_PIN8: WKUP Pin 8 (PD4)
      \arg        PMU_WAKEUP_PIN9: WKUP Pin 9 (PD9)
    \param[out] none
    \retval     none
*/
void pmu_wakeup_pin_disable(uint32_t wakeup_pin)
{
    PMU_CS0 &= ~wakeup_pin;
}

/*!
    \brief      PMU wakeup pin input polarity config (API ID(0x001EU))
    \param[in]  wakeup_pin:
                only one parameter can be selected which are shown as below:
      \arg        PMU_WAKEUP_PIN0_INVERT: WKUP Pin 0 (PA0)
      \arg        PMU_WAKEUP_PIN1_INVERT: WKUP Pin 1 (PC13)
      \arg        PMU_WAKEUP_PIN2_INVERT: WKUP Pin 2 (PE6)
      \arg        PMU_WAKEUP_PIN3_INVERT: WKUP Pin 3 (PA2)
      \arg        PMU_WAKEUP_PIN4_INVERT: WKUP Pin 4 (PC5)
      \arg        PMU_WAKEUP_PIN5_INVERT: WKUP Pin 5 (PB5)
      \arg        PMU_WAKEUP_PIN6_INVERT: WKUP Pin 6 (PB15)
      \arg        PMU_WAKEUP_PIN7_INVERT: WKUP Pin 7 (PB9)
      \arg        PMU_WAKEUP_PIN8_INVERT: WKUP Pin 8 (PD4)
      \arg        PMU_WAKEUP_PIN9_INVERT: WKUP Pin 9 (PD9)
    \param[in]  input_polarity:
      \arg        PMU_WKUPP_PIN_NIVT: input polarity not inverted
      \arg        PMU_WKUPP_PIN_INT: input polarity inverted
    \param[out] none
    \retval     none
*/
void pmu_wakeup_pin_polarity_config(uint32_t wakeup_pin, uint32_t input_polarity)
{
    if(PMU_WKUPP_PIN_NIVT == input_polarity) {
        PMU_CTL1 &= ~wakeup_pin;
    } else {
        PMU_CTL1 |= wakeup_pin;
    }
}

/*!
    \brief      PMU wakeup pin pull mode config (API ID(0x001FU))
    \param[in]  wakeup_pin:
                only one parameter can be selected which are shown as below:
      \arg        PMU_WAKEUP_PIN0_PULLUP: WKUP Pin 0 (PA0)
      \arg        PMU_WAKEUP_PIN1_PULLUP: WKUP Pin 1 (PC13)
      \arg        PMU_WAKEUP_PIN2_PULLUP: WKUP Pin 2 (PE6)
      \arg        PMU_WAKEUP_PIN3_PULLUP: WKUP Pin 3 (PA2)
      \arg        PMU_WAKEUP_PIN4_PULLUP: WKUP Pin 4 (PC5)
      \arg        PMU_WAKEUP_PIN5_PULLUP: WKUP Pin 5 (PB5)
      \arg        PMU_WAKEUP_PIN6_PULLUP: WKUP Pin 6 (PB15)
      \arg        PMU_WAKEUP_PIN7_PULLUP: WKUP Pin 7 (PB9)
      \arg        PMU_WAKEUP_PIN8_PULLUP: WKUP Pin 8 (PD4)
      \arg        PMU_WAKEUP_PIN9_PULLUP: WKUP Pin 9 (PD9)
    \param[in]  pull_mode:
      \arg        PMU_WKUP_PIN_PD: pull-down
      \arg        PMU_WKUP_PIN_PP: pull-up
    \param[out] none
    \retval     none
*/
void pmu_wakeup_pin_pull_mode_config(uint32_t wakeup_pin, uint32_t pull_mode)
{
    if(PMU_WKUP_PIN_PD == pull_mode) {
        PMU_CTL3 &= ~wakeup_pin;
    } else {
        PMU_CTL3 |= wakeup_pin;
    }
}

/*!
    \brief      enable backup domain write (API ID(0x0020U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_backup_write_enable(void)
{
    PMU_CTL0 |= PMU_CTL0_BKPWEN;
}

/*!
    \brief      disable backup domain write (API ID(0x0021U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_backup_write_disable(void)
{
    PMU_CTL0 &= ~PMU_CTL0_BKPWEN;
}

/*!
    \brief      enable backup voltage stabilizer (API ID(0x0022U))
    \param[in]  none
    \param[out] none
    \retval     none
    \note       This function includes timeout exit scenarios.
                Modify according to the user's actual usage scenarios.
*/
void pmu_backup_voltage_stabilizer_enable(void)
{
    uint32_t timeout = PMU_BLDORF_TIMEOUT;
    uint32_t flag_status = RESET;

    PMU_CTL1 |= PMU_CTL1_BLDOON;

    /* wait until the BLDORF flag to be set */
    do {
        flag_status = PMU_CTL1 & PMU_CTL1_BLDORF;
    } while((--timeout > 0U) && ((uint32_t)RESET == flag_status));
}

/*!
    \brief      disable backup voltage stabilizer (API ID(0x0023U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_backup_voltage_stabilizer_disable(void)
{
    PMU_CTL1 &= ~PMU_CTL1_BLDOON;
}

/*!
    \brief      enable sw config value for exti Deep-sleep 1 mode (API ID(0x0024U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_deepsleep1_wkup_value_config_enable(void)
{
    PMU_PAR |= PMU_PAR_SWEN;
}

/*!
    \brief      disable sw config value for exti Deep-sleep 1 mode (API ID(0x0025U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void pmu_deepsleep1_wkup_value_config_disable(void)
{
    PMU_PAR &= ~PMU_PAR_SWEN;
}

/*!
    \brief      configure IRC counter before exit Deep-sleep1 mode (API ID(0x0026U))
    \param[in]  wait_time: 0x0~0xFF, IRC counter before exit Deep-sleep 1 mode
    \param[out] none
    \retval     none
*/
void pmu_exit_deepsleep1_wait_time_config(uint32_t wait_time)
{
    uint32_t temp;
    temp = PMU_PAR;
    temp &= ~PMU_PAR_WKPCNT;
    temp |= (uint32_t)(wait_time);
    PMU_PAR = temp;
}

/*!
    \brief      get flag state (API ID(0x0027U))
    \param[in]  flag:
                only one parameter can be selected which is shown as below:
      \arg        PMU_FLAG_WUF: wakeup flag
      \arg        PMU_FLAG_STBF: standby flag
      \arg        PMU_FLAG_LVDF: VDD low voltage flag
      \arg        PMU_FLAG_VAUVDF: VDDA low voltage flag
      \arg        PMU_FLAG_VUVDF0: Vcore under voltage record flag
      \arg        PMU_FLAG_LDOVSRF: ldo voltage ready flag
      \arg        PMU_FLAG_VAOVDF: VDD over voltage detector status flag
      \arg        PMU_FLAG_OVDF: VDD over voltage detector status flag
      \arg        PMU_FLAG_VOVDF: Vcore over voltage flag
      \arg        PMU_FLAG_VUVDF1: Vcore under voltage detector status after digital filtering flag
      \arg        PMU_FLAG_BLDORF: Backup domain voltage regulator ready status flag
      \arg        PMU_FLAG_DPF1: deep-sleep 1 mode status flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus pmu_flag_get(uint32_t flag)
{
    FlagStatus reval = RESET;

    if(PMU_REG_VAL(flag) & BIT(PMU_BIT_POS(flag))) {
        reval = SET;
    } else {
        reval = RESET;
    }

    return reval;
}

/*!
    \brief      clear flag bit (API ID(0x0028U))
    \param[in]  flag:
                only one parameter can be selected which is shown as below:
      \arg        PMU_FLAG_WUF: reset wakeup flag
      \arg        PMU_FLAG_STBF: reset standby flag
      \arg        PMU_FLAG_VUVDF0: Vcore under voltage record flag
      \arg        PMU_FLAG_DPF1: reset deep-sleep 1 mode status flag
    \param[out] none
    \retval     none
*/
void pmu_flag_clear(uint32_t flag)
{
    switch(flag) {
    case PMU_FLAG_WUF:
        /* reset wakeup flag */
        PMU_CTL0 |= PMU_CTL0_WURST;
        break;
    case PMU_FLAG_STBF:
        /* reset standby flag */
        PMU_CTL0 |= PMU_CTL0_STBRST;
        break;
    case PMU_FLAG_VUVDF0:
        /* Vcore under voltage record flag */
        PMU_CS0 |= PMU_CS0_VUVDF0;
        break;
    case PMU_FLAG_DPF1:
        /* reset deep-sleep 1 mode status flag */
        PMU_CS1 &= ~PMU_CS1_DPF1;
        break;
    default:
        break;
    }
}
