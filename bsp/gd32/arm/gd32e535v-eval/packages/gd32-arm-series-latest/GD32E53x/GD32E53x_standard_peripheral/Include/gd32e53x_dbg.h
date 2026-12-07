/*!
    \file    gd32e53x_dbg.h
    \brief   definitions for the DBG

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

#ifndef GD32E53X_DBG_H
#define GD32E53X_DBG_H

#include "gd32e53x.h"

/* DBG definitions */
#define DBG                     DBG_BASE                     /*!< DBG base address */

/* registers definitions */
#define DBG_ID                  REG32(DBG + 0x00000000U)     /*!< DBG_ID code register */
#define DBG_CTL0                REG32(DBG + 0x00000004U)     /*!< DBG control register 0 */
#define DBG_CTL1                REG32(DBG + 0x00000008U)     /*!< DBG control register 1 */
#define DBG_CTL2                REG32(DBG + 0x0000000CU)     /*!< DBG control register 2 */

/* DBG_ID */
#define DBG_ID_ID_CODE           BITS(0,31)                  /*!< DBG ID code */

/* DBG_CTL0 */
#define DBG_CTL0_SLP_HOLD        BIT(0)                      /*!< keep debugger connection during sleep mode */
#define DBG_CTL0_DSLP_HOLD       BIT(1)                      /*!< keep debugger connection during deep sleep mode */
#define DBG_CTL0_STB_HOLD        BIT(2)                      /*!< keep debugger connection during standby mode */
#define DBG_CTL0_CAN2_HOLD       BIT(3)                      /*!< hold CAN2 receive register counter when core is halted */
#define DBG_CTL0_TRACE_IOEN      BIT(5)                      /*!< enable trace pin allocation */
#define DBG_CTL0_FWDGT_HOLD      BIT(8)                      /*!< hold FWDGT counter when core is halted */
#define DBG_CTL0_WWDGT_HOLD      BIT(9)                      /*!< hold WWDGT counter when core is halted */
#define DBG_CTL0_TIMER0_HOLD     BIT(10)                     /*!< hold TIMER0 counter when core is halted */
#define DBG_CTL0_TIMER1_HOLD     BIT(11)                     /*!< hold TIMER1 counter when core is halted */
#define DBG_CTL0_TIMER2_HOLD     BIT(12)                     /*!< hold TIMER2 counter when core is halted */
#define DBG_CTL0_TIMER3_HOLD     BIT(13)                     /*!< hold TIMER3 counter when core is halted */
#define DBG_CTL0_CAN0_HOLD       BIT(14)                     /*!< hold CAN0 receive register counter when core is halted */
#define DBG_CTL0_I2C0_HOLD       BIT(15)                     /*!< hold I2C0 smbus timeout when core is halted */
#define DBG_CTL0_I2C1_HOLD       BIT(16)                     /*!< hold I2C1 smbus timeout when core is halted */
#define DBG_CTL0_TIMER7_HOLD     BIT(17)                     /*!< hold TIMER7 counter when core is halted */
#define DBG_CTL0_TIMER4_HOLD     BIT(18)                     /*!< hold TIMER4 counter when core is halted */
#define DBG_CTL0_TIMER5_HOLD     BIT(19)                     /*!< hold TIMER5 counter when core is halted */
#define DBG_CTL0_TIMER6_HOLD     BIT(20)                     /*!< hold TIMER6 counter when core is halted */
#define DBG_CTL0_CAN1_HOLD       BIT(21)                     /*!< hold CAN1 receive register counter when core is halted */
#define DBG_CTL0_I2C2_HOLD       BIT(22)                     /*!< hold I2C2 smbus timeout when core is halted */
#define DBG_CTL0_TIMER12_HOLD    BIT(26)                     /*!< hold TIMER12 counter when core is halted */
#define DBG_CTL0_TIMER13_HOLD    BIT(27)                     /*!< hold TIMER13 counter when core is halted */
#define DBG_CTL0_TIMER9_HOLD     BIT(29)                     /*!< hold TIMER9 counter when core is halted */
#define DBG_CTL0_TIMER10_HOLD    BIT(30)                     /*!< hold TIMER10 counter when core is halted */

/* DBG_CTL1 */
#define DBG_CTL1_RTC_HOLD        BIT(8)                      /*!< hold RTC counter clock when core is halted */
#define DBG_CTL1_TIMER20_HOLD    BIT(9)                      /*!< hold TIMER20 counter when core is halted */
#define DBG_CTL1_TIMER50_HOLD    BIT(10)                     /*!< hold TIMER50 counter when core is halted */
#define DBG_CTL1_TIMER51_HOLD    BIT(11)                     /*!< hold TIMER51 counter when core is halted */
#define DBG_CTL1_TIMER14_HOLD    BIT(16)                     /*!< hold TIMER14 counter when core is halted */
#define DBG_CTL1_TIMER40_HOLD    BIT(19)                     /*!< hold TIMER40 counter when core is halted */
#define DBG_CTL1_TIMER41_HOLD    BIT(20)                     /*!< hold TIMER41 counter when core is halted */
#define DBG_CTL1_TIMER42_HOLD    BIT(21)                     /*!< hold TIMER42 counter when core is halted */
#define DBG_CTL1_TIMER43_HOLD    BIT(22)                     /*!< hold TIMER43 counter when core is halted */
#define DBG_CTL1_TIMER44_HOLD    BIT(23)                     /*!< hold TIMER44 counter when core is halted */

/* DBG_CTL2 */
#define DBG_CTL2_LK              BIT(31)                     /*!< DBG register unlock */

/* constants definitions */
/* keep debugger connection */
#define DBG_LOW_POWER_SLEEP      DBG_CTL0_SLP_HOLD             /*!< keep debugger connection during sleep mode */
#define DBG_LOW_POWER_DEEPSLEEP  DBG_CTL0_DSLP_HOLD            /*!< keep debugger connection during deepsleep mode */
#define DBG_LOW_POWER_STANDBY    DBG_CTL0_STB_HOLD             /*!< keep debugger connection during standby mode */

/* define the peripheral debug hold bit position and its register index offset */
#define DBG_REGIDX_BIT(regidx, bitpos)      (((regidx) << 6) | (bitpos))
#define DBG_REG_VAL(periph)                 (REG32(DBG + ((uint32_t)(periph) >> 6)))
#define DBG_BIT_POS(val)                    ((uint32_t)(val) & 0x1FU)

/* register index */
#define DBG_IDX_CTL0             ((uint32_t)0x00000004U)
#define DBG_IDX_CTL1             ((uint32_t)0x00000008U)

typedef enum {
    DBG_CAN2_HOLD              = DBG_REGIDX_BIT(DBG_IDX_CTL0, 3U),                   /*!< hold CAN2 receive register counter when core is halted */
    DBG_FWDGT_HOLD             = DBG_REGIDX_BIT(DBG_IDX_CTL0, 8U),                   /*!< hold FWDGT counter when core is halted */
    DBG_WWDGT_HOLD             = DBG_REGIDX_BIT(DBG_IDX_CTL0, 9U),                   /*!< hold WWDGT counter when core is halted */
    DBG_TIMER0_HOLD            = DBG_REGIDX_BIT(DBG_IDX_CTL0, 10U),                  /*!< hold TIMER0 counter when core is halted */
    DBG_TIMER1_HOLD            = DBG_REGIDX_BIT(DBG_IDX_CTL0, 11U),                  /*!< hold TIMER1 counter when core is halted */
    DBG_TIMER2_HOLD            = DBG_REGIDX_BIT(DBG_IDX_CTL0, 12U),                  /*!< hold TIMER2 counter when core is halted */
    DBG_TIMER3_HOLD            = DBG_REGIDX_BIT(DBG_IDX_CTL0, 13U),                  /*!< hold TIMER3 counter when core is halted */
    DBG_CAN0_HOLD              = DBG_REGIDX_BIT(DBG_IDX_CTL0, 14U),                  /*!< hold CAN0 receive register counter when core is halted */
    DBG_I2C0_HOLD              = DBG_REGIDX_BIT(DBG_IDX_CTL0, 15U),                  /*!< hold I2C0 smbus timeout when core is halted */
    DBG_I2C1_HOLD              = DBG_REGIDX_BIT(DBG_IDX_CTL0, 16U),                  /*!< hold I2C1 smbus timeout when core is halted */
    DBG_TIMER7_HOLD            = DBG_REGIDX_BIT(DBG_IDX_CTL0, 17U),                  /*!< hold TIMER7 counter when core is halted */
    DBG_TIMER4_HOLD            = DBG_REGIDX_BIT(DBG_IDX_CTL0, 18U),                  /*!< hold TIMER4 counter when core is halted */
    DBG_TIMER5_HOLD            = DBG_REGIDX_BIT(DBG_IDX_CTL0, 19U),                  /*!< hold TIMER5 counter when core is halted */
    DBG_TIMER6_HOLD            = DBG_REGIDX_BIT(DBG_IDX_CTL0, 20U),                  /*!< hold TIMER6 counter when core is halted */
    DBG_CAN1_HOLD              = DBG_REGIDX_BIT(DBG_IDX_CTL0, 21U),                  /*!< hold CAN1 receive register counter when core is halted */
    DBG_I2C2_HOLD              = DBG_REGIDX_BIT(DBG_IDX_CTL0, 22U),                  /*!< hold I2C2 smbus timeout when core is halted */
    DBG_TIMER12_HOLD           = DBG_REGIDX_BIT(DBG_IDX_CTL0, 26U),                  /*!< hold TIMER12 counter when core is halted */
    DBG_TIMER13_HOLD           = DBG_REGIDX_BIT(DBG_IDX_CTL0, 27U),                  /*!< hold TIMER13 counter when core is halted */
    DBG_TIMER9_HOLD            = DBG_REGIDX_BIT(DBG_IDX_CTL0, 29U),                  /*!< hold TIMER9 counter when core is halted */
    DBG_TIMER10_HOLD           = DBG_REGIDX_BIT(DBG_IDX_CTL0, 30U),                  /*!< hold TIMER10 counter when core is halted */
    DBG_TIMER44_HOLD           = DBG_REGIDX_BIT(DBG_IDX_CTL1, 23U),                  /*!< hold TIMER44 counter when core is halted */
    DBG_TIMER43_HOLD           = DBG_REGIDX_BIT(DBG_IDX_CTL1, 22U),                  /*!< hold TIMER43 counter when core is halted */
    DBG_TIMER42_HOLD           = DBG_REGIDX_BIT(DBG_IDX_CTL1, 21U),                  /*!< hold TIMER42 counter when core is halted */
    DBG_TIMER41_HOLD           = DBG_REGIDX_BIT(DBG_IDX_CTL1, 20U),                  /*!< hold TIMER41 counter when core is halted */
    DBG_TIMER40_HOLD           = DBG_REGIDX_BIT(DBG_IDX_CTL1, 19U),                  /*!< hold TIMER40 counter when core is halted */
    DBG_TIMER14_HOLD           = DBG_REGIDX_BIT(DBG_IDX_CTL1, 16U),                  /*!< hold TIMER14 counter when core is halted */
    DBG_TIMER51_HOLD           = DBG_REGIDX_BIT(DBG_IDX_CTL1, 11U),                  /*!< hold TIMER51 counter when core is halted */
    DBG_TIMER50_HOLD           = DBG_REGIDX_BIT(DBG_IDX_CTL1, 10U),                  /*!< hold TIMER50 counter when core is halted */
    DBG_TIMER20_HOLD           = DBG_REGIDX_BIT(DBG_IDX_CTL1, 9U),                   /*!< hold TIMER20 counter when core is halted */
    DBG_RTC_HOLD               = DBG_REGIDX_BIT(DBG_IDX_CTL1, 8U),                   /*!< hold RTC counter clock when core is halted */
} dbg_periph_enum;

/* function declarations */
/* deinitialize the DBG */
void dbg_deinit(void);
/* read DBG_ID code register */
uint32_t dbg_id_get(void);

/* unlock DBG registers */
void dbg_register_unlock(void);
/* lock DBG registers */
void dbg_register_lock(void);

/* enable low power behavior when the MCU is in debug mode */
void dbg_low_power_enable(uint32_t dbg_low_power);
/* disable low power behavior when the MCU is in debug mode */
void dbg_low_power_disable(uint32_t dbg_low_power);

/* enable peripheral behavior when the MCU is in debug mode */
void dbg_periph_enable(dbg_periph_enum dbg_periph);
/* disable peripheral behavior when the MCU is in debug mode */
void dbg_periph_disable(dbg_periph_enum dbg_periph);

/* enable trace pin assignment */
void dbg_trace_pin_enable(void);
/* disable trace pin assignment */
void dbg_trace_pin_disable(void);

#endif /* GD32E53X_DBG_H */
