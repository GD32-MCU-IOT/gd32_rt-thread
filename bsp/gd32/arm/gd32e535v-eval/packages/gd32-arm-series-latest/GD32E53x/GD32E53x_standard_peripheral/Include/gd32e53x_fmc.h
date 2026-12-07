/*!
    \file    gd32e53x_fmc.h
    \brief   definitions for the FMC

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

#ifndef GD32E53X_FMC_H
#define GD32E53X_FMC_H

#include "gd32e53x.h"

/* FMC and option bytes definition */
#define FMC                                   FMC_BASE                              /*!< FMC base address */

/* registers definitions */
#define FMC_WS                                REG32(FMC + 0x00000000U)              /*!< wait state register */
#define FMC_KEY                               REG32(FMC + 0x00000004U)              /*!< unlock key register */
#define FMC_OBKEY                             REG32(FMC + 0x00000008U)              /*!< option byte unlock key register */
#define FMC_STAT                              REG32(FMC + 0x0000000CU)              /*!< status register */
#define FMC_CTL                               REG32(FMC + 0x00000010U)              /*!< control register */
#define FMC_ADDR                              REG32(FMC + 0x00000014U)              /*!< address register */
#define FMC_ECCCTL                            REG32(FMC + 0x00000018U)              /*!< ECC control register */
#define FMC_OFRG                              REG32(FMC + 0x0000001CU)              /*!< offset region register */
#define FMC_OFVR                              REG32(FMC + 0x00000020U)              /*!< offset value register */
#define FMC_SCRCTL                            REG32(FMC + 0x00000024U)              /*!< SCR control register */
#define FMC_OBCTL                             REG32(FMC + 0x00000028U)              /*!< option byte control register */
#define FMC_SCRWLK                            REG32(FMC + 0x0000002CU)              /*!< SCR write lock register */
#define FMC_WP0                               REG32(FMC + 0x00000030U)              /*!< erase/program protection register 0 */
#define FMC_WP1                               REG32(FMC + 0x00000034U)              /*!< erase/program protection register 1 */
#define FMC_WP2                               REG32(FMC + 0x00000038U)              /*!< erase/program protection register 2 */
#define FMC_WP3                               REG32(FMC + 0x0000003CU)              /*!< erase/program protection register 3 */
#define FMC_OTPDATA1_LLK                      REG32(FMC + 0x00000044U)              /*!< OTP DATA1 low block lock register */
#define FMC_OTPDATA1_HLK                      REG32(FMC + 0x00000048U)              /*!< OTP DATA1 high block lock register */
#define FMC_OTPDATA2_LLK                      REG32(FMC + 0x0000004CU)              /*!< OTP DATA2 low block lock register */
#define FMC_OTPDATA2_HLK                      REG32(FMC + 0x00000050U)              /*!< OTP DATA2 high block lock register */
#define FMC_OTPDATA2_LR_CTL                   REG32(FMC + 0x00000054U)              /*!< OTP DATA2 low read control register */
#define FMC_OTPDATA2_HR_CTL                   REG32(FMC + 0x00000058U)              /*!< OTP DATA2 high read control register */
#define FMC_ECCCS                             REG32(FMC + 0x00000060U)              /*!< ECC control and status register */
#define FMC_ECCADDR                           REG32(FMC + 0x00000064U)              /*!< ECC address register */
#define FMC_PID0                              REG32(FMC + 0x00000100U)              /*!< product ID register0 */
#define FMC_PID1                              REG32(FMC + 0x00000104U)              /*!< product ID register1 */

/* bits definitions */
/* FMC_WS */
#define FMC_WS_WSCNT                          BITS(0,2)                             /*!< wait state counter register */
#define FMC_WS_PFEN                           BIT(4)                                /*!< pre-fetch enable */
#define FMC_WS_FLSMOD                         BIT(14)                               /*!< flash goto sleep mode or power-down mode when MCU enters deepsleep mode */

/* FMC_KEY */
#define FMC_KEY_KEY                           BITS(0,31)                            /*!< FMC_CTL unlock key */

/* FMC_OBKEY */
#define FMC_OBKEY_OBKEY                       BITS(0,31)                            /*!< option bytes unlock key */

/* FMC_STAT */
#define FMC_STAT_BUSY                         BIT(0)                                /*!< flash busy flag */
#define FMC_STAT_PGSERR                       BIT(1)                                /*!< flash program sequence error flag */
#define FMC_STAT_PGERR                        BIT(2)                                /*!< flash program error flag */
#define FMC_STAT_PGAERR                       BIT(3)                                /*!< flash program alignment error flag */
#define FMC_STAT_WPERR                        BIT(4)                                /*!< erase/program protection error flag */
#define FMC_STAT_ENDF                         BIT(5)                                /*!< end of operation flag */
#define FMC_STAT_OBERR                        BIT(6)                                /*!< option byte read error flag */
#define FMC_STAT_OFERR                        BIT(8)                                /*!< offset region error flag */
#define FMC_STAT_FLSPWR                       BIT(31)                               /*!< flash power ready flag */

/* FMC_CTL */
#define FMC_CTL_PG                            BIT(0)                                /*!< main flash program command */
#define FMC_CTL_PER                           BIT(1)                                /*!< main flash page erase command */
#define FMC_CTL_MER                           BIT(2)                                /*!< main flash mass erase command */
#define FMC_CTL_ERRIE                         BIT(10)                               /*!< error interrupt enable */
#define FMC_CTL_ENDIE                         BIT(12)                               /*!< end of operation interrupt enable */
#define FMC_CTL_OBERRIE                       BIT(13)                               /*!< option byte read error interrupt enable */
#define FMC_CTL_OFERRIE                       BIT(15)                               /*!< offset region error interrupt enable */
#define FMC_CTL_START                         BIT(16)                               /*!< send command to FMC bit */
#define FMC_CTL_OBSTART                       BIT(17)                               /*!< send option byte change command to FMC bit */
#define FMC_CTL_OBLK                          BIT(30)                               /*!< OB lock bit */
#define FMC_CTL_LK                            BIT(31)                               /*!< FMC_CTL lock bit */

/* FMC_ADDR */
#define FMC_ADDR_ADDR                         BITS(0,31)                            /*!< address of flash to be erased/programmed */

/* FMC_ECCCTL */
#define FMC_ECCCTL_SRAM_ECCSEL                BIT(0)                                /*!< SRAM ECC enable control select */
#define FMC_ECCCTL_SRAM_ECCEN                 BIT(1)                                /*!< SRAM ECC enable */
#define FMC_ECCCTL_ICACHE_ECCEN               BIT(2)                                /*!< ICACHE ECC enable */
#define FMC_ECCCTL_DCACHE_ECCEN               BIT(3)                                /*!< DCACHE ECC enable */

/* FMC_OFRG */
#define FMC_OFRG_OF_SPAGE                     BITS(0,7)                             /*!< start page of offset region */
#define FMC_OFRG_OF_EPAGE                     BITS(16,23)                           /*!< end page of offset region */

/* FMC_OFVR */
#define FMC_OFVR_OFVALUE                      BITS(0,7)                             /*!< offset value */

/* FMC_SCRCTL */
#define FMC_SCRCTL_SCRREN                     BITS(0,15)                            /*!< SCR area read enable bits */

/* FMC_OBCTL */
#define FMC_OBCTL_SPC                         BITS(0,7)                             /*!< option byte security protection value */
#define FMC_OBCTL_NFWDG_HW                    BIT(8)                                /*!< option byte free watchdog configuration bit */
#define FMC_OBCTL_NRST_DPSLP                  BIT(9)                                /*!< option byte deepsleep reset value bit */
#define FMC_OBCTL_NRST_STDBY                  BIT(10)                               /*!< option byte standby reset value bit */
#define FMC_OBCTL_SRAM_ECCEN                  BIT(11)                               /*!< option byte sram ecc function bit */
#define FMC_OBCTL_BOR_EN                      BIT(12)                               /*!< option byte BOR enable bit */
#define FMC_OBCTL_BOR_TH                      BITS(13,15)                           /*!< option byte BOR threshold status bits */
#define FMC_OBCTL_NSWBT0                      BIT(16)                               /*!< option byte software BOOT0 bit */
#define FMC_OBCTL_NBOOT1                      BIT(17)                               /*!< option byte NBOOT1 option bit */
#define FMC_OBCTL_NBOOT0                      BIT(18)                               /*!< option byte NBOOT0 option bit */
#define FMC_OBCTL_FWDGSPD_STDBY               BIT(19)                               /*!< option byte FWDGT suspend option in standby mode configuration bit */
#define FMC_OBCTL_FWDGSPD_DPSLP               BIT(20)                               /*!< option byte FWDGT suspend option in deepsleep mode configuration bit */
#define FMC_OBCTL_BOREF_TH                    BITS(21,23)                           /*!< option byte BOR eflash threshold status bits */
#define FMC_OBCTL_SRAM_RST                    BIT(24)                               /*!< option byte sram initialize bit */
#define FMC_OBCTL_ICACHE_ECCEN                BIT(25)                               /*!< option byte icache ecc function bit */
#define FMC_OBCTL_DCACHE_ECCEN                BIT(26)                               /*!< option byte dcache ecc function bit */

/* FMC_SCRWLK */
#define FMC_SCRWLK_SCRWLK                     BITS(0,15)                            /*!< option byte SCR area write enable bits */

/* FMC_WPx */
#define FMC_WPx_SADDR                         BITS(0,7)                             /*!< write protection area x start offset */
#define FMC_WPx_EADDR                         BITS(16,23)                           /*!< write protection area x end offset */

/* FMC_OTPDATA1_LLK */
#define FMC_OTPDATA1_LLK_OTPDATA1_LWLK         BITS(0,31)                            /*!< option byte OTPDATA1 area write enable bits */

/* FMC_OTPDATA1_HLK */
#define FMC_OTPDATA1_HLK_OTPDATA1_HWLK         BITS(0,31)                            /*!< option byte OTPDATA1 area write enable bits */

/* FMC_OTPDATA2_LLK */
#define FMC_OTPDATA2_LLK_OTPDATA2_LWLK         BITS(0,31)                            /*!< option byte OTPDATA2 area write enable bits */

/* FMC_OTPDATA2_HLK */
#define FMC_OTPDATA2_HLK_OTPDATA2_HWLK         BITS(0,31)                            /*!< option byte OTPDATA2 area write enable bits */

/* FMC_OTPDATA2_LR_CTL */
#define FMC_OTPDATA2_LR_CTL_OTPDATA2_LREN      BITS(0,31)                            /*!< OTPDATA2 area read enable bits */

/* FMC_OTPDATA2_HR_CTL */
#define FMC_OTPDATA2_HR_CTL_OTPDATA2_HREN      BITS(0,31)                            /*!< OTPDATA2 area read enable bits */

/* FMC_ECCCS */
#define FMC_ECCCS_ECCCOR                       BIT(0)                                /*!< single bit ECC error flag */
#define FMC_ECCCS_ECCDET                       BIT(1)                                /*!< double bits ECC error flag */
#define FMC_ECCCS_ECCCORIE                     BIT(15)                               /*!< single bit ECC error interrupt enable bit */
#define FMC_ECCCS_ECCINJDATA                   BITS(24,25)                           /*!< fault injection bit on flash */
#define FMC_ECCCS_ECCINJEN                     BIT(31)                               /*!< ECC fault injection enable */

/* FMC_ECCADDR */
#define FMC_ECCADDR_ECCEAR                    BITS(0,31)                            /*!< ECC error logic address */

/* constants definitions */
/* fmc state */
typedef enum {
    FMC_READY = 0,                                                                  /*!< the operation has been completed */
    FMC_BUSY,                                                                       /*!< the operation is in progress */
    FMC_PGSERR,                                                                     /*!< program sequence error */
    FMC_PGERR,                                                                      /*!< program error */
    FMC_PGAERR,                                                                     /*!< program alignment error */
    FMC_WPERR,                                                                      /*!< erase/program protection error */
    FMC_ENDF,                                                                       /*!< End of operation flag bit */
    FMC_OBERR,                                                                      /*!< option byte read error */
    FMC_OFERR,                                                                      /*!< offset region error */
    FMC_FLSPWR,                                                                     /*!< flash power ready */
    FMC_TOERR,                                                                      /*!< timeout error */
    FMC_OB_HSPC,                                                                    /*!< high security protection */
} fmc_state_enum;

/* unlock key */
#define UNLOCK_KEY0                        ((uint32_t)0x45670123U)                          /*!< FMC_CTL unlock key 0 */
#define UNLOCK_KEY1                        ((uint32_t)0xCDEF89ABU)                          /*!< FMC_CTL unlock key 1 */

/* FMC wait state added */
#define WS_WSCNT(regval)                      (BITS(0,2) & ((uint32_t)(regval)))
#define FMC_WAIT_STATE_0                      WS_WSCNT(0)                           /*!< 0 wait state added */
#define FMC_WAIT_STATE_1                      WS_WSCNT(1)                           /*!< 1 wait state added */
#define FMC_WAIT_STATE_2                      WS_WSCNT(2)                           /*!< 2 wait state added */
#define FMC_WAIT_STATE_3                      WS_WSCNT(3)                           /*!< 3 wait state added */
#define FMC_WAIT_STATE_4                      WS_WSCNT(4)                           /*!< 4 wait state added */
#define FMC_WAIT_STATE_5                      WS_WSCNT(5)                           /*!< 5 wait state added */

#if (defined(GD32E535) || defined(GD32E53P) || defined(GD32E537))
#define FMC_WAIT_STATE_6                      WS_WSCNT(6)                           /*!< 6 wait state added */
#define FMC_WAIT_STATE_7                      WS_WSCNT(7)                           /*!< 7 wait state added */
#endif

/* ECC select */
#define ECC_SEL_FROM_OB                       ((uint32_t)0x0U)                      /*!< ecc enable select from option byte */
#define ECC_SEL_FROM_REG                      ((uint32_t)0x1U)                      /*!< ecc enable select from register */

/* SCR data block read enable */
#define SCR_READABLE_BLOCK_0                  BIT(0)                                /*!< SCR read enable of data block 0  */
#define SCR_READABLE_BLOCK_1                  BIT(1)                                /*!< SCR read enable of data block 1  */
#define SCR_READABLE_BLOCK_2                  BIT(2)                                /*!< SCR read enable of data block 2  */
#define SCR_READABLE_BLOCK_3                  BIT(3)                                /*!< SCR read enable of data block 3  */
#define SCR_READABLE_BLOCK_4                  BIT(4)                                /*!< SCR read enable of data block 4  */
#define SCR_READABLE_BLOCK_5                  BIT(5)                                /*!< SCR read enable of data block 5  */
#define SCR_READABLE_BLOCK_6                  BIT(6)                                /*!< SCR read enable of data block 6  */
#define SCR_READABLE_BLOCK_7                  BIT(7)                                /*!< SCR read enable of data block 7  */
#define SCR_READABLE_BLOCK_8                  BIT(8)                                /*!< SCR read enable of data block 8  */
#define SCR_READABLE_BLOCK_9                  BIT(9)                                /*!< SCR read enable of data block 9  */
#define SCR_READABLE_BLOCK_10                 BIT(10)                               /*!< SCR read enable of data block 10 */
#define SCR_READABLE_BLOCK_11                 BIT(11)                               /*!< SCR read enable of data block 11 */
#define SCR_READABLE_BLOCK_12                 BIT(12)                               /*!< SCR read enable of data block 12 */
#define SCR_READABLE_BLOCK_13                 BIT(13)                               /*!< SCR read enable of data block 13 */
#define SCR_READABLE_BLOCK_14                 BIT(14)                               /*!< SCR read enable of data block 14 */
#define SCR_READABLE_BLOCK_15                 BIT(15)                               /*!< SCR read enable of data block 15 */
#define SCR_READABLE_BLOCK_ALL                BITS(0,15)                            /*!< SCR read enable of ALL data blocks */

/* option byte security protection configuration */
#define FMC_NSPC                              ((uint8_t)0xA5U)                      /*!< no security protection */
#define FMC_LSPC                              ((uint8_t)0xBBU)                      /*!< low security protection */
#define FMC_HSPC                              ((uint8_t)0xCCU)                      /*!< high security protection */

/* option byte software/hardware free watchdog timer */
#define OBCTL_NFWDG_HW(regval)                (BIT(8) & ((uint32_t)(regval) << 8U))
#define OB_FWDGT_HW                           OBCTL_NFWDG_HW(0)                     /*!< hardware free watchdog */
#define OB_FWDGT_SW                           OBCTL_NFWDG_HW(1)                     /*!< software free watchdog */

/* option byte reset or not entering deep sleep mode */
#define OBCTL_NRST_DPSLP(regval)              (BIT(9) & ((uint32_t)(regval) << 9U))
#define OB_DEEPSLEEP_RST                      OBCTL_NRST_DPSLP(0)                   /*!< generate a reset instead of entering deepsleep mode */
#define OB_DEEPSLEEP_NRST                     OBCTL_NRST_DPSLP(1)                   /*!< no reset when entering deepsleep mode */

/* option byte reset or not entering standby mode */
#define OBCTL_NRST_STDBY(regval)              (BIT(10) & ((uint32_t)(regval) << 10U))
#define OB_STDBY_RST                          OBCTL_NRST_STDBY(0)                   /*!< generate a reset instead of entering standby mode */
#define OB_STDBY_NRST                         OBCTL_NRST_STDBY(1)                   /*!< no reset when entering standby mode */

/* option byte sram ecc function value */
#define OBCTL_SRAM_ECCEN(regval)              (BIT(11) & ((uint32_t)(regval) << 11U))
#define OB_SRAMECC_DISABLE                    OBCTL_SRAM_ECCEN(0)                  /*!< sram ecc function disable */
#define OB_SRAMECC_ENABLE                     OBCTL_SRAM_ECCEN(1)                  /*!< sram ecc function enable */

/* option byte BOR enable value */
#define OBCTL_BOR_EN(regval)                  (BIT(12) & ((uint32_t)(regval) << 12U))
#define OB_BOR_ENABLE                          OBCTL_BOR_EN(0)                       /*!< BOR enable */
#define OB_BOR_DISABLE                         OBCTL_BOR_EN(1)                       /*!< BOR disable */

/* option byte BOR threshold value */
#define OBCTL_BOR_TH(regval)                  (BITS(13,15) & ((uint32_t)(regval) << 13U))
#define OB_BOR_TH_VALUE0                      OBCTL_BOR_TH(0)                       /*!< BOR threshold value 0 */
#define OB_BOR_TH_VALUE1                      OBCTL_BOR_TH(1)                       /*!< BOR threshold value 1 */
#define OB_BOR_TH_VALUE2                      OBCTL_BOR_TH(2)                       /*!< BOR threshold value 2 */
#define OB_BOR_TH_VALUE3                      OBCTL_BOR_TH(3)                       /*!< BOR threshold value 3 */
#define OB_BOR_TH_VALUE4                      OBCTL_BOR_TH(4)                       /*!< BOR threshold value 4 */
#define OB_BOR_TH_VALUE5                      OBCTL_BOR_TH(5)                       /*!< BOR threshold value 5 */
#define OB_BOR_TH_VALUE6                      OBCTL_BOR_TH(6)                       /*!< BOR threshold value 6 */
#define OB_BOR_TH_VALUE7                      OBCTL_BOR_TH(7)                       /*!< BOR threshold value 7 */

/* option byte software boot0 */
#define OBCTL_NSWBT0(regval)                  (BIT(16) & ((uint32_t)(regval) << 16U))
#define OB_NSWBOOT0_FROM_OB_BOOT0             OBCTL_NSWBT0(0)                       /*!< BOOT0 taken from the option bit NBOOT0 */
#define OB_NSWBOOT0_FROM_PIN                  OBCTL_NSWBT0(1)                       /*!< BOOT0 taken from PA14/BOOT0 pin */

/* option byte boot1 configuration */
#define OBCTL_NBOOT1(regval)                  (BIT(17) & ((uint32_t)(regval) << 17U))
#define OB_NBOOT1_VALUE_0                     OBCTL_NBOOT1(0)                       /*!< option byte BOOT1 is value 1 */
#define OB_NBOOT1_VALUE_1                     OBCTL_NBOOT1(1)                       /*!< option byte BOOT1 is value 0 */

/* option byte boot0 configuration */
#define OBCTL_NBOOT0(regval)                  (BIT(18) & ((uint32_t)(regval) << 18U))
#define OB_NBOOT0_VALUE_0                     OBCTL_NBOOT0(0)                       /*!< option byte BOOT0 is value 1 */
#define OB_NBOOT0_VALUE_1                     OBCTL_NBOOT0(1)                       /*!< option byte BOOT0 is value 0 */

/* option byte FWDG status in standby mode */
#define OBCTL_FWDGSPD_STDBY(regval)           (BIT(19) & ((uint32_t)(regval) << 19U))
#define OB_STDBY_FWDGT_SUSPEND                OBCTL_FWDGSPD_STDBY(0)                /*!< free watchdog is suspended in standby mode */
#define OB_STDBY_FWDGT_RUN                    OBCTL_FWDGSPD_STDBY(1)                /*!< free watchdog is running in standby mode */

/* option byte FWDG status in deep-sleep mode */
#define OBCTL_FWDGSPD_DPSLP(regval)           (BIT(20) & ((uint32_t)(regval) << 20U))
#define OB_DPSLP_FWDGT_SUSPEND                OBCTL_FWDGSPD_DPSLP(0)                /*!< free watchdog is suspended in deep-sleep mode */
#define OB_DPSLP_FWDGT_RUN                    OBCTL_FWDGSPD_DPSLP(1)                /*!< free watchdog is running in deep-sleep mode */

/* option byte BOR EF threshold value */
#define OBCTL_BOR_EF_TH(regval)               (BITS(21,23) & ((uint32_t)(regval) << 21U))
#define OB_BOR_EF_TH_VALUE0                   OBCTL_BOR_EF_TH(0)                    /*!< BOR eflash threshold value 0 */
#define OB_BOR_EF_TH_VALUE1                   OBCTL_BOR_EF_TH(1)                    /*!< BOR eflash threshold value 1 */
#define OB_BOR_EF_TH_VALUE2                   OBCTL_BOR_EF_TH(2)                    /*!< BOR eflash threshold value 2 */
#define OB_BOR_EF_TH_VALUE3                   OBCTL_BOR_EF_TH(3)                    /*!< BOR eflash threshold value 3 */
#define OB_BOR_EF_TH_VALUE4                   OBCTL_BOR_EF_TH(4)                    /*!< BOR eflash threshold value 4 */
#define OB_BOR_EF_TH_VALUE5                   OBCTL_BOR_EF_TH(5)                    /*!< BOR eflash threshold value 5 */
#define OB_BOR_EF_TH_VALUE6                   OBCTL_BOR_EF_TH(6)                    /*!< BOR eflash threshold value 6 */
#define OB_BOR_EF_TH_VALUE7                   OBCTL_BOR_EF_TH(7)                    /*!< BOR eflash threshold value 7 */

/* option byte  initialize value */
#define OBCTL_SRAM_RST(regval)               (BIT(24) & ((uint32_t)(regval) << 24U))
#define OB_SRAMINI_ENABLE                    OBCTL_SRAM_RST(0)                    /*!< Initialize SRAM after power reset */
#define OB_SRAMINI_DISABLE                   OBCTL_SRAM_RST(1)                    /*!< Do not initialize SRAM after power reset */

/* option byte icache ecc function value */
#define OBCTL_ICACHE_ECCEN(regval)            (BIT(25) & ((uint32_t)(regval) << 25U))
#define OB_ICACHEECC_DISABLE                  OBCTL_ICACHE_ECCEN(0)                 /*!< icache ecc function disable */
#define OB_ICACHEECC_ENABLE                   OBCTL_ICACHE_ECCEN(1)                 /*!< icache ecc function enable */

/* option byte dcache ecc function value */
#define OBCTL_DCACHE_ECCEN(regval)            (BIT(26) & ((uint32_t)(regval) << 26U))
#define OB_DCACHEECC_DISABLE                  OBCTL_DCACHE_ECCEN(0)                 /*!< dcache ecc function disable */
#define OB_DCACHEECC_ENABLE                   OBCTL_DCACHE_ECCEN(1)                 /*!< dcache ecc function enable */

/* write protection area definition */
#define WP_AREA0                              ((uint32_t)0x00000000U)               /*!< the write protection area0 */
#define WP_AREA1                              ((uint32_t)0x00000001U)               /*!< the write protection area1 */
#define WP_AREA2                              ((uint32_t)0x00000002U)               /*!< the write protection area2 */
#define WP_AREA3                              ((uint32_t)0x00000003U)               /*!< the write protection area3 */

/* option byte SCR data block write enable */
#define SCR_WRITABLE_BLOCK_0                  BIT(0)                                /*!< SCR write enable of data block 0  */
#define SCR_WRITABLE_BLOCK_1                  BIT(1)                                /*!< SCR write enable of data block 1  */
#define SCR_WRITABLE_BLOCK_2                  BIT(2)                                /*!< SCR write enable of data block 2  */
#define SCR_WRITABLE_BLOCK_3                  BIT(3)                                /*!< SCR write enable of data block 3  */
#define SCR_WRITABLE_BLOCK_4                  BIT(4)                                /*!< SCR write enable of data block 4  */
#define SCR_WRITABLE_BLOCK_5                  BIT(5)                                /*!< SCR write enable of data block 5  */
#define SCR_WRITABLE_BLOCK_6                  BIT(6)                                /*!< SCR write enable of data block 6  */
#define SCR_WRITABLE_BLOCK_7                  BIT(7)                                /*!< SCR write enable of data block 7  */
#define SCR_WRITABLE_BLOCK_8                  BIT(8)                                /*!< SCR write enable of data block 8  */
#define SCR_WRITABLE_BLOCK_9                  BIT(9)                                /*!< SCR write enable of data block 9  */
#define SCR_WRITABLE_BLOCK_10                 BIT(10)                               /*!< SCR write enable of data block 10 */
#define SCR_WRITABLE_BLOCK_11                 BIT(11)                               /*!< SCR write enable of data block 11 */
#define SCR_WRITABLE_BLOCK_12                 BIT(12)                               /*!< SCR write enable of data block 12 */
#define SCR_WRITABLE_BLOCK_13                 BIT(13)                               /*!< SCR write enable of data block 13 */
#define SCR_WRITABLE_BLOCK_14                 BIT(14)                               /*!< SCR write enable of data block 14 */
#define SCR_WRITABLE_BLOCK_15                 BIT(15)                               /*!< SCR write enable of data block 15 */
#define SCR_WRITABLE_BLOCK_ALL                BITS(0,15)                            /*!< SCR write enable of ALL data blocks */

/* option byte OTPDATA1 block write enable */
#define OTPDATA1_WRITABLE_BLOCK_0             BIT(0)                                /*!< OTPDATA1 write enable of block 0  */
#define OTPDATA1_WRITABLE_BLOCK_1             BIT(1)                                /*!< OTPDATA1 write enable of block 1  */
#define OTPDATA1_WRITABLE_BLOCK_2             BIT(2)                                /*!< OTPDATA1 write enable of block 2  */
#define OTPDATA1_WRITABLE_BLOCK_3             BIT(3)                                /*!< OTPDATA1 write enable of block 3  */
#define OTPDATA1_WRITABLE_BLOCK_4             BIT(4)                                /*!< OTPDATA1 write enable of block 4  */
#define OTPDATA1_WRITABLE_BLOCK_5             BIT(5)                                /*!< OTPDATA1 write enable of block 5  */
#define OTPDATA1_WRITABLE_BLOCK_6             BIT(6)                                /*!< OTPDATA1 write enable of block 6  */
#define OTPDATA1_WRITABLE_BLOCK_7             BIT(7)                                /*!< OTPDATA1 write enable of block 7  */
#define OTPDATA1_WRITABLE_BLOCK_8             BIT(8)                                /*!< OTPDATA1 write enable of block 8  */
#define OTPDATA1_WRITABLE_BLOCK_9             BIT(9)                                /*!< OTPDATA1 write enable of block 9  */
#define OTPDATA1_WRITABLE_BLOCK_10            BIT(10)                               /*!< OTPDATA1 write enable of block 10 */
#define OTPDATA1_WRITABLE_BLOCK_11            BIT(11)                               /*!< OTPDATA1 write enable of block 11 */
#define OTPDATA1_WRITABLE_BLOCK_12            BIT(12)                               /*!< OTPDATA1 write enable of block 12 */
#define OTPDATA1_WRITABLE_BLOCK_13            BIT(13)                               /*!< OTPDATA1 write enable of block 13 */
#define OTPDATA1_WRITABLE_BLOCK_14            BIT(14)                               /*!< OTPDATA1 write enable of block 14 */
#define OTPDATA1_WRITABLE_BLOCK_15            BIT(15)                               /*!< OTPDATA1 write enable of block 15 */
#define OTPDATA1_WRITABLE_BLOCK_16            BIT(16)                               /*!< OTPDATA1 write enable of block 16 */
#define OTPDATA1_WRITABLE_BLOCK_17            BIT(17)                               /*!< OTPDATA1 write enable of block 17 */
#define OTPDATA1_WRITABLE_BLOCK_18            BIT(18)                               /*!< OTPDATA1 write enable of block 18 */
#define OTPDATA1_WRITABLE_BLOCK_19            BIT(19)                               /*!< OTPDATA1 write enable of block 19 */
#define OTPDATA1_WRITABLE_BLOCK_20            BIT(20)                               /*!< OTPDATA1 write enable of block 20 */
#define OTPDATA1_WRITABLE_BLOCK_21            BIT(21)                               /*!< OTPDATA1 write enable of block 21 */
#define OTPDATA1_WRITABLE_BLOCK_22            BIT(22)                               /*!< OTPDATA1 write enable of block 22 */
#define OTPDATA1_WRITABLE_BLOCK_23            BIT(23)                               /*!< OTPDATA1 write enable of block 23 */
#define OTPDATA1_WRITABLE_BLOCK_24            BIT(24)                               /*!< OTPDATA1 write enable of block 24 */
#define OTPDATA1_WRITABLE_BLOCK_25            BIT(25)                               /*!< OTPDATA1 write enable of block 25 */
#define OTPDATA1_WRITABLE_BLOCK_26            BIT(26)                               /*!< OTPDATA1 write enable of block 26 */
#define OTPDATA1_WRITABLE_BLOCK_27            BIT(27)                               /*!< OTPDATA1 write enable of block 27 */
#define OTPDATA1_WRITABLE_BLOCK_28            BIT(28)                               /*!< OTPDATA1 write enable of block 28 */
#define OTPDATA1_WRITABLE_BLOCK_29            BIT(29)                               /*!< OTPDATA1 write enable of block 29 */
#define OTPDATA1_WRITABLE_BLOCK_30            BIT(30)                               /*!< OTPDATA1 write enable of block 30 */
#define OTPDATA1_WRITABLE_BLOCK_31            BIT(31)                               /*!< OTPDATA1 write enable of block 31 */
#define OTPDATA1_WRITABLE_BLOCK_32            BIT(0)                                /*!< OTPDATA1 write enable of block 32 */
#define OTPDATA1_WRITABLE_BLOCK_33            BIT(1)                                /*!< OTPDATA1 write enable of block 33 */
#define OTPDATA1_WRITABLE_BLOCK_34            BIT(2)                                /*!< OTPDATA1 write enable of block 34 */
#define OTPDATA1_WRITABLE_BLOCK_35            BIT(3)                                /*!< OTPDATA1 write enable of block 35 */
#define OTPDATA1_WRITABLE_BLOCK_36            BIT(4)                                /*!< OTPDATA1 write enable of block 36 */
#define OTPDATA1_WRITABLE_BLOCK_37            BIT(5)                                /*!< OTPDATA1 write enable of block 37 */
#define OTPDATA1_WRITABLE_BLOCK_38            BIT(6)                                /*!< OTPDATA1 write enable of block 38 */
#define OTPDATA1_WRITABLE_BLOCK_39            BIT(7)                                /*!< OTPDATA1 write enable of block 39 */
#define OTPDATA1_WRITABLE_BLOCK_40            BIT(8)                                /*!< OTPDATA1 write enable of block 40 */
#define OTPDATA1_WRITABLE_BLOCK_41            BIT(9)                                /*!< OTPDATA1 write enable of block 41 */
#define OTPDATA1_WRITABLE_BLOCK_42            BIT(10)                               /*!< OTPDATA1 write enable of block 42 */
#define OTPDATA1_WRITABLE_BLOCK_43            BIT(11)                               /*!< OTPDATA1 write enable of block 43 */
#define OTPDATA1_WRITABLE_BLOCK_44            BIT(12)                               /*!< OTPDATA1 write enable of block 44 */
#define OTPDATA1_WRITABLE_BLOCK_45            BIT(13)                               /*!< OTPDATA1 write enable of block 45 */
#define OTPDATA1_WRITABLE_BLOCK_46            BIT(14)                               /*!< OTPDATA1 write enable of block 46 */
#define OTPDATA1_WRITABLE_BLOCK_47            BIT(15)                               /*!< OTPDATA1 write enable of block 47 */
#define OTPDATA1_WRITABLE_BLOCK_48            BIT(16)                               /*!< OTPDATA1 write enable of block 48 */
#define OTPDATA1_WRITABLE_BLOCK_49            BIT(17)                               /*!< OTPDATA1 write enable of block 49 */
#define OTPDATA1_WRITABLE_BLOCK_50            BIT(18)                               /*!< OTPDATA1 write enable of block 50 */
#define OTPDATA1_WRITABLE_BLOCK_51            BIT(19)                               /*!< OTPDATA1 write enable of block 51 */
#define OTPDATA1_WRITABLE_BLOCK_52            BIT(20)                               /*!< OTPDATA1 write enable of block 52 */
#define OTPDATA1_WRITABLE_BLOCK_53            BIT(21)                               /*!< OTPDATA1 write enable of block 53 */
#define OTPDATA1_WRITABLE_BLOCK_54            BIT(22)                               /*!< OTPDATA1 write enable of block 54 */
#define OTPDATA1_WRITABLE_BLOCK_55            BIT(23)                               /*!< OTPDATA1 write enable of block 55 */
#define OTPDATA1_WRITABLE_BLOCK_56            BIT(24)                               /*!< OTPDATA1 write enable of block 56 */
#define OTPDATA1_WRITABLE_BLOCK_57            BIT(25)                               /*!< OTPDATA1 write enable of block 57 */
#define OTPDATA1_WRITABLE_BLOCK_58            BIT(26)                               /*!< OTPDATA1 write enable of block 58 */
#define OTPDATA1_WRITABLE_BLOCK_59            BIT(27)                               /*!< OTPDATA1 write enable of block 59 */
#define OTPDATA1_WRITABLE_BLOCK_60            BIT(28)                               /*!< OTPDATA1 write enable of block 60 */
#define OTPDATA1_WRITABLE_BLOCK_61            BIT(29)                               /*!< OTPDATA1 write enable of block 61 */
#define OTPDATA1_WRITABLE_BLOCK_62            BIT(30)                               /*!< OTPDATA1 write enable of block 62 */
#define OTPDATA1_WRITABLE_BLOCK_63            BIT(31)                               /*!< OTPDATA1 write enable of block 63 */

/* option byte OTPDATA2 block write enable */
#define OTPDATA2_WRITABLE_BLOCK_0             BIT(0)                                /*!< OTPDATA2 write enable of block 0  */
#define OTPDATA2_WRITABLE_BLOCK_1             BIT(1)                                /*!< OTPDATA2 write enable of block 1  */
#define OTPDATA2_WRITABLE_BLOCK_2             BIT(2)                                /*!< OTPDATA2 write enable of block 2  */
#define OTPDATA2_WRITABLE_BLOCK_3             BIT(3)                                /*!< OTPDATA2 write enable of block 3  */
#define OTPDATA2_WRITABLE_BLOCK_4             BIT(4)                                /*!< OTPDATA2 write enable of block 4  */
#define OTPDATA2_WRITABLE_BLOCK_5             BIT(5)                                /*!< OTPDATA2 write enable of block 5  */
#define OTPDATA2_WRITABLE_BLOCK_6             BIT(6)                                /*!< OTPDATA2 write enable of block 6  */
#define OTPDATA2_WRITABLE_BLOCK_7             BIT(7)                                /*!< OTPDATA2 write enable of block 7  */
#define OTPDATA2_WRITABLE_BLOCK_8             BIT(8)                                /*!< OTPDATA2 write enable of block 8  */
#define OTPDATA2_WRITABLE_BLOCK_9             BIT(9)                                /*!< OTPDATA2 write enable of block 9  */
#define OTPDATA2_WRITABLE_BLOCK_10            BIT(10)                               /*!< OTPDATA2 write enable of block 10 */
#define OTPDATA2_WRITABLE_BLOCK_11            BIT(11)                               /*!< OTPDATA2 write enable of block 11 */
#define OTPDATA2_WRITABLE_BLOCK_12            BIT(12)                               /*!< OTPDATA2 write enable of block 12 */
#define OTPDATA2_WRITABLE_BLOCK_13            BIT(13)                               /*!< OTPDATA2 write enable of block 13 */
#define OTPDATA2_WRITABLE_BLOCK_14            BIT(14)                               /*!< OTPDATA2 write enable of block 14 */
#define OTPDATA2_WRITABLE_BLOCK_15            BIT(15)                               /*!< OTPDATA2 write enable of block 15 */
#define OTPDATA2_WRITABLE_BLOCK_16            BIT(16)                               /*!< OTPDATA2 write enable of block 16 */
#define OTPDATA2_WRITABLE_BLOCK_17            BIT(17)                               /*!< OTPDATA2 write enable of block 17 */
#define OTPDATA2_WRITABLE_BLOCK_18            BIT(18)                               /*!< OTPDATA2 write enable of block 18 */
#define OTPDATA2_WRITABLE_BLOCK_19            BIT(19)                               /*!< OTPDATA2 write enable of block 19 */
#define OTPDATA2_WRITABLE_BLOCK_20            BIT(20)                               /*!< OTPDATA2 write enable of block 20 */
#define OTPDATA2_WRITABLE_BLOCK_21            BIT(21)                               /*!< OTPDATA2 write enable of block 21 */
#define OTPDATA2_WRITABLE_BLOCK_22            BIT(22)                               /*!< OTPDATA2 write enable of block 22 */
#define OTPDATA2_WRITABLE_BLOCK_23            BIT(23)                               /*!< OTPDATA2 write enable of block 23 */
#define OTPDATA2_WRITABLE_BLOCK_24            BIT(24)                               /*!< OTPDATA2 write enable of block 24 */
#define OTPDATA2_WRITABLE_BLOCK_25            BIT(25)                               /*!< OTPDATA2 write enable of block 25 */
#define OTPDATA2_WRITABLE_BLOCK_26            BIT(26)                               /*!< OTPDATA2 write enable of block 26 */
#define OTPDATA2_WRITABLE_BLOCK_27            BIT(27)                               /*!< OTPDATA2 write enable of block 27 */
#define OTPDATA2_WRITABLE_BLOCK_28            BIT(28)                               /*!< OTPDATA2 write enable of block 28 */
#define OTPDATA2_WRITABLE_BLOCK_29            BIT(29)                               /*!< OTPDATA2 write enable of block 29 */
#define OTPDATA2_WRITABLE_BLOCK_30            BIT(30)                               /*!< OTPDATA2 write enable of block 30 */
#define OTPDATA2_WRITABLE_BLOCK_31            BIT(31)                               /*!< OTPDATA2 write enable of block 31 */
#define OTPDATA2_WRITABLE_BLOCK_32            BIT(0)                                /*!< OTPDATA2 write enable of block 32 */
#define OTPDATA2_WRITABLE_BLOCK_33            BIT(1)                                /*!< OTPDATA2 write enable of block 33 */
#define OTPDATA2_WRITABLE_BLOCK_34            BIT(2)                                /*!< OTPDATA2 write enable of block 34 */
#define OTPDATA2_WRITABLE_BLOCK_35            BIT(3)                                /*!< OTPDATA2 write enable of block 35 */
#define OTPDATA2_WRITABLE_BLOCK_36            BIT(4)                                /*!< OTPDATA2 write enable of block 36 */
#define OTPDATA2_WRITABLE_BLOCK_37            BIT(5)                                /*!< OTPDATA2 write enable of block 37 */
#define OTPDATA2_WRITABLE_BLOCK_38            BIT(6)                                /*!< OTPDATA2 write enable of block 38 */
#define OTPDATA2_WRITABLE_BLOCK_39            BIT(7)                                /*!< OTPDATA2 write enable of block 39 */
#define OTPDATA2_WRITABLE_BLOCK_40            BIT(8)                                /*!< OTPDATA2 write enable of block 40 */
#define OTPDATA2_WRITABLE_BLOCK_41            BIT(9)                                /*!< OTPDATA2 write enable of block 41 */
#define OTPDATA2_WRITABLE_BLOCK_42            BIT(10)                               /*!< OTPDATA2 write enable of block 42 */
#define OTPDATA2_WRITABLE_BLOCK_43            BIT(11)                               /*!< OTPDATA2 write enable of block 43 */
#define OTPDATA2_WRITABLE_BLOCK_44            BIT(12)                               /*!< OTPDATA2 write enable of block 44 */
#define OTPDATA2_WRITABLE_BLOCK_45            BIT(13)                               /*!< OTPDATA2 write enable of block 45 */
#define OTPDATA2_WRITABLE_BLOCK_46            BIT(14)                               /*!< OTPDATA2 write enable of block 46 */
#define OTPDATA2_WRITABLE_BLOCK_47            BIT(15)                               /*!< OTPDATA2 write enable of block 47 */
#define OTPDATA2_WRITABLE_BLOCK_48            BIT(16)                               /*!< OTPDATA2 write enable of block 48 */
#define OTPDATA2_WRITABLE_BLOCK_49            BIT(17)                               /*!< OTPDATA2 write enable of block 49 */
#define OTPDATA2_WRITABLE_BLOCK_50            BIT(18)                               /*!< OTPDATA2 write enable of block 50 */
#define OTPDATA2_WRITABLE_BLOCK_51            BIT(19)                               /*!< OTPDATA2 write enable of block 51 */
#define OTPDATA2_WRITABLE_BLOCK_52            BIT(20)                               /*!< OTPDATA2 write enable of block 52 */
#define OTPDATA2_WRITABLE_BLOCK_53            BIT(21)                               /*!< OTPDATA2 write enable of block 53 */
#define OTPDATA2_WRITABLE_BLOCK_54            BIT(22)                               /*!< OTPDATA2 write enable of block 54 */
#define OTPDATA2_WRITABLE_BLOCK_55            BIT(23)                               /*!< OTPDATA2 write enable of block 55 */
#define OTPDATA2_WRITABLE_BLOCK_56            BIT(24)                               /*!< OTPDATA2 write enable of block 56 */
#define OTPDATA2_WRITABLE_BLOCK_57            BIT(25)                               /*!< OTPDATA2 write enable of block 57 */
#define OTPDATA2_WRITABLE_BLOCK_58            BIT(26)                               /*!< OTPDATA2 write enable of block 58 */
#define OTPDATA2_WRITABLE_BLOCK_59            BIT(27)                               /*!< OTPDATA2 write enable of block 59 */
#define OTPDATA2_WRITABLE_BLOCK_60            BIT(28)                               /*!< OTPDATA2 write enable of block 60 */
#define OTPDATA2_WRITABLE_BLOCK_61            BIT(29)                               /*!< OTPDATA2 write enable of block 61 */
#define OTPDATA2_WRITABLE_BLOCK_62            BIT(30)                               /*!< OTPDATA2 write enable of block 62 */
#define OTPDATA2_WRITABLE_BLOCK_63            BIT(31)                               /*!< OTPDATA2 write enable of block 63 */

/* OTPDATA2 block read enable */
#define OTPDATA2_READABLE_BLOCK_0             BIT(0)                                /*!< OTPDATA2 read enable of block 0  */
#define OTPDATA2_READABLE_BLOCK_1             BIT(1)                                /*!< OTPDATA2 read enable of block 1  */
#define OTPDATA2_READABLE_BLOCK_2             BIT(2)                                /*!< OTPDATA2 read enable of block 2  */
#define OTPDATA2_READABLE_BLOCK_3             BIT(3)                                /*!< OTPDATA2 read enable of block 3  */
#define OTPDATA2_READABLE_BLOCK_4             BIT(4)                                /*!< OTPDATA2 read enable of block 4  */
#define OTPDATA2_READABLE_BLOCK_5             BIT(5)                                /*!< OTPDATA2 read enable of block 5  */
#define OTPDATA2_READABLE_BLOCK_6             BIT(6)                                /*!< OTPDATA2 read enable of block 6  */
#define OTPDATA2_READABLE_BLOCK_7             BIT(7)                                /*!< OTPDATA2 read enable of block 7  */
#define OTPDATA2_READABLE_BLOCK_8             BIT(8)                                /*!< OTPDATA2 read enable of block 8  */
#define OTPDATA2_READABLE_BLOCK_9             BIT(9)                                /*!< OTPDATA2 read enable of block 9  */
#define OTPDATA2_READABLE_BLOCK_10            BIT(10)                               /*!< OTPDATA2 read enable of block 10 */
#define OTPDATA2_READABLE_BLOCK_11            BIT(11)                               /*!< OTPDATA2 read enable of block 11 */
#define OTPDATA2_READABLE_BLOCK_12            BIT(12)                               /*!< OTPDATA2 read enable of block 12 */
#define OTPDATA2_READABLE_BLOCK_13            BIT(13)                               /*!< OTPDATA2 read enable of block 13 */
#define OTPDATA2_READABLE_BLOCK_14            BIT(14)                               /*!< OTPDATA2 read enable of block 14 */
#define OTPDATA2_READABLE_BLOCK_15            BIT(15)                               /*!< OTPDATA2 read enable of block 15 */
#define OTPDATA2_READABLE_BLOCK_16            BIT(16)                               /*!< OTPDATA2 read enable of block 16 */
#define OTPDATA2_READABLE_BLOCK_17            BIT(17)                               /*!< OTPDATA2 read enable of block 17 */
#define OTPDATA2_READABLE_BLOCK_18            BIT(18)                               /*!< OTPDATA2 read enable of block 18 */
#define OTPDATA2_READABLE_BLOCK_19            BIT(19)                               /*!< OTPDATA2 read enable of block 19 */
#define OTPDATA2_READABLE_BLOCK_20            BIT(20)                               /*!< OTPDATA2 read enable of block 20 */
#define OTPDATA2_READABLE_BLOCK_21            BIT(21)                               /*!< OTPDATA2 read enable of block 21 */
#define OTPDATA2_READABLE_BLOCK_22            BIT(22)                               /*!< OTPDATA2 read enable of block 22 */
#define OTPDATA2_READABLE_BLOCK_23            BIT(23)                               /*!< OTPDATA2 read enable of block 23 */
#define OTPDATA2_READABLE_BLOCK_24            BIT(24)                               /*!< OTPDATA2 read enable of block 24 */
#define OTPDATA2_READABLE_BLOCK_25            BIT(25)                               /*!< OTPDATA2 read enable of block 25 */
#define OTPDATA2_READABLE_BLOCK_26            BIT(26)                               /*!< OTPDATA2 read enable of block 26 */
#define OTPDATA2_READABLE_BLOCK_27            BIT(27)                               /*!< OTPDATA2 read enable of block 27 */
#define OTPDATA2_READABLE_BLOCK_28            BIT(28)                               /*!< OTPDATA2 read enable of block 28 */
#define OTPDATA2_READABLE_BLOCK_29            BIT(29)                               /*!< OTPDATA2 read enable of block 29 */
#define OTPDATA2_READABLE_BLOCK_30            BIT(30)                               /*!< OTPDATA2 read enable of block 30 */
#define OTPDATA2_READABLE_BLOCK_31            BIT(31)                               /*!< OTPDATA2 read enable of block 31 */
#define OTPDATA2_READABLE_BLOCK_32            BIT(0)                                /*!< OTPDATA2 read enable of block 32 */
#define OTPDATA2_READABLE_BLOCK_33            BIT(1)                                /*!< OTPDATA2 read enable of block 33 */
#define OTPDATA2_READABLE_BLOCK_34            BIT(2)                                /*!< OTPDATA2 read enable of block 34 */
#define OTPDATA2_READABLE_BLOCK_35            BIT(3)                                /*!< OTPDATA2 read enable of block 35 */
#define OTPDATA2_READABLE_BLOCK_36            BIT(4)                                /*!< OTPDATA2 read enable of block 36 */
#define OTPDATA2_READABLE_BLOCK_37            BIT(5)                                /*!< OTPDATA2 read enable of block 37 */
#define OTPDATA2_READABLE_BLOCK_38            BIT(6)                                /*!< OTPDATA2 read enable of block 38 */
#define OTPDATA2_READABLE_BLOCK_39            BIT(7)                                /*!< OTPDATA2 read enable of block 39 */
#define OTPDATA2_READABLE_BLOCK_40            BIT(8)                                /*!< OTPDATA2 read enable of block 40 */
#define OTPDATA2_READABLE_BLOCK_41            BIT(9)                                /*!< OTPDATA2 read enable of block 41 */
#define OTPDATA2_READABLE_BLOCK_42            BIT(10)                               /*!< OTPDATA2 read enable of block 42 */
#define OTPDATA2_READABLE_BLOCK_43            BIT(11)                               /*!< OTPDATA2 read enable of block 43 */
#define OTPDATA2_READABLE_BLOCK_44            BIT(12)                               /*!< OTPDATA2 read enable of block 44 */
#define OTPDATA2_READABLE_BLOCK_45            BIT(13)                               /*!< OTPDATA2 read enable of block 45 */
#define OTPDATA2_READABLE_BLOCK_46            BIT(14)                               /*!< OTPDATA2 read enable of block 46 */
#define OTPDATA2_READABLE_BLOCK_47            BIT(15)                               /*!< OTPDATA2 read enable of block 47 */
#define OTPDATA2_READABLE_BLOCK_48            BIT(16)                               /*!< OTPDATA2 read enable of block 48 */
#define OTPDATA2_READABLE_BLOCK_49            BIT(17)                               /*!< OTPDATA2 read enable of block 49 */
#define OTPDATA2_READABLE_BLOCK_50            BIT(18)                               /*!< OTPDATA2 read enable of block 50 */
#define OTPDATA2_READABLE_BLOCK_51            BIT(19)                               /*!< OTPDATA2 read enable of block 51 */
#define OTPDATA2_READABLE_BLOCK_52            BIT(20)                               /*!< OTPDATA2 read enable of block 52 */
#define OTPDATA2_READABLE_BLOCK_53            BIT(21)                               /*!< OTPDATA2 read enable of block 53 */
#define OTPDATA2_READABLE_BLOCK_54            BIT(22)                               /*!< OTPDATA2 read enable of block 54 */
#define OTPDATA2_READABLE_BLOCK_55            BIT(23)                               /*!< OTPDATA2 read enable of block 55 */
#define OTPDATA2_READABLE_BLOCK_56            BIT(24)                               /*!< OTPDATA2 read enable of block 56 */
#define OTPDATA2_READABLE_BLOCK_57            BIT(25)                               /*!< OTPDATA2 read enable of block 57 */
#define OTPDATA2_READABLE_BLOCK_58            BIT(26)                               /*!< OTPDATA2 read enable of block 58 */
#define OTPDATA2_READABLE_BLOCK_59            BIT(27)                               /*!< OTPDATA2 read enable of block 59 */
#define OTPDATA2_READABLE_BLOCK_60            BIT(28)                               /*!< OTPDATA2 read enable of block 60 */
#define OTPDATA2_READABLE_BLOCK_61            BIT(29)                               /*!< OTPDATA2 read enable of block 61 */
#define OTPDATA2_READABLE_BLOCK_62            BIT(30)                               /*!< OTPDATA2 read enable of block 62 */
#define OTPDATA2_READABLE_BLOCK_63            BIT(31)                               /*!< OTPDATA2 read enable of block 63 */

/* OTP address */
#define OTP_SCR_CTL_ADDRESS                   ((uint32_t)0x1FFF6800U)               /*!< OTP_SCRCTL address */
#define OTP_DEBUG_PASSWORD_ADDRESS            ((uint32_t)0x1FFF6810U)               /*!< OTP_DEBUG_PASSWORD address */
#define OTP_DBG_CTL_ADDRESS                   ((uint32_t)0x1FFF6820U)               /*!< OTP_DBG_CTL address */
#define OTP_AES_KEY0_ADDRESS                  ((uint32_t)0x1FFF6830U)               /*!< OTP_AES_KEY0 address */
#define OTP_AES_KEY1_ADDRESS                  ((uint32_t)0x1FFF6850U)               /*!< OTP_AES_KEY1 address */
#define OTP_AES_KEY2_ADDRESS                  ((uint32_t)0x1FFF6870U)               /*!< OTP_AES_KEY2 address */
#define OTP_AES_KEY3_ADDRESS                  ((uint32_t)0x1FFF6890U)               /*!< OTP_AES_KEY3 address */
#define OTP_DATA_BASE_ADDRESS                 ((uint32_t)0x1FFF68B0U)               /*!< OTP user data area base address */
#define OTP_DATA_END_ADDRESS                  ((uint32_t)0x1FFF77FFU)               /*!< OTP user data area end address */

/* OTP_SCR_CTL */
#define BOOT_LOCK_ENABLE                      ((uint32_t)0x0U)                      /*!< boot from main only */
#define BOOT_LOCK_DISABLE                     ((uint32_t)0x1U)                      /*!< boot according to boot_pin or option bytes */
#define OTP_SCR_CNT_OFFSET                    ((uint32_t)0x3U)                      /*!< bit offset of OTP_SCR_CNT in OTP_SCR_CTL*/
#define OTP_SCR_CNT_MASK                      BITS(3,7)                             /*!< bit mask of OTP_SCR_CNT in OTP_SCR_CTL*/
#define OTP_SCR_CTL_LK(regval)                (BITS(16,31) & ((uint32_t)(regval) << 16U))
#define SCR_CTL_LK_ENABLE                     OTP_SCR_CTL_LK(0xA55AU)               /*!< lock OTP_SCR_CTL */
#define SCR_CTL_LK_DISABLE                    OTP_SCR_CTL_LK(0xFFFFU)               /*!< unlock OTP_SCR_CTL */

/* OTP_DBG_CTL */
#define JTAG_DEBUG                            ((uint32_t)0x0U)                      /*!< only JTAG interface */
#define SWD_JTAG_DEBUG                        ((uint32_t)0x1U)                      /*!< select SWD or JTAG interface */
#define NDBG(regval)                          (BITS(1,2) & ((uint32_t)(regval) << 1U))
#define NO_DEBUG                              NDBG(0)                               /*!< debug disable */
#define SECURE_DEBUG                          NDBG(2)                               /*!< secure debug mode */
#define NORMAL_DEBUG                          NDBG(3)                               /*!< normal debug mode */
#define OTP_DBG_CTL_LK(regval)                (BITS(16,31) & ((uint32_t)(regval) << 16U))
#define DBG_CTL_LK_ENABLE                     OTP_DBG_CTL_LK(0x3CC3U)               /*!< lock OTP_DBG_CTL and OTP_DEBUG_PASSWORD */
#define DBG_CTL_LK_DISABLE                    OTP_DBG_CTL_LK(0xFFFFU)               /*!< unlock OTP_DBG_CTL and OTP_DEBUG_PASSWORD */

/* fault injection bit */
#define ECCERR_INJ_DATA(regval)               (BITS(24,25) & ((uint32_t)(regval) << 24U))
#define FAULT_INJECTION_NONE                  ECCERR_INJ_DATA(0)                    /*!< no inject fault */
#define FAULT_INJECTION_BIT0                  ECCERR_INJ_DATA(1)                    /*!< inject fault on bit0 */
#define FAULT_INJECTION_BIT1                  ECCERR_INJ_DATA(2)                    /*!< inject fault on bit1 */
#define FAULT_INJECTION_BOTH                  ECCERR_INJ_DATA(3)                    /*!< inject fault on bit0/bit1 */

/* define the FMC bit position and its register index offset */
#define FMC_REGIDX_BIT(regidx, bitpos)  (((uint32_t)(regidx) << 6U) | (uint32_t)(bitpos))
#define FMC_REG_VAL(offset)             (REG32(FMC + (((uint32_t)(offset) & 0x0000FFFFU) >> 6)))
#define FMC_BIT_POS(val)                ((uint32_t)(val) & 0x0000001FU)
#define FMC_REGIDX_BIT2(regidx, bitpos, regidx2, bitpos2)   (((uint32_t)(regidx2) << 22U) | (uint32_t)((bitpos2) << 16U)\
                                                             | (((uint32_t)(regidx) << 6U) | (uint32_t)(bitpos)))
#define FMC_REG_VAL2(offset)            (REG32(FMC + ((uint32_t)(offset) >> 22U)))
#define FMC_BIT_POS2(val)               (((uint32_t)(val) & 0x001F0000U) >> 16U)

/* register offset */
#define FMC_STAT_REG_OFFSET             ((uint32_t)0x0000000CU)                     /*!< STAT register offset */
#define FMC_ECCCS_REG_OFFSET            ((uint32_t)0x00000060U)                     /*!< ECCCS register offset */
#define FMC_CTL_REG_OFFSET              ((uint32_t)0x00000010U)                     /*!< CTL register offset */

/* FMC flags */
typedef enum {
    /* flags in STAT register */
    FMC_FLAG_BUSY = FMC_REGIDX_BIT(FMC_STAT_REG_OFFSET, 0U),                        /*!< flash busy flag */
    FMC_FLAG_PGSERR = FMC_REGIDX_BIT(FMC_STAT_REG_OFFSET, 1U),                      /*!< flash program sequence error flag */
    FMC_FLAG_PGERR = FMC_REGIDX_BIT(FMC_STAT_REG_OFFSET, 2U),                       /*!< flash program error flag */
    FMC_FLAG_PGAERR = FMC_REGIDX_BIT(FMC_STAT_REG_OFFSET, 3U),                      /*!< flash program alignment error flag */
    FMC_FLAG_WPERR = FMC_REGIDX_BIT(FMC_STAT_REG_OFFSET, 4U),                       /*!< flash erase/program protection error flag */
    FMC_FLAG_END = FMC_REGIDX_BIT(FMC_STAT_REG_OFFSET, 5U),                         /*!< flash end of operation flag */
    FMC_FLAG_OBERR = FMC_REGIDX_BIT(FMC_STAT_REG_OFFSET, 6U),                       /*!< flash option byte read error flag */
    FMC_FLAG_OFERR = FMC_REGIDX_BIT(FMC_STAT_REG_OFFSET, 8U),                       /*!< flash offset region error flag */

    /* flags in ECCCS register */
    FMC_FLAG_ECCCOR = FMC_REGIDX_BIT(FMC_ECCCS_REG_OFFSET, 0U),                      /*!< single bit ECC error flag */
    FMC_FLAG_ECCDET = FMC_REGIDX_BIT(FMC_ECCCS_REG_OFFSET, 1U),                      /*!< double bits ECC error flag */
} fmc_flag_enum;

/* FMC interrupt flags */
typedef enum {
    /* interrupt flags in STAT register */
    FMC_INT_FLAG_PGSERR = FMC_REGIDX_BIT2(FMC_CTL_REG_OFFSET, 10U, FMC_STAT_REG_OFFSET, 1U),                /*!< flash program sequence error interrupt flag */
    FMC_INT_FLAG_PGERR = FMC_REGIDX_BIT2(FMC_CTL_REG_OFFSET, 10U, FMC_STAT_REG_OFFSET, 2U),                 /*!< flash program error interrupt flag */
    FMC_INT_FLAG_PGAERR = FMC_REGIDX_BIT2(FMC_CTL_REG_OFFSET, 10U, FMC_STAT_REG_OFFSET, 3U),                /*!< flash program alignment error interrupt flag */
    FMC_INT_FLAG_WPERR = FMC_REGIDX_BIT2(FMC_CTL_REG_OFFSET, 10U, FMC_STAT_REG_OFFSET, 4U),                 /*!< flash erase/program protection error interrupt flag */
    FMC_INT_FLAG_END = FMC_REGIDX_BIT2(FMC_CTL_REG_OFFSET, 12U, FMC_STAT_REG_OFFSET, 5U),                   /*!< flash end of operation interrupt flag */
    FMC_INT_FLAG_OBERR = FMC_REGIDX_BIT2(FMC_CTL_REG_OFFSET, 13U, FMC_STAT_REG_OFFSET, 6U),                 /*!< flash option byte read error interrupt flag */
    FMC_INT_FLAG_OFERR = FMC_REGIDX_BIT2(FMC_CTL_REG_OFFSET, 15U, FMC_STAT_REG_OFFSET, 8U),                 /*!< flash offset region error interrupt flag */

    /* interrupt flags in ECCCS register */
    FMC_INT_FLAG_ECCCOR = FMC_REGIDX_BIT2(FMC_ECCCS_REG_OFFSET, 15U, FMC_ECCCS_REG_OFFSET, 0U),              /*!< single bit ECC error interrupt flag */
} fmc_interrupt_flag_enum;

/* FMC interrupt enable */
typedef enum {
    /* interrupt in CTL register */
    FMC_INT_ERR = FMC_REGIDX_BIT(FMC_CTL_REG_OFFSET, 10U),                          /*!< FMC error interrupt */
    FMC_INT_END = FMC_REGIDX_BIT(FMC_CTL_REG_OFFSET, 12U),                          /*!< FMC end of operation interrupt */
    FMC_INT_OBERR = FMC_REGIDX_BIT(FMC_CTL_REG_OFFSET, 13U),                        /*!< FMC option byte read error interrupt */
    FMC_INT_OFERR = FMC_REGIDX_BIT(FMC_CTL_REG_OFFSET, 15U),                        /*!< FMC offset region error interrupt */

    /* interrupt in ECCCS register */
    FMC_INT_ECCCORIE = FMC_REGIDX_BIT(FMC_ECCCS_REG_OFFSET, 15U),                      /*!< FMC single bit ECC error interrupt */
} fmc_interrupt_enum;

#define FMC_EPAGE_OFFSET                      ((uint32_t)16U)                       /*!< bit offset of FMC_WPx_WPx_EADDR/FMC_OFRG_OF_EPAGE */
#define OBCTL_USER_OFFSET                     ((uint32_t)8U)                        /*!< bit offset of USER offset in FMC_OBCTL register */
#define LOW_BLOCK                             ((uint32_t)0x5A5AU)                   /*!< low block selection */
#define HIGH_BLOCK                            ((uint32_t)0xA5A5U)                   /*!< high block selection */

#define FMC_SIZE                              REG16(0x1FFFF7E0)                                  /*!< flash size */
#define MAIN_FLASH_BASE_ADDRESS               ((uint32_t)0x08000000U)                            /*!< main flash base address */
#define MAIN_FLASH_END_ADDRESS                ((uint32_t)0x08000000U + (FMC_SIZE * 0x400U))      /*!< flash end address */
#define MAIN_FLASH_PAGE_SIZE                  ((uint32_t)0x00000800U)                            /*!< main flash page size */
#define FMC_TIMEOUT_COUNT                     ((uint32_t)0x00F00000U)                            /*!< FMC timeout count value */
#define INVLD_AREA_ADDRESS                    ((uint32_t)0x00000000U)                            /*!< the area address is invalid */
#define VLD_AREA_ADDRESS                      ((uint32_t)0x00000001U)                            /*!< the area address is valid */
#define INVLD_AREA_SIZE                       ((uint32_t)0x00000000U)                            /*!< the area size is invalid */
#define VLD_AREA_SIZE                         ((uint32_t)0x00000001U)                            /*!< the area size is valid */

/* parameter check definitions */
#ifdef FW_DEBUG_ERR_REPORT
/* check FMC page valid address: 2KB page-aligned and within flash range */
#define NOT_FMC_PAGE_VALID_ADDRESS(page_address)      (((page_address) >= MAIN_FLASH_END_ADDRESS) || ((page_address) < MAIN_FLASH_BASE_ADDRESS) || (0U != ((page_address) & (MAIN_FLASH_PAGE_SIZE - 1U))))
/* check FMC flash program address: 16-byte aligned and within flash range */
#define NOT_FMC_FLASH_VALID_ADDRESS(address)          (((address) >= MAIN_FLASH_END_ADDRESS) || ((address) < MAIN_FLASH_BASE_ADDRESS) || (0U != ((address) & 0x0000000FU)))
/* check FMC OTP user data program address: 16-byte aligned, address+12 within OTP user data area */
#define NOT_FMC_OTP_VALID_ADDRESS(address)            (((address) < OTP_DATA_BASE_ADDRESS) || (((address) + 12U) > OTP_DATA_END_ADDRESS) || (0U != ((address) & 0x0000000FU)))
#endif /* FW_DEBUG_ERR_REPORT */

/* function declarations */
/* FMC main memory programming functions */
/* unlock the main FMC operation */
void fmc_unlock(void);
/* lock the main FMC operation */
void fmc_lock(void);
/* set the wait state */
void fmc_wscnt_set(uint32_t wscnt);
/* enable pre-fetch */
void fmc_prefetch_enable(void);
/* disable pre-fetch */
void fmc_prefetch_disable(void);
/* flash enter power down mode when MCU enter sleep mode */
void fmc_slp_pd_mode_enable(void);
/* flash enter sleep mode when MCU enter sleep mode */
void fmc_slp_pd_mode_disable(void);
/* select SRAM ECC from option byte or register */
void fmc_sram_ecc_select(uint32_t select);
/* enable sram ECC */
void fmc_sram_ecc_enable(void);
/* disable sram ECC */
void fmc_sram_ecc_disable(void);
/* enable icache ECC */
void fmc_icache_ecc_enable(void);
/* disable icache ECC */
void fmc_icache_ecc_disable(void);
/* enable dcache ECC */
void fmc_dcache_ecc_enable(void);
/* disable dcache ECC */
void fmc_dcache_ecc_disable(void);
/* configure offset region */
void fmc_offset_region_config(uint32_t of_spage, uint32_t of_epage);
/* configure offset value */
void fmc_offset_value_config(uint32_t of_value);
/* set SCR block unreadable */
void scr_read_disable(uint32_t block);

/* FMC erase page */
fmc_state_enum fmc_page_erase(uint32_t page_address);
/* FMC erase whole chip */
fmc_state_enum fmc_mass_erase(void);
/* program a word at the corresponding address in main flash */
fmc_state_enum fmc_fourword_program(uint32_t address, uint64_t data_l, uint64_t data_h);
/* program a word at the corresponding address in OTP user data */
fmc_state_enum fmc_otp_fourword_program(uint32_t address, uint64_t data_l, uint64_t data_h);

/* FMC option bytes programming functions */
/* unlock the option bytes operation */
void ob_unlock(void);
/* lock the option bytes operation */
void ob_lock(void);

/* configure the option bytes security protection */
fmc_state_enum ob_security_protection_config(uint8_t ob_spc);
/* configure the option byte write protection area */
fmc_state_enum ob_write_protection_config(uint32_t wp_area, uint32_t wp_start, uint32_t wp_end);
/* get the value of FMC option bytes security protection level */
uint8_t ob_security_protection_level_get(void);
/* get page of write protection area */
uint32_t ob_write_protection_get(uint32_t wp_area, uint32_t *wp_area_start_addr, uint32_t *wp_area_end_addr);
/* program option bytes USER */
fmc_state_enum ob_user_write(uint32_t ob_user, uint32_t ob_user_mask);
/* get the value of option bytes USER */
uint32_t ob_user_get(void);
/* set SCR block unwriteable */
fmc_state_enum scr_write_disable(uint32_t block);
/* get the value of option bytes SCRWLK */
uint16_t ob_scrwlk_get(void);
/* set OTPDATA1 block unwriteable */
fmc_state_enum otpdata1_write_disable(uint32_t block, uint32_t reg);
/* get the value of option bytes OTPDATA1_WLK[31:0] */
uint32_t ob_otpdata1_low_wlk_get(void);
/* get the value of option bytes OTPDATA1_WLK[63:32] */
uint32_t ob_otpdata1_high_wlk_get(void);
/* set OTPDATA2 block unwriteable */
fmc_state_enum otpdata2_write_disable(uint32_t block, uint32_t reg);
/* get the value of option bytes OTPDATA2_WLK[31:0] */
uint32_t ob_otpdata2_low_wlk_get(void);
/* get the value of option bytes OTPDATA2_WLK[63:32] */
uint32_t ob_otpdata2_high_wlk_get(void);
/* set OTPDATA2 block unreadable */
void otpdata2_read_disable(uint32_t block, uint32_t reg);

/* config OTP_SCR_CTL in SEC OTP area */
fmc_state_enum fmc_otp_scr_ctl_config(uint32_t boot_lk, uint32_t scr_size, uint32_t ctl_lk);
/* config OTP_DEBUG_PASSWORD in SEC OTP area */
fmc_state_enum fmc_otp_debug_password_config(uint64_t password0, uint64_t password1);
/* config OTP_DEBUG_CTL in SEC OTP area */
fmc_state_enum fmc_otp_dbg_ctl_config(uint32_t interface, uint32_t mode, uint32_t ctl_lk);
/* config AES key in SEC OTP area */
fmc_state_enum fmc_otp_aes_key_config(uint64_t address, uint64_t key[]);

/* set fault injection bits */
void fmc_fault_inject_bits_config(uint32_t bits);
/* enable fault injection */
void fmc_fault_inject_enable(void);
/* disable fault injection */
void fmc_fault_inject_disable(void);
/* get the ecc error address */
uint32_t fmc_ecc_address_get(void);

/* FMC interrupts and flags management functions */
/* get FMC flag status */
FlagStatus fmc_flag_get(fmc_flag_enum flag);
/* clear the FMC flag */
void fmc_flag_clear(fmc_flag_enum flag);
/* enable FMC interrupt */
void fmc_interrupt_enable(fmc_interrupt_enum interrupt);
/* disable FMC interrupt */
void fmc_interrupt_disable(fmc_interrupt_enum interrupt);
/* get FMC interrupt flag */
FlagStatus fmc_interrupt_flag_get(fmc_interrupt_flag_enum int_flag);
/* clear FMC interrupt flag */
void fmc_interrupt_flag_clear(fmc_interrupt_flag_enum int_flag);
/* get flash power busy status */
FlagStatus fmc_power_busy_get(void);

#endif /* GD32E53X_FMC_H */
