/*!
    \file    gd32e53x_dcache.h
    \brief   definitions for the DCACHE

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

#ifndef GD32E53X_DCACHE_H
#define GD32E53X_DCACHE_H

#include "gd32e53x.h"

/* peripheral definitions */
#define DCACHE                            DCACHE_BASE                        /*!< DCACHE base address */

/* registers definitions */
#define DCACHE_CTL                        REG32((DCACHE) + 0x00000000U)      /*!< DCACHE control register */
#define DCACHE_STAT                       REG32((DCACHE) + 0x00000004U)      /*!< DCACHE status register */
#define DCACHE_INTEN                      REG32((DCACHE) + 0x00000008U)      /*!< DCACHE interrupt enable register */
#define DCACHE_FC                         REG32((DCACHE) + 0x0000000CU)      /*!< DCACHE flag clear register */
#define DCACHE_RHMC                       REG32((DCACHE) + 0x00000010U)      /*!< DCACHE read-hit monitor counter register */
#define DCACHE_RMMC                       REG32((DCACHE) + 0x00000014U)      /*!< DCACHE read-miss monitor counter register */
#define DCACHE_WHMC                       REG32((DCACHE) + 0x00000020U)      /*!< DCACHE write-hit monitor counter register */
#define DCACHE_WMMC                       REG32((DCACHE) + 0x00000024U)      /*!< DCACHE write-miss monitor counter register */
#define DCACHE_MOSADDR                    REG32((DCACHE) + 0x00000028U)      /*!< DCACHE maintenance operation start address register */
#define DCACHE_MOEADDR                    REG32((DCACHE) + 0x0000002CU)      /*!< DCACHE maintenance operation end address register */

/* bits definitions */
/* DCACHE_CTL */
#define DCACHE_CTL_DCACHEEN               BIT(0)                             /*!< dcache enable */
#define DCACHE_CTL_INVALFULL              BIT(1)                             /*!< invalidate the full cache */
#define DCACHE_CTL_WTENFP                 BIT(2)                             /*!< write-through with enforcement policy */
#define DCACHE_CTL_MOM                    BITS(8,10)                         /*!< maintenance operations mode */
#define DCACHE_CTL_STARTMO                BIT(11)                            /*!< start cache maintenance operations */
#define DCACHE_CTL_RHMEN                  BIT(16)                            /*!< read-hit monitor enable */
#define DCACHE_CTL_RMMEN                  BIT(17)                            /*!< read-miss monitor enable */
#define DCACHE_CTL_RHMRST                 BIT(18)                            /*!< read-hit monitor reset */
#define DCACHE_CTL_RMMRST                 BIT(19)                            /*!< read-miss monitor reset */
#define DCACHE_CTL_WHMEN                  BIT(20)                            /*!< write-hit monitor enable */
#define DCACHE_CTL_WMMEN                  BIT(21)                            /*!< write-miss monitor enable */
#define DCACHE_CTL_WHMRST                 BIT(22)                            /*!< write-hit monitor reset */
#define DCACHE_CTL_WMMRST                 BIT(23)                            /*!< write-miss monitor reset */

/* DCACHE_STAT */
#define DCACHE_STAT_FINVLBUSY             BIT(0)                             /*!< full invalidate operation busy flag */
#define DCACHE_STAT_FINVLENDF             BIT(1)                             /*!< full invalidate operation end flag */
#define DCACHE_STAT_ERRF                  BIT(2)                             /*!< dcache error flag */
#define DCACHE_STAT_MOBUSYF               BIT(3)                             /*!< maintenance operation busy flag */
#define DCACHE_STAT_MOENDF                BIT(4)                             /*!< maintenance operation end flag */

/* DCACHE_INTEN */
#define DCACHE_INTEN_BUSYENDIE            BIT(1)                             /*!< busy end interrupt enable */
#define DCACHE_INTEN_ERRIE                BIT(2)                             /*!< cache error interrupt enable */
#define DCACHE_INTEN_MOENDIE              BIT(4)                             /*!< maintenance operation end interrupt enable */

/* DCACHE_FC */
#define DCACHE_FC_FINVLENDFC              BIT(1)                             /*!< software clear full invalidate operation end flag */
#define DCACHE_FC_ERRFC                   BIT(2)                             /*!< software clear cache error flag */
#define DCACHE_FC_MOENDFC                 BIT(4)                             /*!< software clear maintenance operation end flag */

/* DCACHE_RHMC */
#define DCACHE_RHMC_RHMC                  BITS(0,31)                         /*!< read-hit monitor counter */

/* DCACHE_RMMC */
#define DCACHE_RMMC_RMMC                  BITS(0,15)                         /*!< read-miss monitor counter */

/* DCACHE_WHMC */
#define DCACHE_WHMC_WHMC                  BITS(0,31)                         /*!< write-hit monitor counter */

/* DCACHE_WMMC */
#define DCACHE_WMMC_WMMC                  BITS(0,15)                         /*!< write-miss monitor counter */

/* DCACHE_MOSADDR */
#define DCACHE_MOSADDR_MOSADDR            BITS(4,31)                         /*!< maintenance operation start address */

/* DCACHE_MOEADDR */
#define DCACHE_MOEADDR_MOEADDR            BITS(4,31)                         /*!< maintenance operation end address */

/* constants definitions */
/* DCACHE monitor source */
#define DCACHE_MONITOR_READ_HIT           DCACHE_CTL_RHMEN                              /*!< read hit monitor enable */
#define DCACHE_MONITOR_READ_MISS          DCACHE_CTL_RMMEN                              /*!< read miss monitor enable */
#define DCACHE_MONITOR_WRITE_HIT          DCACHE_CTL_WHMEN                              /*!< write hit monitor enable */
#define DCACHE_MONITOR_WRITE_MISS         DCACHE_CTL_WMMEN                              /*!< write miss monitor enable */
#define DCACHE_MONITOR_ALL               (DCACHE_CTL_RHMEN | DCACHE_CTL_RMMEN | \
                                          DCACHE_CTL_WHMEN | DCACHE_CTL_WMMEN)          /*!< all hit monitor enable */

/* DCACHE monitor reset source */
#define DCACHE_MONITOR_RESET_READ_HIT       DCACHE_CTL_RHMRST                       /*!< read hit monitor reset */
#define DCACHE_MONITOR_RESET_READ_MISS      DCACHE_CTL_RMMRST                       /*!< read miss monitor reset */
#define DCACHE_MONITOR_RESET_WRITE_HIT      DCACHE_CTL_WHMRST                       /*!< write hit monitor reset */
#define DCACHE_MONITOR_RESET_WRITE_MISS     DCACHE_CTL_WMMRST                       /*!< write miss monitor reset */
#define DCACHE_MONITOR_RESET_ALL            (DCACHE_CTL_RHMRST | DCACHE_CTL_RMMRST | \
                                            DCACHE_CTL_WHMRST | DCACHE_CTL_WMMRST)   /*!< all hit monitor reset */

/* maintenance operations mode */
#define MOMSEL(regval)                     (BITS(8,10) & ((uint32_t)(regval) << 8))     /*!< maintenance operations mode */
#define DCACHE_MOM_CLEAN                   MOMSEL(1U)                                   /*!< clean range */
#define DCACHE_MOM_INVALID                 MOMSEL(2U)                                   /*!< invalidate range */
#define DCACHE_MOM_CLEAN_INVALID           MOMSEL(3U)                                   /*!< clean and invalidate range */

/* DCACHE flags */
#define DCACHE_FLAG_FINVLBUSY             DCACHE_STAT_FINVLBUSY              /*!< full invalidate operation busy flag */
#define DCACHE_FLAG_FINVLENDF             DCACHE_STAT_FINVLENDF              /*!< full invalidate operation end flag */
#define DCACHE_FLAG_ERRF                  DCACHE_STAT_ERRF                   /*!< dcache error flag */
#define DCACHE_FLAG_MOBUSYF               DCACHE_STAT_MOBUSYF                /*!< maintenance operation busy flag */
#define DCACHE_FLAG_MOENDF                DCACHE_STAT_MOENDF                 /*!< maintenance operation end flag */

/* DCACHE interrupt flags */
#define DCACHE_INT_FLAG_FINVLENDF         DCACHE_STAT_FINVLENDF              /*!< full invalidate operation end interrupt flag */
#define DCACHE_INT_FLAG_ERRF              DCACHE_STAT_ERRF                   /*!< cache error interrupt flag */
#define DCACHE_INT_FLAG_MOENDF            DCACHE_STAT_MOENDF                 /*!< maintenance operation end interrupt flag */

/* DCACHE interrupt source */
#define DCACHE_INT_BUSYENDIE                  DCACHE_INTEN_BUSYENDIE             /*!< busy end interrupt enable */
#define DCACHE_INT_ERRIE                      DCACHE_INTEN_ERRIE                 /*!< error interrupt enable */
#define DCACHE_INT_MOENDIE                    DCACHE_INTEN_MOENDIE               /*!< maintenance operation end interrupt enable */

/* function declarations */
/* enable DCACHE */
void dcache_enable(void);
/* disable DCACHE */
void dcache_disable(void);

/* invalidate the full cache */
void dcache_invalidate(void);
/*enable force write-through policy */
void dcache_force_wt_enable(void);
/*disable force write-through policy */
void dcache_force_wt_disable(void);
/* enable the dcache monitor */
void dcache_monitor_enable(uint32_t monitor_source);
/* disable the dcache monitor */
void dcache_monitor_disable(uint32_t monitor_source);
/* reset the dcache monitor */
void dcache_monitor_reset(uint32_t reset_monitor_source);

/* configure maintenance operations mode */
void dcache_maintenance_mode_config(const uint32_t addr, uint32_t size, uint32_t cmd);

/* get read-hit monitor counter */
uint32_t dcache_read_hit_monitor_counter_get(void);
/* get read-miss monitor counter */
uint32_t dcache_read_miss_monitor_counter_get(void);
/* get write-hit monitor counter */
uint32_t dcache_write_hit_monitor_counter_get(void);
/* get write-miss monitor counter */
uint32_t dcache_write_miss_monitor_counter_get(void);

/* flag and interrupt functions */
/* get DCACHE flag */
FlagStatus dcache_flag_get(uint32_t flag);
/* clear DCACHE flag */
void dcache_flag_clear(uint32_t flag);
/* enable DCACHE interrupt */
void dcache_interrupt_enable(uint32_t interrupt);
/* disable DCACHE interrupt */
void dcache_interrupt_disable(uint32_t interrupt);
/* get DCACHE interrupt flag */
FlagStatus dcache_interrupt_flag_get(uint32_t int_flag);
/* clear DCACHE interrupt flag */
void dcache_interrupt_flag_clear(uint32_t int_flag);

#endif /* GD32E53X_DCACHE_H */
