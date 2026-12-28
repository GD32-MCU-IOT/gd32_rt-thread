/*!
    \file    gd32e53x_trigsel.h
    \brief   definitions for the TRIGSEL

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

#ifndef GD32E53X_TRIGSEL_H
#define GD32E53X_TRIGSEL_H

#include "gd32e53x.h"

/* peripheral definitions */
#define TRIGSEL                           TRIGSEL_BASE                      /*!< TRIGSEL base address */

/* registers definitions */
#define TRIGSEL_EXTOUT_0                  REG32((TRIGSEL) + 0x00000000U)    /*!< TRIGSEL trigger selection for EXTOUT register 0 */
#define TRIGSEL_EXTOUT_1                  REG32((TRIGSEL) + 0x00000004U)    /*!< TRIGSEL trigger selection for EXTOUT register 1 */
#define TRIGSEL_EXTOUT_2                  REG32((TRIGSEL) + 0x00000008U)    /*!< TRIGSEL trigger selection for EXTOUT register 2 */
#define TRIGSEL_EXTOUT_3                  REG32((TRIGSEL) + 0x0000000CU)    /*!< TRIGSEL trigger selection for EXTOUT register 3 */
#define TRIGSEL_TIMER0ITI                 REG32((TRIGSEL) + 0x00000010U)    /*!< TRIGSEL trigger selection for TIMER0_ITI register */
#define TRIGSEL_TIMER1ITI                 REG32((TRIGSEL) + 0x00000014U)    /*!< TRIGSEL trigger selection for TIMER1_ITI register */
#define TRIGSEL_TIMER2ITI                 REG32((TRIGSEL) + 0x00000018U)    /*!< TRIGSEL trigger selection for TIMER2_ITI register */
#define TRIGSEL_TIMER3ITI                 REG32((TRIGSEL) + 0x0000001CU)    /*!< TRIGSEL trigger selection for TIMER3_ITI register */
#define TRIGSEL_TIMER4ITI                 REG32((TRIGSEL) + 0x00000020U)    /*!< TRIGSEL trigger selection for TIMER4_ITI register */
#define TRIGSEL_TIMER7ITI                 REG32((TRIGSEL) + 0x00000024U)    /*!< TRIGSEL trigger selection for TIMER7_ITI register */
#define TRIGSEL_TIMER14ITI                REG32((TRIGSEL) + 0x00000028U)    /*!< TRIGSEL trigger selection for TIMER14_ITI register */
#define TRIGSEL_TIMER19ITI                REG32((TRIGSEL) + 0x0000002CU)    /*!< TRIGSEL trigger selection for TIMER19_ITI register */
#define TRIGSEL_TIMER40ITI                REG32((TRIGSEL) + 0x00000030U)    /*!< TRIGSEL trigger selection for TIMER40_ITI register */
#define TRIGSEL_TIMER41ITI                REG32((TRIGSEL) + 0x00000034U)    /*!< TRIGSEL trigger selection for TIMER41_ITI register */
#define TRIGSEL_TIMER42ITI                REG32((TRIGSEL) + 0x00000038U)    /*!< TRIGSEL trigger selection for TIMER42_ITI register */
#define TRIGSEL_TIMER43ITI                REG32((TRIGSEL) + 0x0000003CU)    /*!< TRIGSEL trigger selection for TIMER43_ITI register */
#define TRIGSEL_TIMER44ITI                REG32((TRIGSEL) + 0x00000040U)    /*!< TRIGSEL trigger selection for TIMER44_ITI register */
#define TRIGSEL_DAC0OUT0                  REG32((TRIGSEL) + 0x00000044U)    /*!< TRIGSEL trigger selection for DAC0OUT0 register */
#define TRIGSEL_DAC0OUT1                  REG32((TRIGSEL) + 0x00000048U)    /*!< TRIGSEL trigger selection for DAC0OUT1 register */
#define TRIGSEL_ADC0_ROUTRG               REG32((TRIGSEL) + 0x0000004CU)    /*!< TRIGSEL trigger selection for ADC0_ROUTRG register */
#define TRIGSEL_ADC0_INSTRG               REG32((TRIGSEL) + 0x00000050U)    /*!< TRIGSEL trigger selection for ADC0_INSTRG register */
#define TRIGSEL_ADC1_ROUTRG               REG32((TRIGSEL) + 0x00000054U)    /*!< TRIGSEL trigger selection for ADC1_ROUTRG register */
#define TRIGSEL_ADC1_INSTRG               REG32((TRIGSEL) + 0x00000058U)    /*!< TRIGSEL trigger selection for ADC1_INSTRG register */
#define TRIGSEL_ADC2_ROUTRG               REG32((TRIGSEL) + 0x0000005CU)    /*!< TRIGSEL trigger selection for ADC2_ROUTRG register */
#define TRIGSEL_ADC2_INSTRG               REG32((TRIGSEL) + 0x00000060U)    /*!< TRIGSEL trigger selection for ADC2_INSTRG register */
#define TRIGSEL_TIMER0BRKIN               REG32((TRIGSEL) + 0x00000064U)    /*!< TRIGSEL trigger selection for TIMER0_BRKIN register */
#define TRIGSEL_TIMER0CHBRKIN             REG32((TRIGSEL) + 0x00000068U)    /*!< TRIGSEL trigger selection for TIMER0CHBRKIN register */
#define TRIGSEL_TIMER7BRKIN               REG32((TRIGSEL) + 0x0000006CU)    /*!< TRIGSEL trigger selection for TIMER7_BRKIN register */
#define TRIGSEL_TIMER7CHBRKIN             REG32((TRIGSEL) + 0x00000070U)    /*!< TRIGSEL trigger selection for TIMER7CHBRKIN register */
#define TRIGSEL_TIMER19BRKIN              REG32((TRIGSEL) + 0x00000074U)    /*!< TRIGSEL trigger selection for TIMER19_BRKIN register */
#define TRIGSEL_TIMER19CHBRKIN            REG32((TRIGSEL) + 0x00000078U)    /*!< TRIGSEL trigger selection for TIMER19CHBRKIN register */
#define TRIGSEL_TIMER14BRKIN              REG32((TRIGSEL) + 0x0000007CU)    /*!< TRIGSEL trigger selection for TIMER14_BRKIN register */
#define TRIGSEL_TIMER40BRKIN              REG32((TRIGSEL) + 0x00000080U)    /*!< TRIGSEL trigger selection for TIMER40_BRKIN register */
#define TRIGSEL_TIMER41BRKIN              REG32((TRIGSEL) + 0x00000084U)    /*!< TRIGSEL trigger selection for TIMER41_BRKIN register */
#define TRIGSEL_TIMER42BRKIN              REG32((TRIGSEL) + 0x00000088U)    /*!< TRIGSEL trigger selection for TIMER42_BRKIN register */
#define TRIGSEL_TIMER43BRKIN              REG32((TRIGSEL) + 0x0000008CU)    /*!< TRIGSEL trigger selection for TIMER43_BRKIN register */
#define TRIGSEL_TIMER44BRKIN              REG32((TRIGSEL) + 0x00000090U)    /*!< TRIGSEL trigger selection for TIMER44_BRKIN register */
#define TRIGSEL_TIMER9ITI                 REG32((TRIGSEL) + 0x00000094U)    /*!< TRIGSEL trigger selection for TIMER9_ITI register */
#define TRIGSEL_TIMER10ITI                REG32((TRIGSEL) + 0x00000098U)    /*!< TRIGSEL trigger selection for TIMER10_ITI register */
#define TRIGSEL_TIMER12ITI                REG32((TRIGSEL) + 0x0000009CU)    /*!< TRIGSEL trigger selection for TIMER12_ITI register */
#define TRIGSEL_TIMER13ITI                REG32((TRIGSEL) + 0x000000A0U)    /*!< TRIGSEL trigger selection for TIMER13_ITI register */

/* bits definitions */
/* trigger input source selection */
#define TRIGSEL_TARGET_INSEL0             BITS(0,7)                         /*!< trigger input source selection for output0 */
#define TRIGSEL_TARGET_INSEL1             BITS(8,15)                        /*!< trigger input source selection for output1 */
#define TRIGSEL_TARGET_INSEL2             BITS(16,23)                       /*!< trigger input source selection for output2 */
#define TRIGSEL_TARGET_LK                 BIT(31)                           /*!< TRIGSEL register lock */

/* constants definitions */
/* trigger source definitions */
typedef enum {
    TRIGSEL_INPUT_0                       = ((uint8_t)0x00U),               /*!< trigger input source 0 */
    TRIGSEL_INPUT_1                       = ((uint8_t)0x01U),               /*!< trigger input source 1 */
    TRIGSEL_INPUT_TRIGSEL_IN0             = ((uint8_t)0x02U),               /*!< trigger input source TRIGSEL_IN0 pin */
    TRIGSEL_INPUT_TRIGSEL_IN1             = ((uint8_t)0x03U),               /*!< trigger input source TRIGSEL_IN1 pin */
    TRIGSEL_INPUT_TRIGSEL_IN2             = ((uint8_t)0x04U),               /*!< trigger input source TRIGSEL_IN2 pin */
    TRIGSEL_INPUT_TRIGSEL_IN3             = ((uint8_t)0x05U),               /*!< trigger input source TRIGSEL_IN3 pin */
    TRIGSEL_INPUT_TRIGSEL_IN4             = ((uint8_t)0x06U),               /*!< trigger input source TRIGSEL_IN4 pin */
    TRIGSEL_INPUT_TRIGSEL_IN5             = ((uint8_t)0x07U),               /*!< trigger input source TRIGSEL_IN5 pin */
    TRIGSEL_INPUT_TRIGSEL_IN6             = ((uint8_t)0x08U),               /*!< trigger input source TRIGSEL_IN6 pin */
    TRIGSEL_INPUT_TRIGSEL_IN7             = ((uint8_t)0x09U),               /*!< trigger input source TRIGSEL_IN7 pin */
    TRIGSEL_INPUT_TIMER0_TRGO             = ((uint8_t)0x0AU),               /*!< trigger input source TIMER0 TRGO */
    TRIGSEL_INPUT_TIMER0_CH0              = ((uint8_t)0x0BU),               /*!< trigger input source TIMER0 CH0 */
    TRIGSEL_INPUT_TIMER0_CH1              = ((uint8_t)0x0CU),               /*!< trigger input source TIMER0 CH1 */
    TRIGSEL_INPUT_TIMER0_CH2              = ((uint8_t)0x0DU),               /*!< trigger input source TIMER0 CH2 */
    TRIGSEL_INPUT_TIMER0_CH3              = ((uint8_t)0x0EU),               /*!< trigger input source TIMER0 CH3 */
    TRIGSEL_INPUT_TIMER7_TRGO             = ((uint8_t)0x0FU),               /*!< trigger input source TIMER7 TRGO */
    TRIGSEL_INPUT_TIMER7_CH0              = ((uint8_t)0x10U),               /*!< trigger input source TIMER7 CH0 */
    TRIGSEL_INPUT_TIMER7_CH1              = ((uint8_t)0x11U),               /*!< trigger input source TIMER7 CH1 */
    TRIGSEL_INPUT_TIMER7_CH2              = ((uint8_t)0x12U),               /*!< trigger input source TIMER7 CH2 */
    TRIGSEL_INPUT_TIMER7_CH3              = ((uint8_t)0x13U),               /*!< trigger input source TIMER7 CH3 */
    TRIGSEL_INPUT_TIMER19_TRGO            = ((uint8_t)0x14U),               /*!< trigger input source TIMER19 TRGO */
    TRIGSEL_INPUT_TIMER19_CH0             = ((uint8_t)0x15U),               /*!< trigger input source TIMER19 CH0 */
    TRIGSEL_INPUT_TIMER19_CH1             = ((uint8_t)0x16U),               /*!< trigger input source TIMER19 CH1 */
    TRIGSEL_INPUT_TIMER19_CH2             = ((uint8_t)0x17U),               /*!< trigger input source TIMER19 CH2 */
    TRIGSEL_INPUT_TIMER19_CH3             = ((uint8_t)0x18U),               /*!< trigger input source TIMER19 CH3 */
    TRIGSEL_INPUT_TIMER5_TRGO             = ((uint8_t)0x19U),               /*!< trigger input source TIMER5 TRGO */
    TRIGSEL_INPUT_TIMER6_TRGO             = ((uint8_t)0x1AU),               /*!< trigger input source TIMER6 TRGO */
    TRIGSEL_INPUT_TIMER50_TRGO            = ((uint8_t)0x1BU),               /*!< trigger input source TIMER50 TRGO */
    TRIGSEL_INPUT_TIMER51_TRGO            = ((uint8_t)0x1CU),               /*!< trigger input source TIMER51 TRGO */
    TRIGSEL_INPUT_TIMER1_TRGO             = ((uint8_t)0x1DU),               /*!< trigger input source TIMER1 TRGO */
    TRIGSEL_INPUT_TIMER1_CH0              = ((uint8_t)0x1EU),               /*!< trigger input source TIMER1 CH0 */
    TRIGSEL_INPUT_TIMER1_CH1              = ((uint8_t)0x1FU),               /*!< trigger input source TIMER1 CH1 */
    TRIGSEL_INPUT_TIMER1_CH2              = ((uint8_t)0x20U),               /*!< trigger input source TIMER1 CH2 */
    TRIGSEL_INPUT_TIMER1_CH3              = ((uint8_t)0x21U),               /*!< trigger input source TIMER1 CH3 */
    TRIGSEL_INPUT_TIMER2_TRGO             = ((uint8_t)0x22U),               /*!< trigger input source TIMER2 TRGO */
    TRIGSEL_INPUT_TIMER2_CH0              = ((uint8_t)0x23U),               /*!< trigger input source TIMER2 CH0 */
    TRIGSEL_INPUT_TIMER2_CH1              = ((uint8_t)0x24U),               /*!< trigger input source TIMER2 CH1 */
    TRIGSEL_INPUT_TIMER2_CH2              = ((uint8_t)0x25U),               /*!< trigger input source TIMER2 CH2 */
    TRIGSEL_INPUT_TIMER2_CH3              = ((uint8_t)0x26U),               /*!< trigger input source TIMER2 CH3 */
    TRIGSEL_INPUT_TIMER3_TRGO             = ((uint8_t)0x27U),               /*!< trigger input source TIMER3 TRGO */
    TRIGSEL_INPUT_TIMER3_CH0              = ((uint8_t)0x28U),               /*!< trigger input source TIMER3 CH0 */
    TRIGSEL_INPUT_TIMER3_CH1              = ((uint8_t)0x29U),               /*!< trigger input source TIMER3 CH1 */
    TRIGSEL_INPUT_TIMER3_CH2              = ((uint8_t)0x2AU),               /*!< trigger input source TIMER3 CH2 */
    TRIGSEL_INPUT_TIMER3_CH3              = ((uint8_t)0x2BU),               /*!< trigger input source TIMER3 CH3 */
    TRIGSEL_INPUT_TIMER4_TRGO             = ((uint8_t)0x2CU),               /*!< trigger input source TIMER4 TRGO */
    TRIGSEL_INPUT_TIMER4_CH0              = ((uint8_t)0x2DU),               /*!< trigger input source TIMER4 CH0 */
    TRIGSEL_INPUT_TIMER4_CH1              = ((uint8_t)0x2EU),               /*!< trigger input source TIMER4 CH1 */
    TRIGSEL_INPUT_TIMER4_CH2              = ((uint8_t)0x2FU),               /*!< trigger input source TIMER4 CH2 */
    TRIGSEL_INPUT_TIMER4_CH3              = ((uint8_t)0x30U),               /*!< trigger input source TIMER4 CH3 */
    TRIGSEL_INPUT_TIMER9_TRGO             = ((uint8_t)0x31U),               /*!< trigger input source TIMER9 TRGO */
    TRIGSEL_INPUT_TIMER9_CH0              = ((uint8_t)0x32U),               /*!< trigger input source TIMER9 CH0 */
    TRIGSEL_INPUT_TIMER10_TRGO            = ((uint8_t)0x33U),               /*!< trigger input source TIMER10 TRGO */
    TRIGSEL_INPUT_TIMER10_CH0             = ((uint8_t)0x34U),               /*!< trigger input source TIMER10 CH0 */
    TRIGSEL_INPUT_TIMER12_TRGO            = ((uint8_t)0x35U),               /*!< trigger input source TIMER12 TRGO */
    TRIGSEL_INPUT_TIMER12_CH0             = ((uint8_t)0x36U),               /*!< trigger input source TIMER12 CH0 */
    TRIGSEL_INPUT_TIMER13_TRGO            = ((uint8_t)0x37U),               /*!< trigger input source TIMER13 TRGO */
    TRIGSEL_INPUT_TIMER13_CH0             = ((uint8_t)0x38U),               /*!< trigger input source TIMER13 CH0 */
    TRIGSEL_INPUT_TIMER14_TRGO            = ((uint8_t)0x39U),               /*!< trigger input source TIMER14 TRGO */
    TRIGSEL_INPUT_TIMER14_CH0             = ((uint8_t)0x3AU),               /*!< trigger input source TIMER14 CH0 */
    TRIGSEL_INPUT_TIMER14_CH1             = ((uint8_t)0x3BU),               /*!< trigger input source TIMER14 CH1 */
    TRIGSEL_INPUT_TIMER14_MCH0            = ((uint8_t)0x3CU),               /*!< trigger input source TIMER14 MCH0 */
    TRIGSEL_INPUT_TIMER40_TRGO            = ((uint8_t)0x3DU),               /*!< trigger input source TIMER40 TRGO */
    TRIGSEL_INPUT_TIMER40_CH0             = ((uint8_t)0x3EU),               /*!< trigger input source TIMER40 CH0 */
    TRIGSEL_INPUT_TIMER40_CH1             = ((uint8_t)0x3FU),               /*!< trigger input source TIMER40 CH1 */
    TRIGSEL_INPUT_TIMER40_MCH0            = ((uint8_t)0x40U),               /*!< trigger input source TIMER40 MCH0 */
    TRIGSEL_INPUT_TIMER41_TRGO            = ((uint8_t)0x41U),               /*!< trigger input source TIMER41 TRGO */
    TRIGSEL_INPUT_TIMER41_CH0             = ((uint8_t)0x42U),               /*!< trigger input source TIMER41 CH0 */
    TRIGSEL_INPUT_TIMER41_CH1             = ((uint8_t)0x43U),               /*!< trigger input source TIMER41 CH1 */
    TRIGSEL_INPUT_TIMER41_MCH0            = ((uint8_t)0x44U),               /*!< trigger input source TIMER41 MCH0 */
    TRIGSEL_INPUT_TIMER42_TRGO            = ((uint8_t)0x45U),               /*!< trigger input source TIMER42 TRGO */
    TRIGSEL_INPUT_TIMER42_CH0             = ((uint8_t)0x46U),               /*!< trigger input source TIMER42 CH0 */
    TRIGSEL_INPUT_TIMER42_CH1             = ((uint8_t)0x47U),               /*!< trigger input source TIMER42 CH1 */
    TRIGSEL_INPUT_TIMER42_MCH0            = ((uint8_t)0x48U),               /*!< trigger input source TIMER42 MCH0 */
    TRIGSEL_INPUT_TIMER43_TRGO            = ((uint8_t)0x49U),               /*!< trigger input source TIMER43 TRGO */
    TRIGSEL_INPUT_TIMER43_CH0             = ((uint8_t)0x4AU),               /*!< trigger input source TIMER43 CH0 */
    TRIGSEL_INPUT_TIMER43_CH1             = ((uint8_t)0x4BU),               /*!< trigger input source TIMER43 CH1 */
    TRIGSEL_INPUT_TIMER43_MCH0            = ((uint8_t)0x4CU),               /*!< trigger input source TIMER43 MCH0 */
    TRIGSEL_INPUT_TIMER44_TRGO            = ((uint8_t)0x4DU),               /*!< trigger input source TIMER44 TRGO */
    TRIGSEL_INPUT_TIMER44_CH0             = ((uint8_t)0x4EU),               /*!< trigger input source TIMER44 CH0 */
    TRIGSEL_INPUT_TIMER44_CH1             = ((uint8_t)0x4FU),               /*!< trigger input source TIMER44 CH1 */
    TRIGSEL_INPUT_TIMER44_MCH0            = ((uint8_t)0x50U),               /*!< trigger input source TIMER44 MCH0 */
    TRIGSEL_INPUT_ADC0_WD0_OUT_H          = ((uint8_t)0x51U),               /*!< trigger input source ADC0 watchdog0 output high */
    TRIGSEL_INPUT_ADC0_WD0_OUT_L          = ((uint8_t)0x52U),               /*!< trigger input source ADC0 watchdog0 output low  */
    TRIGSEL_INPUT_ADC0_WD1_OUT_H          = ((uint8_t)0x53U),               /*!< trigger input source ADC0 watchdog1 output high */
    TRIGSEL_INPUT_ADC0_WD1_OUT_L          = ((uint8_t)0x54U),               /*!< trigger input source ADC0 watchdog1 output low  */
    TRIGSEL_INPUT_ADC0_WD2_OUT_H          = ((uint8_t)0x55U),               /*!< trigger input source ADC0 watchdog2 output high */
    TRIGSEL_INPUT_ADC0_WD2_OUT_L          = ((uint8_t)0x56U),               /*!< trigger input source ADC0 watchdog2 output low  */
    TRIGSEL_INPUT_ADC1_WD0_OUT_H          = ((uint8_t)0x57U),               /*!< trigger input source ADC1 watchdog0 output high */
    TRIGSEL_INPUT_ADC1_WD0_OUT_L          = ((uint8_t)0x58U),               /*!< trigger input source ADC1 watchdog0 output low  */
    TRIGSEL_INPUT_ADC1_WD1_OUT_H          = ((uint8_t)0x59U),               /*!< trigger input source ADC1 watchdog1 output high */
    TRIGSEL_INPUT_ADC1_WD1_OUT_L          = ((uint8_t)0x5AU),               /*!< trigger input source ADC1 watchdog1 output low  */
    TRIGSEL_INPUT_ADC1_WD2_OUT_H          = ((uint8_t)0x5BU),               /*!< trigger input source ADC1 watchdog2 output high */
    TRIGSEL_INPUT_ADC1_WD2_OUT_L          = ((uint8_t)0x5CU),               /*!< trigger input source ADC1 watchdog2 output low  */
    TRIGSEL_INPUT_ADC2_WD0_OUT_H          = ((uint8_t)0x5DU),               /*!< trigger input source ADC2 watchdog0 output high */
    TRIGSEL_INPUT_ADC2_WD0_OUT_L          = ((uint8_t)0x5EU),               /*!< trigger input source ADC2 watchdog0 output low  */
    TRIGSEL_INPUT_ADC2_WD1_OUT_H          = ((uint8_t)0x5FU),               /*!< trigger input source ADC2 watchdog1 output high */
    TRIGSEL_INPUT_ADC2_WD1_OUT_L          = ((uint8_t)0x60U),               /*!< trigger input source ADC2 watchdog1 output low  */
    TRIGSEL_INPUT_ADC2_WD2_OUT_H          = ((uint8_t)0x61U),               /*!< trigger input source ADC2 watchdog2 output high */
    TRIGSEL_INPUT_ADC2_WD2_OUT_L          = ((uint8_t)0x62U),               /*!< trigger input source ADC2 watchdog2 output low  */
    TRIGSEL_INPUT_CMP0_OUT                = ((uint8_t)0x63U),               /*!< trigger input source CMP0_OUT */
    TRIGSEL_INPUT_CMP1_OUT                = ((uint8_t)0x64U),               /*!< trigger input source CMP1_OUT */
    TRIGSEL_INPUT_CK_OUT                  = ((uint8_t)0x65U),               /*!< trigger input source CK_OUT  */
    TRIGSEL_INPUT_TIMER0_BRKIN            = ((uint8_t)0x66U),               /*!< trigger input source TIMER0 BRKIN */
    TRIGSEL_INPUT_TIMER0_CH0BRKIN         = ((uint8_t)0x67U),               /*!< trigger input source TIMER0 CH0BRKIN */
    TRIGSEL_INPUT_TIMER0_CH1BRKIN         = ((uint8_t)0x68U),               /*!< trigger input source TIMER0 CH1BRKIN */
    TRIGSEL_INPUT_TIMER0_CH2BRKIN         = ((uint8_t)0x69U),               /*!< trigger input source TIMER0 CH2BRKIN */
    TRIGSEL_INPUT_TIMER7_BRKIN            = ((uint8_t)0x6AU),               /*!< trigger input source TIMER7 BRKIN */
    TRIGSEL_INPUT_TIMER7_CH0BRKIN         = ((uint8_t)0x6BU),               /*!< trigger input source TIMER7 CH0BRKIN */
    TRIGSEL_INPUT_TIMER7_CH1BRKIN         = ((uint8_t)0x6CU),               /*!< trigger input source TIMER7 CH1BRKIN */
    TRIGSEL_INPUT_TIMER7_CH2BRKIN         = ((uint8_t)0x6DU),               /*!< trigger input source TIMER7 CH2BRKIN */
    TRIGSEL_INPUT_TIMER19_BRKIN           = ((uint8_t)0x6EU),               /*!< trigger input source TIMER19 BRKIN */
    TRIGSEL_INPUT_TIMER19_CH0BRKIN        = ((uint8_t)0x6FU),               /*!< trigger input source TIMER19 CH0BRKIN */
    TRIGSEL_INPUT_TIMER19_CH1BRKIN        = ((uint8_t)0x70U),               /*!< trigger input source TIMER19 CH1BRKIN */
    TRIGSEL_INPUT_TIMER19_CH2BRKIN        = ((uint8_t)0x71U),               /*!< trigger input source TIMER19 CH2BRKIN */
    TRIGSEL_INPUT_TIMER14_BRKIN           = ((uint8_t)0x72U),               /*!< trigger input source TIMER14 BRKIN */
    TRIGSEL_INPUT_TIMER40_BRKIN           = ((uint8_t)0x73U),               /*!< trigger input source TIMER40 BRKIN */
    TRIGSEL_INPUT_TIMER41_BRKIN           = ((uint8_t)0x74U),               /*!< trigger input source TIMER41 BRKIN */
    TRIGSEL_INPUT_TIMER42_BRKIN           = ((uint8_t)0x75U),               /*!< trigger input source TIMER42 BRKIN */
    TRIGSEL_INPUT_TIMER43_BRKIN           = ((uint8_t)0x76U),               /*!< trigger input source TIMER43 BRKIN */
    TRIGSEL_INPUT_TIMER44_BRKIN           = ((uint8_t)0x77U),               /*!< trigger input source TIMER44 BRKIN */
    TRIGSEL_INPUT_EXTI9                   = ((uint8_t)0x78U),               /*!< trigger input source EXTI9 */
    TRIGSEL_INPUT_EXTI11                  = ((uint8_t)0x79U),               /*!< trigger input source EXTI11 */
    TRIGSEL_INPUT_EXTI15                  = ((uint8_t)0x7AU),               /*!< trigger input source EXTI15 */
    TRIGSEL_INPUT_RTC_ALARM               = ((uint8_t)0x7BU),               /*!< trigger input source RTC alarm */
    TRIGSEL_INPUT_RTC_TPTS                = ((uint8_t)0x7CU),               /*!< trigger input source RTC tamper0 */
} trigsel_source_enum;

/* target peripheral definitions */
typedef enum {
    TRIGSEL_OUTPUT_TRIGSEL_OUT0           = ((uint8_t)0x00U),               /*!< output target peripheral TRIGSEL_OUT0 pin */
    TRIGSEL_OUTPUT_TRIGSEL_OUT1           = ((uint8_t)0x01U),               /*!< output target peripheral TRIGSEL_OUT1 pin */
    TRIGSEL_OUTPUT_TRIGSEL_OUT2           = ((uint8_t)0x04U),               /*!< output target peripheral TRIGSEL_OUT2 pin */
    TRIGSEL_OUTPUT_TRIGSEL_OUT3           = ((uint8_t)0x05U),               /*!< output target peripheral TRIGSEL_OUT3 pin */
    TRIGSEL_OUTPUT_TRIGSEL_OUT4           = ((uint8_t)0x08U),               /*!< output target peripheral TRIGSEL_OUT4 pin */
    TRIGSEL_OUTPUT_TRIGSEL_OUT5           = ((uint8_t)0x09U),               /*!< output target peripheral TRIGSEL_OUT5 pin */
    TRIGSEL_OUTPUT_TRIGSEL_OUT6           = ((uint8_t)0x0CU),               /*!< output target peripheral TRIGSEL_OUT6 pin */
    TRIGSEL_OUTPUT_TRIGSEL_OUT7           = ((uint8_t)0x0DU),               /*!< output target peripheral TRIGSEL_OUT7 pin */

    TRIGSEL_OUTPUT_TIMER0_ITI             = ((uint8_t)0x10U),               /*!< output target peripheral TIMER0_ITI */
    TRIGSEL_OUTPUT_TIMER1_ITI             = ((uint8_t)0x14U),               /*!< output target peripheral TIMER1_ITI */
    TRIGSEL_OUTPUT_TIMER2_ITI             = ((uint8_t)0x18U),               /*!< output target peripheral TIMER2_ITI */
    TRIGSEL_OUTPUT_TIMER3_ITI             = ((uint8_t)0x1CU),               /*!< output target peripheral TIMER3_ITI */
    TRIGSEL_OUTPUT_TIMER4_ITI             = ((uint8_t)0x20U),               /*!< output target peripheral TIMER4_ITI */
    TRIGSEL_OUTPUT_TIMER7_ITI             = ((uint8_t)0x24U),               /*!< output target peripheral TIMER7_ITI */
    TRIGSEL_OUTPUT_TIMER14_ITI            = ((uint8_t)0x28U),               /*!< output target peripheral TIMER14_ITI */
    TRIGSEL_OUTPUT_TIMER19_ITI            = ((uint8_t)0x2CU),               /*!< output target peripheral TIMER19_ITI */
    TRIGSEL_OUTPUT_TIMER40_ITI            = ((uint8_t)0x30U),               /*!< output target peripheral TIMER40_ITI */
    TRIGSEL_OUTPUT_TIMER41_ITI            = ((uint8_t)0x34U),               /*!< output target peripheral TIMER41_ITI */
    TRIGSEL_OUTPUT_TIMER42_ITI            = ((uint8_t)0x38U),               /*!< output target peripheral TIMER42_ITI */
    TRIGSEL_OUTPUT_TIMER43_ITI            = ((uint8_t)0x3CU),               /*!< output target peripheral TIMER43_ITI */
    TRIGSEL_OUTPUT_TIMER44_ITI            = ((uint8_t)0x40U),               /*!< output target peripheral TIMER44_ITI */

    TRIGSEL_OUTPUT_DAC0_OUT0_EXTRG        = ((uint8_t)0x44U),               /*!< output target peripheral DAC0_OUT0_EXTRG */
    TRIGSEL_OUTPUT_DAC0_OUT1_EXTRG        = ((uint8_t)0x48U),               /*!< output target peripheral DAC0_OUT1_EXTRG */
    TRIGSEL_OUTPUT_ADC0_ROUTRG            = ((uint8_t)0x4CU),               /*!< output target peripheral ADC0_ROUTRG */
    TRIGSEL_OUTPUT_ADC0_INSTRG            = ((uint8_t)0x50U),               /*!< output target peripheral ADC0_INSTRG */
    TRIGSEL_OUTPUT_ADC1_ROUTRG            = ((uint8_t)0x54U),               /*!< output target peripheral ADC1_ROUTRG */
    TRIGSEL_OUTPUT_ADC1_INSTRG            = ((uint8_t)0x58U),               /*!< output target peripheral ADC1_INSTRG */
    TRIGSEL_OUTPUT_ADC2_ROUTRG            = ((uint8_t)0x5CU),               /*!< output target peripheral ADC2_ROUTRG */
    TRIGSEL_OUTPUT_ADC2_INSTRG            = ((uint8_t)0x60U),               /*!< output target peripheral ADC2_INSTRG */

    TRIGSEL_OUTPUT_TIMER0_BRKIN           = ((uint8_t)0x64U),               /*!< output target peripheral TIMER0_BRKIN */
    TRIGSEL_OUTPUT_TIMER0_BRKIN_CH0       = ((uint8_t)0x68U),               /*!< output target peripheral TIMER0_BRKIN_CH0 */
    TRIGSEL_OUTPUT_TIMER0_BRKIN_CH1       = ((uint8_t)0x69U),               /*!< output target peripheral TIMER0_BRKIN_CH1 */
    TRIGSEL_OUTPUT_TIMER0_BRKIN_CH2       = ((uint8_t)0x6AU),               /*!< output target peripheral TIMER0_BRKIN_CH2 */
    TRIGSEL_OUTPUT_TIMER7_BRKIN           = ((uint8_t)0x6CU),               /*!< output target peripheral TIMER7_BRKIN */
    TRIGSEL_OUTPUT_TIMER7_BRKIN_CH0       = ((uint8_t)0x70U),               /*!< output target peripheral TIMER7_BRKIN_CH0 */
    TRIGSEL_OUTPUT_TIMER7_BRKIN_CH1       = ((uint8_t)0x71U),               /*!< output target peripheral TIMER7_BRKIN_CH1 */
    TRIGSEL_OUTPUT_TIMER7_BRKIN_CH2       = ((uint8_t)0x72U),               /*!< output target peripheral TIMER7_BRKIN_CH2 */
    TRIGSEL_OUTPUT_TIMER19_BRKIN          = ((uint8_t)0x74U),               /*!< output target peripheral TIMER19_BRKIN */
    TRIGSEL_OUTPUT_TIMER19_BRKIN_CH0      = ((uint8_t)0x78U),               /*!< output target peripheral TIMER19_BRKIN_CH0 */
    TRIGSEL_OUTPUT_TIMER19_BRKIN_CH1      = ((uint8_t)0x79U),               /*!< output target peripheral TIMER19_BRKIN_CH1 */
    TRIGSEL_OUTPUT_TIMER19_BRKIN_CH2      = ((uint8_t)0x7AU),               /*!< output target peripheral TIMER19_BRKIN_CH2 */
    TRIGSEL_OUTPUT_TIMER14_BRKIN          = ((uint8_t)0x7CU),               /*!< output target peripheral TIMER14_BRKIN */
    TRIGSEL_OUTPUT_TIMER40_BRKIN          = ((uint8_t)0x80U),               /*!< output target peripheral TIMER40_BRKIN */
    TRIGSEL_OUTPUT_TIMER41_BRKIN          = ((uint8_t)0x84U),               /*!< output target peripheral TIMER41_BRKIN */
    TRIGSEL_OUTPUT_TIMER42_BRKIN          = ((uint8_t)0x88U),               /*!< output target peripheral TIMER42_BRKIN */
    TRIGSEL_OUTPUT_TIMER43_BRKIN          = ((uint8_t)0x8CU),               /*!< output target peripheral TIMER43_BRKIN */
    TRIGSEL_OUTPUT_TIMER44_BRKIN          = ((uint8_t)0x90U),               /*!< output target peripheral TIMER44_BRKIN */

    TRIGSEL_OUTPUT_TIMER9_ITI2            = ((uint8_t)0x94U),               /*!< output target peripheral TIMER9_ITI2 */
    TRIGSEL_OUTPUT_TIMER9_ITI13           = ((uint8_t)0x95U),               /*!< output target peripheral TIMER9_ITI13 */
    TRIGSEL_OUTPUT_TIMER10_ITI2           = ((uint8_t)0x98U),               /*!< output target peripheral TIMER10_ITI2 */
    TRIGSEL_OUTPUT_TIMER10_ITI13          = ((uint8_t)0x99U),               /*!< output target peripheral TIMER10_ITI13 */
    TRIGSEL_OUTPUT_TIMER12_ITI2           = ((uint8_t)0x9CU),               /*!< output target peripheral TIMER12_ITI2 */
    TRIGSEL_OUTPUT_TIMER12_ITI13          = ((uint8_t)0x9DU),               /*!< output target peripheral TIMER12_ITI13 */
    TRIGSEL_OUTPUT_TIMER13_ITI2           = ((uint8_t)0xA0U),              /*!< output target peripheral TIMER13_ITI2 */
    TRIGSEL_OUTPUT_TIMER13_ITI13          = ((uint8_t)0xA1U),              /*!< output target peripheral TIMER13_ITI13 */
} trigsel_periph_enum;

/* function declarations */
/* initialization and configuration functions */
/* deinitialize TRIGSEL */
void trigsel_deinit(void);
/* set the trigger input signal for target peripheral */
void trigsel_init(trigsel_periph_enum target_periph, trigsel_source_enum trigger_source);
/* clear the trigger input signal for target peripheral */
void trigsel_clear(trigsel_periph_enum target_periph);
/* get the trigger input signal for target peripheral */
trigsel_source_enum trigsel_trigger_source_get(trigsel_periph_enum target_periph);
/* lock functions */
/* lock the trigger register */
void trigsel_register_lock_set(trigsel_periph_enum target_periph);
/* get the trigger register lock status */
FlagStatus trigsel_register_lock_get(trigsel_periph_enum target_periph);

#endif /* GD32E53X_TRIGSEL_H */
