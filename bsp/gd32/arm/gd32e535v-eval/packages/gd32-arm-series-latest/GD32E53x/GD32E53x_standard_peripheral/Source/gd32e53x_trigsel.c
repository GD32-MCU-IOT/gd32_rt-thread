/*!
    \file    gd32e53x_trigsel.c
    \brief   TRIGSEL driver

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

#include "gd32e53x_trigsel.h"

/* TRIGSEL target register redefine */
#define TRIGSEL_TARGET_REG(target_periph)           (REG32(TRIGSEL + ((uint32_t)(target_periph) & BITS(2,31))))            /*!< target peripheral register */
#define TRIGSEL_TARGET_PERIPH_SHIFT(target_periph)  (((uint32_t)(target_periph) & BITS(0,1)) << 3U)                        /*!< bit offset in target peripheral register */
#define TRIGSEL_TARGET_PERIPH_MASK(target_periph)   ((uint32_t)(BITS(0,7) << TRIGSEL_TARGET_PERIPH_SHIFT(target_periph)))  /*!< bit mask in target peripheral register */

/*!
    \brief      deinitialize TRIGSEL (API_ID(0x0001U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void trigsel_deinit(void)
{
    rcu_periph_reset_enable(RCU_TRIGSELRST);
    rcu_periph_reset_disable(RCU_TRIGSELRST);
}

/*!
    \brief      set the trigger input signal for target peripheral (API_ID(0x0002U))
    \param[in]  target_periph: target peripheral value
                only one parameter can be selected which is shown as below:
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT0: output target peripheral TRIGSEL_OUT0 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT1: output target peripheral TRIGSEL_OUT1 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT2: output target peripheral TRIGSEL_OUT2 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT3: output target peripheral TRIGSEL_OUT3 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT4: output target peripheral TRIGSEL_OUT4 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT5: output target peripheral TRIGSEL_OUT5 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT6: output target peripheral TRIGSEL_OUT6 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT7: output target peripheral TRIGSEL_OUT7 pin
      \arg        TRIGSEL_OUTPUT_TIMER0_ITI: output target peripheral TIMER0_ITI
      \arg        TRIGSEL_OUTPUT_TIMER1_ITI: output target peripheral TIMER1_ITI
      \arg        TRIGSEL_OUTPUT_TIMER2_ITI: output target peripheral TIMER2_ITI
      \arg        TRIGSEL_OUTPUT_TIMER3_ITI: output target peripheral TIMER3_ITI
      \arg        TRIGSEL_OUTPUT_TIMER4_ITI: output target peripheral TIMER4_ITI
      \arg        TRIGSEL_OUTPUT_TIMER7_ITI: output target peripheral TIMER7_ITI
      \arg        TRIGSEL_OUTPUT_TIMER14_ITI: output target peripheral TIMER14_ITI
      \arg        TRIGSEL_OUTPUT_TIMER19_ITI: output target peripheral TIMER19_ITI
      \arg        TRIGSEL_OUTPUT_TIMER40_ITI: output target peripheral TIMER40_ITI
      \arg        TRIGSEL_OUTPUT_TIMER41_ITI: output target peripheral TIMER41_ITI
      \arg        TRIGSEL_OUTPUT_TIMER42_ITI: output target peripheral TIMER42_ITI
      \arg        TRIGSEL_OUTPUT_TIMER43_ITI: output target peripheral TIMER43_ITI
      \arg        TRIGSEL_OUTPUT_TIMER44_ITI: output target peripheral TIMER44_ITI
      \arg        TRIGSEL_OUTPUT_DAC0_OUT0_EXTRG: output target peripheral DAC0_OUT0_EXTRG
      \arg        TRIGSEL_OUTPUT_DAC0_OUT1_EXTRG: output target peripheral DAC0_OUT1_EXTRG
      \arg        TRIGSEL_OUTPUT_ADC0_ROUTRG: output target peripheral ADC0_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC0_INSTRG: output target peripheral ADC0_INSTRG
      \arg        TRIGSEL_OUTPUT_ADC1_ROUTRG: output target peripheral ADC1_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC1_INSTRG: output target peripheral ADC1_INSTRG
      \arg        TRIGSEL_OUTPUT_ADC2_ROUTRG: output target peripheral ADC2_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC2_INSTRG: output target peripheral ADC2_INSTRG
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN: output target peripheral TIMER0_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH0: output target peripheral TIMER0_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH1: output target peripheral TIMER0_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH2: output target peripheral TIMER0_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN: output target peripheral TIMER7_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH0: output target peripheral TIMER7_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH1: output target peripheral TIMER7_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH2: output target peripheral TIMER7_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN: output target peripheral TIMER19_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH0: output target peripheral TIMER19_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH1: output target peripheral TIMER19_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH2: output target peripheral TIMER19_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER14_BRKIN: output target peripheral TIMER14_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER40_BRKIN: output target peripheral TIMER40_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER41_BRKIN: output target peripheral TIMER41_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER42_BRKIN: output target peripheral TIMER42_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER43_BRKIN: output target peripheral TIMER43_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER44_BRKIN: output target peripheral TIMER44_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER9_ITI2: output target peripheral TIMER9_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER9_ITI13: output target peripheral TIMER9_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER10_ITI2: output target peripheral TIMER10_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER10_ITI13: output target peripheral TIMER10_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER12_ITI2: output target peripheral TIMER12_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER12_ITI13: output target peripheral TIMER12_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER13_ITI2: output target peripheral TIMER13_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER13_ITI13: output target peripheral TIMER13_ITI13
    \param[in]  trigger_source: trigger source value
                only one parameter can be selected which is shown as below:
      \arg        TRIGSEL_INPUT_0: trigger input source 0
      \arg        TRIGSEL_INPUT_1: trigger input source 1
      \arg        TRIGSEL_INPUT_TRIGSEL_IN0: trigger input source TRIGSEL_IN0 pin
      \arg        TRIGSEL_INPUT_TRIGSEL_IN1: trigger input source TRIGSEL_IN1 pin
      \arg        TRIGSEL_INPUT_TRIGSEL_IN2: trigger input source TRIGSEL_IN2 pin
      \arg        TRIGSEL_INPUT_TRIGSEL_IN3: trigger input source TRIGSEL_IN3 pin
      \arg        TRIGSEL_INPUT_TRIGSEL_IN4: trigger input source TRIGSEL_IN4 pin
      \arg        TRIGSEL_INPUT_TRIGSEL_IN5: trigger input source TRIGSEL_IN5 pin
      \arg        TRIGSEL_INPUT_TRIGSEL_IN6: trigger input source TRIGSEL_IN6 pin
      \arg        TRIGSEL_INPUT_TRIGSEL_IN7: trigger input source TRIGSEL_IN7 pin
      \arg        TRIGSEL_INPUT_TIMER0_TRGO: trigger input source TIMER0 TRGO
      \arg        TRIGSEL_INPUT_TIMER0_CH0: trigger input source TIMER0 CH0
      \arg        TRIGSEL_INPUT_TIMER0_CH1: trigger input source TIMER0 CH1
      \arg        TRIGSEL_INPUT_TIMER0_CH2: trigger input source TIMER0 CH2
      \arg        TRIGSEL_INPUT_TIMER0_CH3: trigger input source TIMER0 CH3
      \arg        TRIGSEL_INPUT_TIMER7_TRGO: trigger input source TIMER7 TRGO
      \arg        TRIGSEL_INPUT_TIMER7_CH0: trigger input source TIMER7 CH0
      \arg        TRIGSEL_INPUT_TIMER7_CH1: trigger input source TIMER7 CH1
      \arg        TRIGSEL_INPUT_TIMER7_CH2: trigger input source TIMER7 CH2
      \arg        TRIGSEL_INPUT_TIMER7_CH3: trigger input source TIMER7 CH3
      \arg        TRIGSEL_INPUT_TIMER19_TRGO: trigger input source TIMER19 TRGO
      \arg        TRIGSEL_INPUT_TIMER19_CH0: trigger input source TIMER19 CH0
      \arg        TRIGSEL_INPUT_TIMER19_CH1: trigger input source TIMER19 CH1
      \arg        TRIGSEL_INPUT_TIMER19_CH2: trigger input source TIMER19 CH2
      \arg        TRIGSEL_INPUT_TIMER19_CH3: trigger input source TIMER19 CH3
      \arg        TRIGSEL_INPUT_TIMER5_TRGO: trigger input source TIMER5 TRGO
      \arg        TRIGSEL_INPUT_TIMER6_TRGO: trigger input source TIMER6 TRGO
      \arg        TRIGSEL_INPUT_TIMER50_TRGO: trigger input source TIMER50 TRGO
      \arg        TRIGSEL_INPUT_TIMER51_TRGO: trigger input source TIMER51 TRGO
      \arg        TRIGSEL_INPUT_TIMER1_TRGO: trigger input source TIMER1 TRGO
      \arg        TRIGSEL_INPUT_TIMER1_CH0: trigger input source TIMER1 CH0
      \arg        TRIGSEL_INPUT_TIMER1_CH1: trigger input source TIMER1 CH1
      \arg        TRIGSEL_INPUT_TIMER1_CH2: trigger input source TIMER1 CH2
      \arg        TRIGSEL_INPUT_TIMER1_CH3: trigger input source TIMER1 CH3
      \arg        TRIGSEL_INPUT_TIMER2_TRGO: trigger input source TIMER2 TRGO
      \arg        TRIGSEL_INPUT_TIMER2_CH0: trigger input source TIMER2 CH0
      \arg        TRIGSEL_INPUT_TIMER2_CH1: trigger input source TIMER2 CH1
      \arg        TRIGSEL_INPUT_TIMER2_CH2: trigger input source TIMER2 CH2
      \arg        TRIGSEL_INPUT_TIMER2_CH3: trigger input source TIMER2 CH3
      \arg        TRIGSEL_INPUT_TIMER3_TRGO: trigger input source TIMER3 TRGO
      \arg        TRIGSEL_INPUT_TIMER3_CH0: trigger input source TIMER3 CH0
      \arg        TRIGSEL_INPUT_TIMER3_CH1: trigger input source TIMER3 CH1
      \arg        TRIGSEL_INPUT_TIMER3_CH2: trigger input source TIMER3 CH2
      \arg        TRIGSEL_INPUT_TIMER3_CH3: trigger input source TIMER3 CH3
      \arg        TRIGSEL_INPUT_TIMER4_TRGO: trigger input source TIMER4 TRGO
      \arg        TRIGSEL_INPUT_TIMER4_CH0: trigger input source TIMER4 CH0
      \arg        TRIGSEL_INPUT_TIMER4_CH1: trigger input source TIMER4 CH1
      \arg        TRIGSEL_INPUT_TIMER4_CH2: trigger input source TIMER4 CH2
      \arg        TRIGSEL_INPUT_TIMER4_CH3: trigger input source TIMER4 CH3
      \arg        TRIGSEL_INPUT_TIMER9_TRGO: trigger input source TIMER9 TRGO
      \arg        TRIGSEL_INPUT_TIMER9_CH0: trigger input source TIMER9 CH0
      \arg        TRIGSEL_INPUT_TIMER10_TRGO: trigger input source TIMER10 TRGO
      \arg        TRIGSEL_INPUT_TIMER10_CH0: trigger input source TIMER10 CH0
      \arg        TRIGSEL_INPUT_TIMER12_TRGO: trigger input source TIMER12 TRGO
      \arg        TRIGSEL_INPUT_TIMER12_CH0: trigger input source TIMER12 CH0
      \arg        TRIGSEL_INPUT_TIMER13_TRGO: trigger input source TIMER13 TRGO
      \arg        TRIGSEL_INPUT_TIMER13_CH0: trigger input source TIMER13 CH0
      \arg        TRIGSEL_INPUT_TIMER14_TRGO: trigger input source TIMER14 TRGO
      \arg        TRIGSEL_INPUT_TIMER14_CH0: trigger input source TIMER14 CH0
      \arg        TRIGSEL_INPUT_TIMER14_CH1: trigger input source TIMER14 CH1
      \arg        TRIGSEL_INPUT_TIMER14_MCH0: trigger input source TIMER14 MCH0
      \arg        TRIGSEL_INPUT_TIMER40_TRGO: trigger input source TIMER40 TRGO
      \arg        TRIGSEL_INPUT_TIMER40_CH0: trigger input source TIMER40 CH0
      \arg        TRIGSEL_INPUT_TIMER40_CH1: trigger input source TIMER40 CH1
      \arg        TRIGSEL_INPUT_TIMER40_MCH0: trigger input source TIMER40 MCH0
      \arg        TRIGSEL_INPUT_TIMER41_TRGO: trigger input source TIMER41 TRGO
      \arg        TRIGSEL_INPUT_TIMER41_CH0: trigger input source TIMER41 CH0
      \arg        TRIGSEL_INPUT_TIMER41_CH1: trigger input source TIMER41 CH1
      \arg        TRIGSEL_INPUT_TIMER41_MCH0: trigger input source TIMER41 MCH0
      \arg        TRIGSEL_INPUT_TIMER42_TRGO: trigger input source TIMER42 TRGO
      \arg        TRIGSEL_INPUT_TIMER42_CH0: trigger input source TIMER42 CH0
      \arg        TRIGSEL_INPUT_TIMER42_CH1: trigger input source TIMER42 CH1
      \arg        TRIGSEL_INPUT_TIMER42_MCH0: trigger input source TIMER42 MCH0
      \arg        TRIGSEL_INPUT_TIMER43_TRGO: trigger input source TIMER43 TRGO
      \arg        TRIGSEL_INPUT_TIMER43_CH0: trigger input source TIMER43 CH0
      \arg        TRIGSEL_INPUT_TIMER43_CH1: trigger input source TIMER43 CH1
      \arg        TRIGSEL_INPUT_TIMER43_MCH0: trigger input source TIMER43 MCH0
      \arg        TRIGSEL_INPUT_TIMER44_TRGO: trigger input source TIMER44 TRGO
      \arg        TRIGSEL_INPUT_TIMER44_CH0: trigger input source TIMER44 CH0
      \arg        TRIGSEL_INPUT_TIMER44_CH1: trigger input source TIMER44 CH1
      \arg        TRIGSEL_INPUT_TIMER44_MCH0: trigger input source TIMER44 MCH0
      \arg        TRIGSEL_INPUT_ADC0_WD0_OUT_H: trigger input source ADC0 watchdog0 output high
      \arg        TRIGSEL_INPUT_ADC0_WD0_OUT_L: trigger input source ADC0 watchdog0 output low
      \arg        TRIGSEL_INPUT_ADC0_WD1_OUT_H: trigger input source ADC0 watchdog1 output high
      \arg        TRIGSEL_INPUT_ADC0_WD1_OUT_L: trigger input source ADC0 watchdog1 output low
      \arg        TRIGSEL_INPUT_ADC0_WD2_OUT_H: trigger input source ADC0 watchdog2 output high
      \arg        TRIGSEL_INPUT_ADC0_WD2_OUT_L: trigger input source ADC0 watchdog2 output low
      \arg        TRIGSEL_INPUT_ADC1_WD0_OUT_H: trigger input source ADC1 watchdog0 output high
      \arg        TRIGSEL_INPUT_ADC1_WD0_OUT_L: trigger input source ADC1 watchdog0 output low
      \arg        TRIGSEL_INPUT_ADC1_WD1_OUT_H: trigger input source ADC1 watchdog1 output high
      \arg        TRIGSEL_INPUT_ADC1_WD1_OUT_L: trigger input source ADC1 watchdog1 output low
      \arg        TRIGSEL_INPUT_ADC1_WD2_OUT_H: trigger input source ADC1 watchdog2 output high
      \arg        TRIGSEL_INPUT_ADC1_WD2_OUT_L: trigger input source ADC1 watchdog2 output low
      \arg        TRIGSEL_INPUT_ADC2_WD0_OUT_H: trigger input source ADC2 watchdog0 output high
      \arg        TRIGSEL_INPUT_ADC2_WD0_OUT_L: trigger input source ADC2 watchdog0 output low
      \arg        TRIGSEL_INPUT_ADC2_WD1_OUT_H: trigger input source ADC2 watchdog1 output high
      \arg        TRIGSEL_INPUT_ADC2_WD1_OUT_L: trigger input source ADC2 watchdog1 output low
      \arg        TRIGSEL_INPUT_ADC2_WD2_OUT_H: trigger input source ADC2 watchdog2 output high
      \arg        TRIGSEL_INPUT_ADC2_WD2_OUT_L: trigger input source ADC2 watchdog2 output low
      \arg        TRIGSEL_INPUT_CMP0_OUT: trigger input source CMP0_OUT
      \arg        TRIGSEL_INPUT_CMP1_OUT: trigger input source CMP1_OUT
      \arg        TRIGSEL_INPUT_CK_OUT: trigger input source CK_OUT     
      \arg        TRIGSEL_INPUT_TIMER0_BRKIN: trigger input source TIMER0 BRKIN
      \arg        TRIGSEL_INPUT_TIMER0_CH0BRKIN: trigger input source TIMER0 CH0BRKIN
      \arg        TRIGSEL_INPUT_TIMER0_CH1BRKIN: trigger input source TIMER0 CH1BRKIN
      \arg        TRIGSEL_INPUT_TIMER0_CH2BRKIN: trigger input source TIMER0 CH2BRKIN
      \arg        TRIGSEL_INPUT_TIMER7_BRKIN: trigger input source TIMER7 BRKIN
      \arg        TRIGSEL_INPUT_TIMER7_CH0BRKIN: trigger input source TIMER7 CH0BRKIN
      \arg        TRIGSEL_INPUT_TIMER7_CH1BRKIN: trigger input source TIMER7 CH1BRKIN
      \arg        TRIGSEL_INPUT_TIMER7_CH2BRKIN: trigger input source TIMER7 CH2BRKIN
      \arg        TRIGSEL_INPUT_TIMER19_BRKIN: trigger input source TIMER19 BRKIN
      \arg        TRIGSEL_INPUT_TIMER19_CH0BRKIN: trigger input source TIMER19 CH0BRKIN
      \arg        TRIGSEL_INPUT_TIMER19_CH1BRKIN: trigger input source TIMER19 CH1BRKIN
      \arg        TRIGSEL_INPUT_TIMER19_CH2BRKIN: trigger input source TIMER19 CH2BRKIN
      \arg        TRIGSEL_INPUT_TIMER14_BRKIN: trigger input source TIMER14 BRKIN
      \arg        TRIGSEL_INPUT_TIMER40_BRKIN: trigger input source TIMER40 BRKIN
      \arg        TRIGSEL_INPUT_TIMER41_BRKIN: trigger input source TIMER41 BRKIN
      \arg        TRIGSEL_INPUT_TIMER42_BRKIN: trigger input source TIMER42 BRKIN
      \arg        TRIGSEL_INPUT_TIMER43_BRKIN: trigger input source TIMER43 BRKIN
      \arg        TRIGSEL_INPUT_TIMER44_BRKIN: trigger input source TIMER44 BRKIN
      \arg        TRIGSEL_INPUT_EXTI9: trigger input source EXTI9
      \arg        TRIGSEL_INPUT_EXTI11: trigger input source EXTI11
      \arg        TRIGSEL_INPUT_EXTI15: trigger input source EXTI15
      \arg        TRIGSEL_INPUT_RTC_ALARM: trigger input source RTC alarm
      \arg        TRIGSEL_INPUT_RTC_TPTS: trigger input source RTC tamper0
    \param[out] none
    \retval     none
*/
void trigsel_init(trigsel_periph_enum target_periph, trigsel_source_enum trigger_source)
{
    uint32_t reg;

    /* if register write is enabled, set trigger source to target peripheral */
    if(RESET == trigsel_register_lock_get(target_periph)) {
        reg = TRIGSEL_TARGET_REG(target_periph);
        reg &= ~TRIGSEL_TARGET_PERIPH_MASK(target_periph);
        reg |= ((uint32_t)trigger_source << TRIGSEL_TARGET_PERIPH_SHIFT(target_periph)) & TRIGSEL_TARGET_PERIPH_MASK(target_periph);
        TRIGSEL_TARGET_REG(target_periph) = 0x00U;
        TRIGSEL_TARGET_REG(target_periph) = reg;
    } else {
        /* illustrate the MISRA rule 15.7 */
    }
}

/*!
    \brief      clear the trigger input signal for target peripheral (API_ID(0x0003U))
    \param[in]  target_periph: target peripheral value
                only one parameter can be selected which is shown as below:
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT0: output target peripheral TRIGSEL_OUT0 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT1: output target peripheral TRIGSEL_OUT1 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT2: output target peripheral TRIGSEL_OUT2 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT3: output target peripheral TRIGSEL_OUT3 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT4: output target peripheral TRIGSEL_OUT4 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT5: output target peripheral TRIGSEL_OUT5 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT6: output target peripheral TRIGSEL_OUT6 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT7: output target peripheral TRIGSEL_OUT7 pin
      \arg        TRIGSEL_OUTPUT_TIMER0_ITI: output target peripheral TIMER0_ITI
      \arg        TRIGSEL_OUTPUT_TIMER1_ITI: output target peripheral TIMER1_ITI
      \arg        TRIGSEL_OUTPUT_TIMER2_ITI: output target peripheral TIMER2_ITI
      \arg        TRIGSEL_OUTPUT_TIMER3_ITI: output target peripheral TIMER3_ITI
      \arg        TRIGSEL_OUTPUT_TIMER4_ITI: output target peripheral TIMER4_ITI
      \arg        TRIGSEL_OUTPUT_TIMER7_ITI: output target peripheral TIMER7_ITI
      \arg        TRIGSEL_OUTPUT_TIMER14_ITI: output target peripheral TIMER14_ITI
      \arg        TRIGSEL_OUTPUT_TIMER19_ITI: output target peripheral TIMER19_ITI
      \arg        TRIGSEL_OUTPUT_TIMER40_ITI: output target peripheral TIMER40_ITI
      \arg        TRIGSEL_OUTPUT_TIMER41_ITI: output target peripheral TIMER41_ITI
      \arg        TRIGSEL_OUTPUT_TIMER42_ITI: output target peripheral TIMER42_ITI
      \arg        TRIGSEL_OUTPUT_TIMER43_ITI: output target peripheral TIMER43_ITI
      \arg        TRIGSEL_OUTPUT_TIMER44_ITI: output target peripheral TIMER44_ITI
      \arg        TRIGSEL_OUTPUT_DAC0_OUT0_EXTRG: output target peripheral DAC0_OUT0_EXTRG
      \arg        TRIGSEL_OUTPUT_DAC0_OUT1_EXTRG: output target peripheral DAC0_OUT1_EXTRG
      \arg        TRIGSEL_OUTPUT_ADC0_ROUTRG: output target peripheral ADC0_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC0_INSTRG: output target peripheral ADC0_INSTRG
      \arg        TRIGSEL_OUTPUT_ADC1_ROUTRG: output target peripheral ADC1_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC1_INSTRG: output target peripheral ADC1_INSTRG
      \arg        TRIGSEL_OUTPUT_ADC2_ROUTRG: output target peripheral ADC2_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC2_INSTRG: output target peripheral ADC2_INSTRG
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN: output target peripheral TIMER0_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH0: output target peripheral TIMER0_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH1: output target peripheral TIMER0_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH2: output target peripheral TIMER0_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN: output target peripheral TIMER7_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH0: output target peripheral TIMER7_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH1: output target peripheral TIMER7_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH2: output target peripheral TIMER7_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN: output target peripheral TIMER19_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH0: output target peripheral TIMER19_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH1: output target peripheral TIMER19_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH2: output target peripheral TIMER19_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER14_BRKIN: output target peripheral TIMER14_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER40_BRKIN: output target peripheral TIMER40_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER41_BRKIN: output target peripheral TIMER41_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER42_BRKIN: output target peripheral TIMER42_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER43_BRKIN: output target peripheral TIMER43_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER44_BRKIN: output target peripheral TIMER44_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER9_ITI2: output target peripheral TIMER9_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER9_ITI13: output target peripheral TIMER9_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER10_ITI2: output target peripheral TIMER10_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER10_ITI13: output target peripheral TIMER10_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER12_ITI2: output target peripheral TIMER12_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER12_ITI13: output target peripheral TIMER12_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER13_ITI2: output target peripheral TIMER13_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER13_ITI13: output target peripheral TIMER13_ITI13
    \param[out] none
    \retval     none
*/
void trigsel_clear(trigsel_periph_enum target_periph)
{
    if(RESET == trigsel_register_lock_get(target_periph)) {
        TRIGSEL_TARGET_REG(target_periph) &= ~TRIGSEL_TARGET_PERIPH_MASK(target_periph);
    } else {
        /* illustrate the MISRA rule 15.7 */
    }
}

/*!
    \brief      get the trigger input signal for target peripheral (API_ID(0x0004U))
    \param[in]  target_periph: target peripheral value
                only one parameter can be selected which is shown as below:
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT0: output target peripheral TRIGSEL_OUT0 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT1: output target peripheral TRIGSEL_OUT1 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT2: output target peripheral TRIGSEL_OUT2 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT3: output target peripheral TRIGSEL_OUT3 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT4: output target peripheral TRIGSEL_OUT4 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT5: output target peripheral TRIGSEL_OUT5 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT6: output target peripheral TRIGSEL_OUT6 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT7: output target peripheral TRIGSEL_OUT7 pin
      \arg        TRIGSEL_OUTPUT_TIMER0_ITI: output target peripheral TIMER0_ITI
      \arg        TRIGSEL_OUTPUT_TIMER1_ITI: output target peripheral TIMER1_ITI
      \arg        TRIGSEL_OUTPUT_TIMER2_ITI: output target peripheral TIMER2_ITI
      \arg        TRIGSEL_OUTPUT_TIMER3_ITI: output target peripheral TIMER3_ITI
      \arg        TRIGSEL_OUTPUT_TIMER4_ITI: output target peripheral TIMER4_ITI
      \arg        TRIGSEL_OUTPUT_TIMER7_ITI: output target peripheral TIMER7_ITI
      \arg        TRIGSEL_OUTPUT_TIMER14_ITI: output target peripheral TIMER14_ITI
      \arg        TRIGSEL_OUTPUT_TIMER19_ITI: output target peripheral TIMER19_ITI
      \arg        TRIGSEL_OUTPUT_TIMER40_ITI: output target peripheral TIMER40_ITI
      \arg        TRIGSEL_OUTPUT_TIMER41_ITI: output target peripheral TIMER41_ITI
      \arg        TRIGSEL_OUTPUT_TIMER42_ITI: output target peripheral TIMER42_ITI
      \arg        TRIGSEL_OUTPUT_TIMER43_ITI: output target peripheral TIMER43_ITI
      \arg        TRIGSEL_OUTPUT_TIMER44_ITI: output target peripheral TIMER44_ITI
      \arg        TRIGSEL_OUTPUT_DAC0_OUT0_EXTRG: output target peripheral DAC0_OUT0_EXTRG
      \arg        TRIGSEL_OUTPUT_DAC0_OUT1_EXTRG: output target peripheral DAC0_OUT1_EXTRG
      \arg        TRIGSEL_OUTPUT_ADC0_ROUTRG: output target peripheral ADC0_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC0_INSTRG: output target peripheral ADC0_INSTRG
      \arg        TRIGSEL_OUTPUT_ADC1_ROUTRG: output target peripheral ADC1_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC1_INSTRG: output target peripheral ADC1_INSTRG
      \arg        TRIGSEL_OUTPUT_ADC2_ROUTRG: output target peripheral ADC2_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC2_INSTRG: output target peripheral ADC2_INSTRG
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN: output target peripheral TIMER0_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH0: output target peripheral TIMER0_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH1: output target peripheral TIMER0_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH2: output target peripheral TIMER0_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN: output target peripheral TIMER7_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH0: output target peripheral TIMER7_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH1: output target peripheral TIMER7_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH2: output target peripheral TIMER7_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN: output target peripheral TIMER19_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH0: output target peripheral TIMER19_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH1: output target peripheral TIMER19_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH2: output target peripheral TIMER19_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER14_BRKIN: output target peripheral TIMER14_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER40_BRKIN: output target peripheral TIMER40_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER41_BRKIN: output target peripheral TIMER41_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER42_BRKIN: output target peripheral TIMER42_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER43_BRKIN: output target peripheral TIMER43_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER44_BRKIN: output target peripheral TIMER44_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER9_ITI2: output target peripheral TIMER9_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER9_ITI13: output target peripheral TIMER9_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER10_ITI2: output target peripheral TIMER10_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER10_ITI13: output target peripheral TIMER10_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER12_ITI2: output target peripheral TIMER12_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER12_ITI13: output target peripheral TIMER12_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER13_ITI2: output target peripheral TIMER13_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER13_ITI13: output target peripheral TIMER13_ITI13
    \param[out] none
    \retval  trigger_source: trigger source value(0~124)
*/
trigsel_source_enum trigsel_trigger_source_get(trigsel_periph_enum target_periph)
{
    trigsel_source_enum trigger_source;

    trigger_source = (trigsel_source_enum)((TRIGSEL_TARGET_REG(target_periph) & TRIGSEL_TARGET_PERIPH_MASK(target_periph)) >> TRIGSEL_TARGET_PERIPH_SHIFT(target_periph));

    return trigger_source;
}

/*!
    \brief      lock the trigger register (API_ID(0x0005U))
    \param[in]  target_periph: target peripheral value
                only one parameter can be selected which is shown as below:
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT0: output target peripheral TRIGSEL_OUT0 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT1: output target peripheral TRIGSEL_OUT1 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT2: output target peripheral TRIGSEL_OUT2 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT3: output target peripheral TRIGSEL_OUT3 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT4: output target peripheral TRIGSEL_OUT4 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT5: output target peripheral TRIGSEL_OUT5 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT6: output target peripheral TRIGSEL_OUT6 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT7: output target peripheral TRIGSEL_OUT7 pin
      \arg        TRIGSEL_OUTPUT_TIMER0_ITI: output target peripheral TIMER0_ITI
      \arg        TRIGSEL_OUTPUT_TIMER1_ITI: output target peripheral TIMER1_ITI
      \arg        TRIGSEL_OUTPUT_TIMER2_ITI: output target peripheral TIMER2_ITI
      \arg        TRIGSEL_OUTPUT_TIMER3_ITI: output target peripheral TIMER3_ITI
      \arg        TRIGSEL_OUTPUT_TIMER4_ITI: output target peripheral TIMER4_ITI
      \arg        TRIGSEL_OUTPUT_TIMER7_ITI: output target peripheral TIMER7_ITI
      \arg        TRIGSEL_OUTPUT_TIMER14_ITI: output target peripheral TIMER14_ITI
      \arg        TRIGSEL_OUTPUT_TIMER19_ITI: output target peripheral TIMER19_ITI
      \arg        TRIGSEL_OUTPUT_TIMER40_ITI: output target peripheral TIMER40_ITI
      \arg        TRIGSEL_OUTPUT_TIMER41_ITI: output target peripheral TIMER41_ITI
      \arg        TRIGSEL_OUTPUT_TIMER42_ITI: output target peripheral TIMER42_ITI
      \arg        TRIGSEL_OUTPUT_TIMER43_ITI: output target peripheral TIMER43_ITI
      \arg        TRIGSEL_OUTPUT_TIMER44_ITI: output target peripheral TIMER44_ITI
      \arg        TRIGSEL_OUTPUT_DAC0_OUT0_EXTRG: output target peripheral DAC0_OUT0_EXTRG
      \arg        TRIGSEL_OUTPUT_DAC0_OUT1_EXTRG: output target peripheral DAC0_OUT1_EXTRG
      \arg        TRIGSEL_OUTPUT_ADC0_ROUTRG: output target peripheral ADC0_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC0_INSTRG: output target peripheral ADC0_INSTRG
      \arg        TRIGSEL_OUTPUT_ADC1_ROUTRG: output target peripheral ADC1_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC1_INSTRG: output target peripheral ADC1_INSTRG
      \arg        TRIGSEL_OUTPUT_ADC2_ROUTRG: output target peripheral ADC2_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC2_INSTRG: output target peripheral ADC2_INSTRG
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN: output target peripheral TIMER0_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH0: output target peripheral TIMER0_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH1: output target peripheral TIMER0_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH2: output target peripheral TIMER0_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN: output target peripheral TIMER7_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH0: output target peripheral TIMER7_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH1: output target peripheral TIMER7_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH2: output target peripheral TIMER7_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN: output target peripheral TIMER19_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH0: output target peripheral TIMER19_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH1: output target peripheral TIMER19_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH2: output target peripheral TIMER19_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER14_BRKIN: output target peripheral TIMER14_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER40_BRKIN: output target peripheral TIMER40_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER41_BRKIN: output target peripheral TIMER41_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER42_BRKIN: output target peripheral TIMER42_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER43_BRKIN: output target peripheral TIMER43_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER44_BRKIN: output target peripheral TIMER44_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER9_ITI2: output target peripheral TIMER9_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER9_ITI13: output target peripheral TIMER9_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER10_ITI2: output target peripheral TIMER10_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER10_ITI13: output target peripheral TIMER10_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER12_ITI2: output target peripheral TIMER12_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER12_ITI13: output target peripheral TIMER12_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER13_ITI2: output target peripheral TIMER13_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER13_ITI13: output target peripheral TIMER13_ITI13
    \param[out] none
    \retval     none
*/
void trigsel_register_lock_set(trigsel_periph_enum target_periph)
{
    /* lock target peripheral register */
    TRIGSEL_TARGET_REG(target_periph) |= TRIGSEL_TARGET_LK;
}

/*!
    \brief      get the trigger register lock status (API_ID(0x0006U))
    \param[in]  target_periph: target peripheral value
                only one parameter can be selected which is shown as below:
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT0: output target peripheral TRIGSEL_OUT0 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT1: output target peripheral TRIGSEL_OUT1 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT2: output target peripheral TRIGSEL_OUT2 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT3: output target peripheral TRIGSEL_OUT3 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT4: output target peripheral TRIGSEL_OUT4 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT5: output target peripheral TRIGSEL_OUT5 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT6: output target peripheral TRIGSEL_OUT6 pin
      \arg        TRIGSEL_OUTPUT_TRIGSEL_OUT7: output target peripheral TRIGSEL_OUT7 pin
      \arg        TRIGSEL_OUTPUT_TIMER0_ITI: output target peripheral TIMER0_ITI
      \arg        TRIGSEL_OUTPUT_TIMER1_ITI: output target peripheral TIMER1_ITI
      \arg        TRIGSEL_OUTPUT_TIMER2_ITI: output target peripheral TIMER2_ITI
      \arg        TRIGSEL_OUTPUT_TIMER3_ITI: output target peripheral TIMER3_ITI
      \arg        TRIGSEL_OUTPUT_TIMER4_ITI: output target peripheral TIMER4_ITI
      \arg        TRIGSEL_OUTPUT_TIMER7_ITI: output target peripheral TIMER7_ITI
      \arg        TRIGSEL_OUTPUT_TIMER14_ITI: output target peripheral TIMER14_ITI
      \arg        TRIGSEL_OUTPUT_TIMER19_ITI: output target peripheral TIMER19_ITI
      \arg        TRIGSEL_OUTPUT_TIMER40_ITI: output target peripheral TIMER40_ITI
      \arg        TRIGSEL_OUTPUT_TIMER41_ITI: output target peripheral TIMER41_ITI
      \arg        TRIGSEL_OUTPUT_TIMER42_ITI: output target peripheral TIMER42_ITI
      \arg        TRIGSEL_OUTPUT_TIMER43_ITI: output target peripheral TIMER43_ITI
      \arg        TRIGSEL_OUTPUT_TIMER44_ITI: output target peripheral TIMER44_ITI
      \arg        TRIGSEL_OUTPUT_DAC0_OUT0_EXTRG: output target peripheral DAC0_OUT0_EXTRG
      \arg        TRIGSEL_OUTPUT_DAC0_OUT1_EXTRG: output target peripheral DAC0_OUT1_EXTRG
      \arg        TRIGSEL_OUTPUT_ADC0_ROUTRG: output target peripheral ADC0_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC0_INSTRG: output target peripheral ADC0_INSTRG
      \arg        TRIGSEL_OUTPUT_ADC1_ROUTRG: output target peripheral ADC1_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC1_INSTRG: output target peripheral ADC1_INSTRG
      \arg        TRIGSEL_OUTPUT_ADC2_ROUTRG: output target peripheral ADC2_ROUTRG
      \arg        TRIGSEL_OUTPUT_ADC2_INSTRG: output target peripheral ADC2_INSTRG
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN: output target peripheral TIMER0_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH0: output target peripheral TIMER0_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH1: output target peripheral TIMER0_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER0_BRKIN_CH2: output target peripheral TIMER0_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN: output target peripheral TIMER7_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH0: output target peripheral TIMER7_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH1: output target peripheral TIMER7_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER7_BRKIN_CH2: output target peripheral TIMER7_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN: output target peripheral TIMER19_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH0: output target peripheral TIMER19_BRKIN_CH0
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH1: output target peripheral TIMER19_BRKIN_CH1
      \arg        TRIGSEL_OUTPUT_TIMER19_BRKIN_CH2: output target peripheral TIMER19_BRKIN_CH2
      \arg        TRIGSEL_OUTPUT_TIMER14_BRKIN: output target peripheral TIMER14_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER40_BRKIN: output target peripheral TIMER40_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER41_BRKIN: output target peripheral TIMER41_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER42_BRKIN: output target peripheral TIMER42_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER43_BRKIN: output target peripheral TIMER43_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER44_BRKIN: output target peripheral TIMER44_BRKIN
      \arg        TRIGSEL_OUTPUT_TIMER9_ITI2: output target peripheral TIMER9_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER9_ITI13: output target peripheral TIMER9_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER10_ITI2: output target peripheral TIMER10_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER10_ITI13: output target peripheral TIMER10_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER12_ITI2: output target peripheral TIMER12_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER12_ITI13: output target peripheral TIMER12_ITI13
      \arg        TRIGSEL_OUTPUT_TIMER13_ITI2: output target peripheral TIMER13_ITI2
      \arg        TRIGSEL_OUTPUT_TIMER13_ITI13: output target peripheral TIMER13_ITI13
    \param[out] none
    \retval     SET or RESET
*/
FlagStatus trigsel_register_lock_get(trigsel_periph_enum target_periph)
{
    FlagStatus status = RESET;
    if(RESET != (TRIGSEL_TARGET_REG(target_periph) & TRIGSEL_TARGET_LK)) {
        status = SET;
    } else {
        status = RESET;
    }
    return status;
}