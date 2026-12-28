/*!
    \file    gd32e53x_pmu.h
    \brief   definitions for the PMU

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

#ifndef GD32E53X_PMU_H
#define GD32E53X_PMU_H

#include "gd32e53x.h"

/* PMU definitions */
#define PMU                           PMU_BASE                       /*!< PMU base address */

/* registers definitions */
#define PMU_CTL0                      REG32((PMU) + 0x00000000U)     /*!< PMU control register 0 */
#define PMU_CS0                       REG32((PMU) + 0x00000004U)     /*!< PMU control and status register 0 */
#define PMU_CTL1                      REG32((PMU) + 0x00000008U)     /*!< PMU control register 1 */
#define PMU_CS1                       REG32((PMU) + 0x0000000CU)     /*!< PMU control and status register 1 */
#define PMU_CTL2                      REG32((PMU) + 0x00000010U)     /*!< PMU control register 2 */
#define PMU_CTL3                      REG32((PMU) + 0x00000014U)     /*!< PMU control register 3 */
#define PMU_PAR                       REG32((PMU) + 0x00000018U)     /*!< PMU parameter register */

/* bits definitions */
/* PMU_CTL0 */
#define PMU_CTL0_LDOLP                BIT(0)                         /*!< LDO low power mode */
#define PMU_CTL0_STBMOD               BIT(1)                         /*!< standby mode */
#define PMU_CTL0_WURST                BIT(2)                         /*!< wakeup flag reset */
#define PMU_CTL0_STBRST               BIT(3)                         /*!< standby flag reset */
#define PMU_CTL0_LVDEN                BIT(4)                         /*!< low voltage detector enable */
#define PMU_CTL0_LVDT                 BITS(5,7) | BIT(9)             /*!< low voltage detector threshold */
#define PMU_CTL0_BKPWEN               BIT(8)                         /*!< backup domain write enable */
#define PMU_CTL0_VAUVDVC              BITS(10,11) | BITS(21,22)      /*!< VDDA low voltage detector threshold */
#define PMU_CTL0_VAUVDEN              BIT(20)                        /*!< VDDA low voltage detector enable */
#define PMU_CTL0_VOVDEN               BIT(23)                        /*!< VCORE over voltage detector enable */
#define PMU_CTL0_VUVDEN               BIT(24)                        /*!< VCORE under voltage detector enable */
#define PMU_CTL0_VOVDVC               BITS(25,26)                    /*!< VCORE over voltage detector threshold */
#define PMU_CTL0_VUVDVC               BITS(27,28)                    /*!< VCORE under voltage detector threshold */
#define PMU_CTL0_UNLOCK               BIT(31)                        /*!< unlock the write protection of PMU registers */

/* PMU_CS0 */
#define PMU_CS0_WUF                   BIT(0)                         /*!< wakeup flag */
#define PMU_CS0_STBF                  BIT(1)                         /*!< standby flag */
#define PMU_CS0_LVDF                  BIT(2)                         /*!< low voltage detector status flag */
#define PMU_CS0_VAUVDF                BIT(3)                         /*!< VDDA low voltage detector status flag */
#define PMU_CS0_VUVDF0                BIT(4)                         /*!< uvd flag */
#define PMU_CS0_WUPEN9                BIT(5)                         /*!< wakeup pin 9 enable */
#define PMU_CS0_WUPEN8                BIT(6)                         /*!< wakeup pin 8 enable */
#define PMU_CS0_WUPEN6                BIT(7)                         /*!< wakeup pin 6 enable */
#define PMU_CS0_WUPEN0                BIT(8)                         /*!< wakeup pin 0 enable */
#define PMU_CS0_WUPEN1                BIT(9)                         /*!< wakeup pin 1 enable */
#define PMU_CS0_WUPEN2                BIT(10)                        /*!< wakeup pin 2 enable */
#define PMU_CS0_WUPEN3                BIT(11)                        /*!< wakeup pin 3 enable */
#define PMU_CS0_WUPEN4                BIT(12)                        /*!< wakeup pin 4 enable */
#define PMU_CS0_WUPEN5                BIT(13)                        /*!< wakeup pin 5 enable */
#define PMU_CS0_LDOVSRF               BIT(14)                        /*!< LDO voltage select ready flag */
#define PMU_CS0_WUPEN7                BIT(15)                        /*!< wakeup pin 7 enable */
#define PMU_CS0_VAOVDF                BIT(16)                        /*!< VDDA over voltage detector flag */
#define PMU_CS0_OVDF                  BIT(17)                        /*!< VDD over voltage detector flag */
#define PMU_CS0_VOVDF                 BIT(23)                        /*!< over voltage on VCORE detector flag bit after digital filter */
#define PMU_CS0_VUVDF1                BIT(24)                        /*!< under voltage on VCORE detector flag bit after digital filter */

/* PMU_CTL1 */
#define PMU_CTL1_DPMOD1               BIT(0)                         /*!< deep-sleep 1 mode enable */
#define PMU_CTL1_BLDOON               BIT(1)                         /*!< backup voltage stabilizer enable */
#define PMU_CTL1_BLDORF               BIT(2)                         /*!< backup regulator ready */
#define PMU_CTL1_WUPP0                BIT(6)                         /*!< wakeup pin 0 polarity */
#define PMU_CTL1_WUPP1                BIT(7)                         /*!< wakeup pin 1 polarity */
#define PMU_CTL1_WUPP2                BIT(8)                         /*!< wakeup pin 2 polarity */
#define PMU_CTL1_WUPP3                BIT(9)                         /*!< wakeup pin 3 polarity */
#define PMU_CTL1_WUPP4                BIT(10)                        /*!< wakeup pin 4 polarity */
#define PMU_CTL1_WUPP5                BIT(11)                        /*!< wakeup pin 5 polarity */
#define PMU_CTL1_WUPP6                BIT(12)                        /*!< wakeup pin 6 polarity */
#define PMU_CTL1_WUPP7                BIT(13)                        /*!< wakeup pin 7 polarity */
#define PMU_CTL1_WUPP8                BIT(14)                        /*!< wakeup pin 8 polarity */
#define PMU_CTL1_WUPP9                BIT(15)                        /*!< wakeup pin 9 polarity */

/* PMU_CS1 */
#define PMU_CS1_DPF1                  BIT(0)                         /*!< deep-sleep 1 mode status flag */

/* PMU_CTL2 */
#define PMU_CTL2_VOVDO_DNF            BITS(0,7)                      /*!< VOVD analog output digital noise filter */
#define PMU_CTL2_VUVDO_DNF            BITS(8,15)                     /*!< VUVD analog output digital noise filter */

/* PMU_CTL3 */
#define PMU_CTL3_OVDEN                BIT(0)                         /*!< VDD over voltage detector enable */
#define PMU_CTL3_VAOVDEN              BIT(1)                         /*!< VDDA over voltage detector enable */
#define PMU_CTL3_OVDT                 BITS(2,3)                      /*!< VDD over voltage detector threshold */
#define PMU_CTL3_VAOVDVC              BITS(4,5)                      /*!< VDDA over voltage detector threshold */
#define PMU_CTL3_WUPPU0               BIT(6)                         /*!< wakeup pin 0 pull up or pull down */
#define PMU_CTL3_WUPPU1               BIT(7)                         /*!< wakeup pin 1 pull up or pull down */
#define PMU_CTL3_WUPPU2               BIT(8)                         /*!< wakeup pin 2 pull up or pull down */
#define PMU_CTL3_WUPPU3               BIT(9)                         /*!< wakeup pin 3 pull up or pull down */
#define PMU_CTL3_WUPPU4               BIT(10)                        /*!< wakeup pin 4 pull up or pull down */
#define PMU_CTL3_WUPPU5               BIT(11)                        /*!< wakeup pin 5 pull up or pull down */
#define PMU_CTL3_WUPPU6               BIT(12)                        /*!< wakeup pin 6 pull up or pull down */
#define PMU_CTL3_WUPPU7               BIT(13)                        /*!< wakeup pin 7 pull up or pull down */
#define PMU_CTL3_WUPPU8               BIT(14)                        /*!< wakeup pin 8 pull up or pull down */
#define PMU_CTL3_WUPPU9               BIT(15)                        /*!< wakeup pin 9 pull up or pull down */

/* PMU_PAR */
#define PMU_PAR_WKPCNT                BITS(0,7)                      /*!< exit deep-sleep1 mode wait time count configure bits */
#define PMU_PAR_SWEN                  BIT(31)                       /*!< user configures the wake time enable bit when exit deep-sleep1 mode */

/* constants definitions */
/* PMU ldo definitions */
#define PMU_LDO_NORMAL                ((uint32_t)0x00000000U)        /*!< LDO normal work when PMU enter deepsleep mode */
#define PMU_LDO_LOWPOWER              PMU_CTL0_LDOLP                 /*!< LDO work at low power status when PMU enter deepsleep mode */

/* PMU low voltage detector threshold definitions */
#define CTL0_LVDT(regval)             ((BITS(5,7) & ((uint32_t)(regval) << 5U)) | (BIT(9) & ((uint32_t)(regval) << 6U)))
#define PMU_LVDT_0                    CTL0_LVDT(0)                   /*!< VDD low voltage threshold is 1.8V */
#define PMU_LVDT_1                    CTL0_LVDT(1)                   /*!< VDD low voltage threshold is 1.9V */
#define PMU_LVDT_2                    CTL0_LVDT(2)                   /*!< VDD low voltage threshold is 2.0V */
#define PMU_LVDT_3                    CTL0_LVDT(3)                   /*!< VDD low voltage threshold is 2.1V */
#define PMU_LVDT_4                    CTL0_LVDT(4)                   /*!< VDD low voltage threshold is 2.2V */
#define PMU_LVDT_5                    CTL0_LVDT(5)                   /*!< VDD low voltage threshold is 2.3V */
#define PMU_LVDT_6                    CTL0_LVDT(6)                   /*!< VDD low voltage threshold is 2.4V */
#define PMU_LVDT_7                    CTL0_LVDT(7)                   /*!< VDD low voltage threshold is 2.5V */
#define PMU_LVDT_8                    CTL0_LVDT(8)                   /*!< VDD low voltage threshold is 2.6V */
#define PMU_LVDT_9                    CTL0_LVDT(9)                   /*!< VDD low voltage threshold is 2.7V */
#define PMU_LVDT_10                   CTL0_LVDT(10)                  /*!< VDD low voltage threshold is 2.8V */
#define PMU_LVDT_11                   CTL0_LVDT(11)                  /*!< VDD low voltage threshold is 2.9V */
#define PMU_LVDT_12                   CTL0_LVDT(12)                  /*!< VDD low voltage threshold is 3.0V */
#define PMU_LVDT_13                   CTL0_LVDT(13)                  /*!< VDD low voltage threshold is 3.1V */
#define PMU_LVDT_14                   CTL0_LVDT(14)                  /*!< VDD low voltage threshold is 3.2V */
#define PMU_LVDT_15                   CTL0_LVDT(15)                  /*!< VDD low voltage threshold is 3.3V */

/* PMU vdda low voltage detector threshold definitions */
#define CTL0_VAUVDVC(regval)          ((BITS(10,11) & ((uint32_t)(regval) << 10U)) | (BITS(21,22) & ((uint32_t)(regval) << 19U)))
#define PMU_VAUVDVC_0                 CTL0_VAUVDVC(0)                /*!< VDDA low voltage threshold is 1.8V */
#define PMU_VAUVDVC_1                 CTL0_VAUVDVC(1)                /*!< VDDA low voltage threshold is 1.9V */
#define PMU_VAUVDVC_2                 CTL0_VAUVDVC(2)                /*!< VDDA low voltage threshold is 2.0V */
#define PMU_VAUVDVC_3                 CTL0_VAUVDVC(3)                /*!< VDDA low voltage threshold is 2.1V */
#define PMU_VAUVDVC_4                 CTL0_VAUVDVC(4)                /*!< VDDA low voltage threshold is 2.2V */
#define PMU_VAUVDVC_5                 CTL0_VAUVDVC(5)                /*!< VDDA low voltage threshold is 2.3V */
#define PMU_VAUVDVC_6                 CTL0_VAUVDVC(6)                /*!< VDDA low voltage threshold is 2.4V */
#define PMU_VAUVDVC_7                 CTL0_VAUVDVC(7)                /*!< VDDA low voltage threshold is 2.5V */
#define PMU_VAUVDVC_8                 CTL0_VAUVDVC(8)                /*!< VDDA low voltage threshold is 2.6V */
#define PMU_VAUVDVC_9                 CTL0_VAUVDVC(9)                /*!< VDDA low voltage threshold is 2.7V */
#define PMU_VAUVDVC_10                CTL0_VAUVDVC(10)               /*!< VDDA low voltage threshold is 2.8V */
#define PMU_VAUVDVC_11                CTL0_VAUVDVC(11)               /*!< VDDA low voltage threshold is 2.9V */
#define PMU_VAUVDVC_12                CTL0_VAUVDVC(12)               /*!< VDDA low voltage threshold is 3.0V */
#define PMU_VAUVDVC_13                CTL0_VAUVDVC(13)               /*!< VDDA low voltage threshold is 3.1V */
#define PMU_VAUVDVC_14                CTL0_VAUVDVC(14)               /*!< VDDA low voltage threshold is 3.2V */
#define PMU_VAUVDVC_15                CTL0_VAUVDVC(15)               /*!< VDDA low voltage threshold is 3.3V */

/* PMU core over voltage detector threshold definitions */
#define CTL0_VOVDVC(regval)           (BITS(25,26) & ((uint32_t)(regval) << 25U))
#define PMU_VOVDVC_0                  CTL0_VOVDVC(0)                 /*!< VCORE over voltage threshold is 1.25V */
#define PMU_VOVDVC_1                  CTL0_VOVDVC(1)                 /*!< VCORE over voltage threshold is 1.30V */
#define PMU_VOVDVC_2                  CTL0_VOVDVC(2)                 /*!< VCORE over voltage threshold is 1.35V */
#define PMU_VOVDVC_3                  CTL0_VOVDVC(3)                 /*!< VCORE over voltage threshold is 1.40V */

/* PMU core under voltage detector threshold definitions */
#define CTL0_VUVDVC(regval)           (BITS(27,28) & ((uint32_t)(regval) << 27U))
#define PMU_VUVDVC_0                  CTL0_VUVDVC(0)                 /*!< VCORE under voltage threshold is 1.075V */
#define PMU_VUVDVC_1                  CTL0_VUVDVC(1)                 /*!< VCORE under voltage threshold is 0.975V */
#define PMU_VUVDVC_2                  CTL0_VUVDVC(2)                 /*!< VCORE under voltage threshold is 0.875V */

/* PMU vdd over voltage detector threshold definitions */
#define CTL3_OVDT(regval)             (BITS(2,3) & ((uint32_t)(regval) << 2U))
#define PMU_OVDT_0                    CTL3_OVDT(0)                   /*!< VDD over voltage threshold is 3.65V */
#define PMU_OVDT_1                    CTL3_OVDT(1)                   /*!< VDD over voltage threshold is 3.75V */
#define PMU_OVDT_2                    CTL3_OVDT(2)                   /*!< VDD over voltage threshold is 3.85V */
#define PMU_OVDT_3                    CTL3_OVDT(3)                   /*!< VDD over voltage threshold is 3.95V */

/* PMU vdda over voltage detector threshold definitions */
#define CTL3_VAOVDVC(regval)          (BITS(4,5) & ((uint32_t)(regval) << 4U))
#define PMU_VAOVDVC_0                 CTL3_VAOVDVC(0)                /*!< VDDA over voltage threshold is 3.65V */
#define PMU_VAOVDVC_1                 CTL3_VAOVDVC(1)                /*!< VDDA over voltage threshold is 3.75V */
#define PMU_VAOVDVC_2                 CTL3_VAOVDVC(2)                /*!< VDDA over voltage threshold is 3.85V */
#define PMU_VAOVDVC_3                 CTL3_VAOVDVC(3)                /*!< VDDA over voltage threshold is 3.95V */

/* PMU WKUP pin definitions */
#define PMU_WAKEUP_PIN0               PMU_CS0_WUPEN0                 /*!< WKUP Pin 0 (PA0) enable */
#define PMU_WAKEUP_PIN1               PMU_CS0_WUPEN1                 /*!< WKUP Pin 1 (PC13) enable */
#define PMU_WAKEUP_PIN2               PMU_CS0_WUPEN2                 /*!< WKUP Pin 2 (PE6) enable */
#define PMU_WAKEUP_PIN3               PMU_CS0_WUPEN3                 /*!< WKUP Pin 3 (PA2) enable */
#define PMU_WAKEUP_PIN4               PMU_CS0_WUPEN4                 /*!< WKUP Pin 4 (PC5) enable */
#define PMU_WAKEUP_PIN5               PMU_CS0_WUPEN5                 /*!< WKUP Pin 5 (PB5) enable */
#define PMU_WAKEUP_PIN6               PMU_CS0_WUPEN6                 /*!< WKUP Pin 6 (PB15) enable */
#define PMU_WAKEUP_PIN7               PMU_CS0_WUPEN7                 /*!< WKUP Pin 7 (PB9) enable */
#define PMU_WAKEUP_PIN8               PMU_CS0_WUPEN8                 /*!< WKUP Pin 8 (PD4) enable */
#define PMU_WAKEUP_PIN9               PMU_CS0_WUPEN9                 /*!< WKUP Pin 9 (PD9) enable */

/* PMU WKUP pin polarity definitions */
#define PMU_WAKEUP_PIN0_INVERT        PMU_CTL1_WUPP0                 /*!< WKUP Pin 0 (PA0) polarity */
#define PMU_WAKEUP_PIN1_INVERT        PMU_CTL1_WUPP1                 /*!< WKUP Pin 1 (PC13) polarity */
#define PMU_WAKEUP_PIN2_INVERT        PMU_CTL1_WUPP2                 /*!< WKUP Pin 2 (PE6) polarity */
#define PMU_WAKEUP_PIN3_INVERT        PMU_CTL1_WUPP3                 /*!< WKUP Pin 3 (PA2) polarity */
#define PMU_WAKEUP_PIN4_INVERT        PMU_CTL1_WUPP4                 /*!< WKUP Pin 4 (PC5) polarity */
#define PMU_WAKEUP_PIN5_INVERT        PMU_CTL1_WUPP5                 /*!< WKUP Pin 5 (PB5) polarity */
#define PMU_WAKEUP_PIN6_INVERT        PMU_CTL1_WUPP6                 /*!< WKUP Pin 6 (PB15) polarity */
#define PMU_WAKEUP_PIN7_INVERT        PMU_CTL1_WUPP7                 /*!< WKUP Pin 7 (PB9) polarity */
#define PMU_WAKEUP_PIN8_INVERT        PMU_CTL1_WUPP8                 /*!< WKUP Pin 8 (PD4) polarity */
#define PMU_WAKEUP_PIN9_INVERT        PMU_CTL1_WUPP9                 /*!< WKUP Pin 9 (PD9) polarity */

/* PMU WKUP pin pull mode definitions */
#define PMU_WAKEUP_PIN0_PULLUP        PMU_CTL3_WUPPU0                 /*!< WKUP Pin 0 (PA0) pull mode */
#define PMU_WAKEUP_PIN1_PULLUP        PMU_CTL3_WUPPU1                 /*!< WKUP Pin 1 (PC13) pull mode */
#define PMU_WAKEUP_PIN2_PULLUP        PMU_CTL3_WUPPU2                 /*!< WKUP Pin 2 (PE6) pull mode */
#define PMU_WAKEUP_PIN3_PULLUP        PMU_CTL3_WUPPU3                 /*!< WKUP Pin 3 (PA2) pull mode */
#define PMU_WAKEUP_PIN4_PULLUP        PMU_CTL3_WUPPU4                 /*!< WKUP Pin 4 (PC5) pull mode */
#define PMU_WAKEUP_PIN5_PULLUP        PMU_CTL3_WUPPU5                 /*!< WKUP Pin 5 (PB5) pull mode */
#define PMU_WAKEUP_PIN6_PULLUP        PMU_CTL3_WUPPU6                 /*!< WKUP Pin 6 (PB15) pull mode */
#define PMU_WAKEUP_PIN7_PULLUP        PMU_CTL3_WUPPU7                 /*!< WKUP Pin 7 (PB9) pull mode */
#define PMU_WAKEUP_PIN8_PULLUP        PMU_CTL3_WUPPU8                 /*!< WKUP Pin 8 (PD4) pull mode */
#define PMU_WAKEUP_PIN9_PULLUP        PMU_CTL3_WUPPU9                 /*!< WKUP Pin 9 (PD9) pull mode */

/* PMU WKUP pin polarity definitions */
#define PMU_WKUPP_PIN_NIVT            ((uint32_t)0x00000000U)         /*!< WKUP Pin input polarity not inverted */
#define PMU_WKUPP_PIN_INT             ((uint32_t)0x00000001U)         /*!< WKUP Pin input polarity inverted */

/* PMU WKUP pin pull mode definitions */
#define PMU_WKUP_PIN_PD               ((uint32_t)0x00000000U)         /*!< WKUP Pin pull-down */
#define PMU_WKUP_PIN_PP               ((uint32_t)0x00000001U)         /*!< WKUP Pin pull-up */

/* PMU flag definitions */
#define PMU_REGIDX_BIT(regidx, bitpos)  (((uint32_t)(regidx) << 6U) | (uint32_t)(bitpos))
#define PMU_REG_VAL(periph)             (REG32(PMU + ((uint32_t)(periph) >> 6U)))
#define PMU_BIT_POS(val)                ((uint32_t)(val) & 0x1FU)

#define PMU_CS0_OFFSET                (0x00000004U)                  /*!< PMU control and status register 0 offset */
#define PMU_CTL1_OFFSET               (0x00000008U)                  /*!< PMU control and status register 1 offset */
#define PMU_CS1_OFFSET                (0x0000000CU)                  /*!< PMU control and status register 1 offset */

#define PMU_FLAG_WUF                  PMU_REGIDX_BIT(PMU_CS0_OFFSET, 0)    /*!< wakeup flag */
#define PMU_FLAG_STBF                 PMU_REGIDX_BIT(PMU_CS0_OFFSET, 1)    /*!< standby flag */
#define PMU_FLAG_LVDF                 PMU_REGIDX_BIT(PMU_CS0_OFFSET, 2)    /*!< low voltage detector status flag */
#define PMU_FLAG_VAUVDF               PMU_REGIDX_BIT(PMU_CS0_OFFSET, 3)    /*!< VDDA low voltage detector status flag */
#define PMU_FLAG_VUVDF0               PMU_REGIDX_BIT(PMU_CS0_OFFSET, 4)    /*!< Vcore under voltage detector record flag */
#define PMU_FLAG_LDOVSRF              PMU_REGIDX_BIT(PMU_CS0_OFFSET, 14)   /*!< ldo voltage ready flag */
#define PMU_FLAG_VAOVDF               PMU_REGIDX_BIT(PMU_CS0_OFFSET, 16)   /*!< VDDA over voltage detector status flag */
#define PMU_FLAG_OVDF                 PMU_REGIDX_BIT(PMU_CS0_OFFSET, 17)   /*!< VDD over voltage detector status flag */
#define PMU_FLAG_VOVDF                PMU_REGIDX_BIT(PMU_CS0_OFFSET, 23)   /*!< Vcore over voltage detector status flag */
#define PMU_FLAG_VUVDF1               PMU_REGIDX_BIT(PMU_CS0_OFFSET, 24)   /*!< Vcore under voltage detector status after digital filtering flag */
#define PMU_FLAG_BLDORF               PMU_REGIDX_BIT(PMU_CTL1_OFFSET, 2)   /*!< Backup domain voltage regulator ready status flag */
#define PMU_FLAG_DPF1                 PMU_REGIDX_BIT(PMU_CS1_OFFSET, 0)    /*!< deep-sleep 1 mode status flag */

/* PMU command constants definitions */
#define WFI_CMD                       ((uint8_t)0x00U)               /*!< use WFI command */
#define WFE_CMD                       ((uint8_t)0x01U)               /*!< use WFE command */

/* function declarations */
/* reset PMU registers */
void pmu_deinit(void);
/* unlock the write protection of PMU registers */
void pmu_unlock(void);
/* lock the write protection of PMU registers */
void pmu_lock(void);

/* voltage detector functions */
/* select PMU VDD low voltage detector threshold */
void pmu_lvd_select(uint32_t lvdt_n);
/* enable PMU VDD low voltage detector */
void pmu_lvd_enable(void);
/* disable PMU VDD low voltage detector */
void pmu_lvd_disable(void);
/* select PMU VDDA low voltage detector threshold */
void pmu_vauvd_select(uint32_t vauvdt_n);
/* enable PMU VDDA low voltage detector */
void pmu_vauvd_enable(void);
/* disable PMU VDDA low voltage detector */
void pmu_vauvd_disable(void);
/* select PMU Vcore over voltage detector threshold */
void pmu_vovd_select(uint32_t vovdt_n);
/* enable PMU Vcore over voltage detector */
void pmu_vovd_enable(void);
/* disable PMU Vcore over voltage detector */
void pmu_vovd_disable(void);
/* select PMU Vcore under voltage detector threshold */
void pmu_vuvd_select(uint32_t vuvdt_n);
/* enable PMU Vcore under voltage detector */
void pmu_vuvd_enable(void);
/* disable PMU Vcore under voltage detector */
void pmu_vuvd_disable(void);
/* PMU vcore over voltage digital noise filter */
void pmu_vovd_filter(uint32_t vovd_dnf);
/* PMU vcore under voltage digital noise filter */
void pmu_vuvd_filter(uint32_t vuvd_dnf);
/* select PMU VDD over voltage detector threshold */
void pmu_ovd_select(uint32_t ovdt_n);
/* enable PMU VDD over voltage detector */
void pmu_ovd_enable(void);
/* disable PMU VDD over voltage detector */
void pmu_ovd_disable(void);
/* select PMU VDDA over voltage detector threshold */
void pmu_vaovd_select(uint32_t vaovdt_n);
/* enable PMU VDDA over voltage detector */
void pmu_vaovd_enable(void);
/* disable PMU VDDA over voltage detector */
void pmu_vaovd_disable(void);

/* set PMU mode */
/* enter sleep mode */
void pmu_to_sleepmode(uint8_t sleepmodecmd);
/* enter deepsleep mode  */
void pmu_to_deepsleepmode(uint32_t ldo, uint8_t deepsleepmodecmd);
/* enter deepsleep mode 1 */
void pmu_to_deepsleepmode_1(uint32_t ldo, uint8_t deepsleepmode1cmd);
/* enter standby mode */
void pmu_to_standbymode(void);
/* enable PMU wakeup pin */
void pmu_wakeup_pin_enable(uint32_t wakeup_pin);
/* disable PMU wakeup pin */
void pmu_wakeup_pin_disable(uint32_t wakeup_pin);
/* PMU wakeup pin input polarity config */
void pmu_wakeup_pin_polarity_config(uint32_t wakeup_pin, uint32_t input_polarity);
/* PMU wakeup pin pull mode config */
void pmu_wakeup_pin_pull_mode_config(uint32_t wakeup_pin, uint32_t pull_mode);

/* backup related functions */
/* enable backup domain write */
void pmu_backup_write_enable(void);
/* disable backup domain write */
void pmu_backup_write_disable(void);
/* enable backup voltage stabilizer */
void pmu_backup_voltage_stabilizer_enable(void);
/* disable backup voltage stabilizer */
void pmu_backup_voltage_stabilizer_disable(void);

/* enable sw config value for exti Deep-sleep 1 mode */
void pmu_deepsleep1_wkup_value_config_enable(void);
/* disable sw config value for exti Deep-sleep 1 mode */
void pmu_deepsleep1_wkup_value_config_disable(void);
/* configure IRC counter before exit Deep-sleep1 mode */
void pmu_exit_deepsleep1_wait_time_config(uint32_t wait_time);

/* flag functions */
/* get flag state */
FlagStatus pmu_flag_get(uint32_t flag);
/* clear flag bit */
void pmu_flag_clear(uint32_t flag);

#endif /* GD32E53X_PMU_H */
