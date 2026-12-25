/*!
    \file    gd32e53x_ospi.h
    \brief   definitions for the OSPI

    \version 2026-11-17, V1.0.0, firmware for GD32E53x
*/

/*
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

#ifndef GD32E53X_OSPI_H
#define GD32E53X_OSPI_H

#include "gd32e53x.h"

/* OSPI definitions */
#define OSPI                              OSPI_BASE                            /*!< OSPI base address */

/* registers definitions */
#define OSPI_CTL                          REG32((OSPI) + 0x00000000U)          /*!< OSPI control register */
#define OSPI_DCFG0                        REG32((OSPI) + 0x00000008U)          /*!< OSPI device configuration register */
#define OSPI_DCFG1                        REG32((OSPI) + 0x0000000CU)          /*!< OSPI device configuration register */
#define OSPI_DCFG2                        REG32((OSPI) + 0x00000010U)          /*!< OSPI device configuration register */
#define OSPI_DCFG3                        REG32((OSPI) + 0x00000014U)          /*!< OSPI device configuration register */
#define OSPI_STAT                         REG32((OSPI) + 0x00000020U)          /*!< OSPI status register */
#define OSPI_STATC                        REG32((OSPI) + 0x00000024U)          /*!< OSPI status clear register */
#define OSPI_DTLEN                        REG32((OSPI) + 0x00000040U)          /*!< OSPI data length register */
#define OSPI_ADDR                         REG32((OSPI) + 0x00000048U)          /*!< OSPI address register */
#define OSPI_DATA                         REG32((OSPI) + 0x00000050U)          /*!< OSPI data register */
#define OSPI_STATMK                       REG32((OSPI) + 0x00000080U)          /*!< OSPI status mask register */
#define OSPI_STATMATCH                    REG32((OSPI) + 0x00000088U)          /*!< OSPI status match register */
#define OSPI_INTERVAL                     REG32((OSPI) + 0x00000090U)          /*!< OSPI interval register */
#define OSPI_TCFG0                        REG32((OSPI) + 0x00000100U)          /*!< OSPI transfer configuration register 0 */
#define OSPI_TIMCFG0                      REG32((OSPI) + 0x00000108U)          /*!< OSPI timing configuration register 0 */
#define OSPI_INS0                         REG32((OSPI) + 0x00000110U)          /*!< OSPI instruction register 0 */
#define OSPI_ALTE0                        REG32((OSPI) + 0x00000120U)          /*!< OSPI alternate bytes register 0 */
#define OSPI_LPOUT                        REG32((OSPI) + 0x00000130U)          /*!< OSPI low-power timeout register */
#define OSPI_WPTCFG0                      REG32((OSPI) + 0x00000140U)          /*!< OSPI wrap transfer configuration register 0 */
#define OSPI_WPTIMCFG0                    REG32((OSPI) + 0x00000148U)          /*!< OSPI wrap timing configuration register 0 */
#define OSPI_WPINS0                       REG32((OSPI) + 0x00000150U)          /*!< OSPI wrap instruction register 0 */
#define OSPI_WPALTE0                      REG32((OSPI) + 0x00000160U)          /*!< OSPI wrap alternate bytes register 0 */
#define OSPI_WTCFG0                       REG32((OSPI) + 0x00000180U)          /*!< OSPI write transfer configuration register 0 */
#define OSPI_WTIMCFG0                     REG32((OSPI) + 0x00000188U)          /*!< OSPI write timing configuration register 0 */
#define OSPI_WINS0                        REG32((OSPI) + 0x00000190U)          /*!< OSPI write instruction register 0 */
#define OSPI_WALTE0                       REG32((OSPI) + 0x000001A0U)          /*!< OSPI write alternate bytes register 0 */
#define OSPI_HBLCFG                       REG32((OSPI) + 0x00000200U)          /*!< OSPI hyperbus latency configuration register */
#define OSPI_TCFG1                        REG32((OSPI) + 0x00000300U)          /*!< OSPI transfer configuration register 1 */
#define OSPI_TIMCFG1                      REG32((OSPI) + 0x00000304U)          /*!< OSPI timing configuration register 1 */
#define OSPI_INS1                         REG32((OSPI) + 0x00000308U)          /*!< OSPI instruction register 1 */
#define OSPI_ALTE1                        REG32((OSPI) + 0x0000030CU)          /*!< OSPI alternate bytes register 1 */
#define OSPI_WPTCFG1                      REG32((OSPI) + 0x00000310U)          /*!< OSPI wrap transfer configuration register 1 */
#define OSPI_WPTIMCFG1                    REG32((OSPI) + 0x00000314U)          /*!< OSPI wrap timing configuration register 1 */
#define OSPI_WPINS1                       REG32((OSPI) + 0x00000318U)          /*!< OSPI wrap instruction register 1 */
#define OSPI_WPALTE1                      REG32((OSPI) + 0x0000031CU)          /*!< OSPI wrap alternate bytes register 1 */
#define OSPI_WTCFG1                       REG32((OSPI) + 0x00000320U)          /*!< OSPI write transfer configuration register 1 */
#define OSPI_WTIMCFG1                     REG32((OSPI) + 0x00000324U)          /*!< OSPI write timing configuration register 1 */
#define OSPI_WINS1                        REG32((OSPI) + 0x00000328U)          /*!< OSPI write instruction register 1 */
#define OSPI_WALTE1                       REG32((OSPI) + 0x0000032CU)          /*!< OSPI write alternate bytes register 1 */

/* bits definitions */
/* OSPI_CTL */
#define OSPI_CTL_OSPIEN                   BIT(0)                               /*!< enable the quadspi */
#define OSPI_CTL_ABORT                    BIT(1)                               /*!< abort request */
#define OSPI_CTL_DMAEN                    BIT(2)                               /*!< dma enable */
#define OSPI_CTL_TMOUTEN                  BIT(3)                               /*!< timeout counter enable */
#define OSPI_CTL_DQSOEN                   BIT(5)                               /*!< dqs output enable */
#define OSPI_CTL_DEVS                     BIT(7)                               /*!< flash select */
#define OSPI_CTL_FTL                      BITS(8,12)                           /*!< fifo threshold level */
#define OSPI_CTL_TERRIE                   BIT(16)                              /*!< transfer error interrupt enable */
#define OSPI_CTL_TCIE                     BIT(17)                              /*!< transfer complete interrupt enable */
#define OSPI_CTL_FTIE                     BIT(18)                              /*!< fifo threshold interrupt enable */
#define OSPI_CTL_SMIE                     BIT(19)                              /*!< status match interrupt enable */
#define OSPI_CTL_TMOUTIE                  BIT(20)                              /*!< timeout interrupt enable */
#define OSPI_CTL_SPS                      BIT(22)                              /*!< status polling mode stop */
#define OSPI_CTL_SPMOD                    BIT(23)                              /*!< status polling match mode */
#define OSPI_CTL_RCKDV                    BITS(24,27)                          /*!< receive clk delay value */
#define OSPI_CTL_FMOD                     BITS(28,29)                          /*!< functional mode select */
#define OSPI_CTL_CSN1EN                   BIT(30)                              /*!< fix select a csn output in non-map mode */
#define OSPI_CTL_DCSNEN                   BIT(31)                              /*!< enable double csn mode */

/* OSPI_DCFG0 */
#define OSPI_DCFG0_FRCK                   BIT(1)                               /*!< free running clock */
#define OSPI_DCFG0_RSCKDEN                BIT(3)                               /*!< enable sample delay */
#define OSPI_DCFG0_RXSFT                  BITS(4,6)                            /*!< shift receive step if receive data delay more than 0.5 cycle */
#define OSPI_DCFG0_CSHC                   BITS(8,13)                           /*!< chip select high cycle */
#define OSPI_DCFG0_MESZ                   BITS(16,20)                          /*!< memory size */
#define OSPI_DCFG0_DTYSEL0                BITS(24,26)                          /*!< select device type0(CSN0) */
#define OSPI_DCFG0_DTYSEL1                BITS(27,29)                          /*!< select device type1(CSN1) */
#define OSPI_DCFG0_RCKADD                 BIT(31)                              /*!< dqs receive add 1 cycle */

/* OSPI_DCFG1 */
#define OSPI_DCFG1_PSC                    BITS(0,7)                            /*!< prescaler set */
#define OSPI_DCFG1_CSNADD                 BIT(8)                               /*!< csn add 1/2 cycle */
#define OSPI_DCFG1_DQSODVEN               BIT(9)                               /*!< dqs out transfer clk delay enable */
#define OSPI_DCFG1_TCKDVEN                BIT(10)                              /*!< sck transfer clk delay enable */
#define OSPI_DCFG1_TCKDV                  BITS(12,15)                          /*!< Sck transfer clk delay chain value */
#define OSPI_DCFG1_DQSODV                 BITS(28,31)                          /*!< dqs out transfer clk delay chain value */

/* OSPI_DCFG2 */
#define OSPI_DCFG2_CSBND                  BITS(16,20)                          /*!< cs boundary */

/* OSPI_DCFG3 */
#define OSPI_DCFG3_REFRATE                BITS(0,31)                           /*!< refresh rate */

/* OSPI_STAT */
#define OSPI_STAT_TERR                    BIT(0)                               /*!< transfer error flag */
#define OSPI_STAT_TC                      BIT(1)                               /*!< transfer complete flag */
#define OSPI_STAT_FT                      BIT(2)                               /*!< fifo threshold flag */
#define OSPI_STAT_SM                      BIT(3)                               /*!< status match flag */
#define OSPI_STAT_TMOUT                   BIT(4)                               /*!< timeout flag */
#define OSPI_STAT_BUSY                    BIT(5)                               /*!< busy flag */
#define OSPI_STAT_FL                      BITS(8,13)                           /*!< fifo level */

/* OSPI_STATC */
#define OSPI_STATC_TERRC                  BIT(0)                               /*!< clear transfer error flag */
#define OSPI_STATC_TCC                    BIT(1)                               /*!< clear transfer complete flag */
#define OSPI_STATC_SMC                    BIT(3)                               /*!< clear status match flag */
#define OSPI_STATC_TMOUTC                 BIT(4)                               /*!< clear timeout flag */

/* OSPI_DTLEN */
#define OSPI_DTLEN_DTLEN                  BITS(0,31)                           /*!< data length */

/* OSPI_ADDR */
#define OSPI_ADDR_ADDR                    BITS(0,31)                           /*!< address to be send to the external flash memory */

/* OSPI_DATA */
#define OSPI_DATA_DATA                    BITS(0,31)                           /*!< data to be transferred through the flash memory */

/* OSPI_STATMK */
#define OSPI_STATMK_MASK                  BITS(0,31)                           /*!< status mask */

/* OSPI_STATMATCH */
#define OSPI_STATMATCH_MATCH              BITS(0,31)                           /*!< status match */

/* OSPI_INTERVAL */
#define OSPI_INTERVAL_INTERVAL            BITS(0,15)                           /*!< interval cycle */

/* OSPI_TCFGx (x = 0, 1) */
#define OSPI_TCFG_IMOD                    BITS(0,2)                            /*!< instruction mode */
#define OSPI_TCFG_INSDTR                  BIT(3)                               /*!< instruction double transfer rate */
#define OSPI_TCFG_INSSZ                   BITS(4,5)                            /*!< instruction size */
#define OSPI_TCFG_ADDRMOD                 BITS(8,10)                           /*!< address mode */
#define OSPI_TCFG_ADDRDTR                 BIT(11)                              /*!< address double transfer rate */
#define OSPI_TCFG_ADDRSZ                  BITS(12,13)                          /*!< address size */
#define OSPI_TCFG_ALTEMOD                 BITS(16,18)                          /*!< alternate bytes mode */
#define OSPI_TCFG_ABDTR                   BIT(19)                              /*!< alternate bytes double transfer rate */
#define OSPI_TCFG_ALTESZ                  BITS(20,21)                          /*!< alternate bytes size */
#define OSPI_TCFG_DATAMOD                 BITS(24,26)                          /*!< data mode */
#define OSPI_TCFG_DADTR                   BIT(27)                              /*!< data double transfer rate */
#define OSPI_TCFG_DQSEN                   BIT(29)                              /*!< dqs enable */
#define OSPI_TCFG_SIOO                    BIT(31)                              /*!< send instruction only once mode */

/* OSPI_TIMCFGx (x = 0, 1) */
#define OSPI_TIMCFG_DUMYC                 BITS(0,4)                            /*!< number of dummy cycles */
/* OSPI_TIMCFG0 */
#define OSPI_TIMCFG0_DEHQC                BIT(28)                              /*!< delay hold quarter cycle */
#define OSPI_TIMCFG0_SSAMPLE              BIT(30)                              /*!< sample shift */

/* OSPI_INSx (x = 0, 1) */
#define OSPI_INS_INSTRUCTION              BITS(0,31)                           /*!< command information to be send to the flash memory */

/* OSPI_ALTEx (x = 0, 1) */
#define OSPI_ALTE_ALTE                    BITS(0,31)                           /*!< optional data to be send to the flash memory */

/* OSPI_LPOUT */
#define OSPI_LPOUT_TIMEOUT                BITS(0,15)                           /*!< timeout period */

/* OSPI_WPTCFGx (x = 0, 1) */
#define OSPI_WPTCFG_IMOD                  BITS(0,2)                            /*!< instruction mode */
#define OSPI_WPTCFG_INSDTR                BIT(3)                               /*!< instruction double transfer rate */
#define OSPI_WPTCFG_INSSZ                 BITS(4,5)                            /*!< instruction size */
#define OSPI_WPTCFG_ADDRMOD               BITS(8,10)                           /*!< address mode */
#define OSPI_WPTCFG_ADDRDTR               BIT(11)                              /*!< address double transfer rate */
#define OSPI_WPTCFG_ADDRSZ                BITS(12,13)                          /*!< address size */
#define OSPI_WPTCFG_ALTEMOD               BITS(16,18)                          /*!< alternate bytes mode */
#define OSPI_WPTCFG_ABDTR                 BIT(19)                              /*!< alternate bytes double transfer rate */
#define OSPI_WPTCFG_ALTESZ                BITS(20,21)                          /*!< alternate bytes size */
#define OSPI_WPTCFG_DATAMOD               BITS(24,26)                          /*!< data mode */
#define OSPI_WPTCFG_DADTR                 BIT(27)                              /*!< data double transfer rate */
#define OSPI_WPTCFG_DQSEN                 BIT(29)                              /*!< dqs enable */

/* OSPI_WPTIMCFGx (x = 0, 1) */
#define OSPI_WPTIMCFG_DUMYC               BITS(0,4)                            /*!< number of dummy cycles */

/* OSPI_WPINSx (x = 0, 1) */
#define OSPI_WPINS_INSTRUCTION            BITS(0,31)                           /*!< command information to be send to the flash memory */

/* OSPI_WPALTEx (x = 0, 1) */
#define OSPI_WPALTE_ALTE                  BITS(0,31)                           /*!< optional data to be send to the flash memory */

/* OSPI_WTCFGx (x = 0, 1) */
#define OSPI_WTCFG_IMOD                   BITS(0,2)                            /*!< instruction mode */
#define OSPI_WTCFG_INSDTR                 BIT(3)                               /*!< instruction double transfer rate */
#define OSPI_WTCFG_INSSZ                  BITS(4,5)                            /*!< instruction size */
#define OSPI_WTCFG_ADDRMOD                BITS(8,10)                           /*!< address mode */
#define OSPI_WTCFG_ADDRDTR                BIT(11)                              /*!< address double transfer rate */
#define OSPI_WTCFG_ADDRSZ                 BITS(12,13)                          /*!< address size */
#define OSPI_WTCFG_ALTEMOD                BITS(16,18)                          /*!< alternate bytes mode */
#define OSPI_WTCFG_ABDTR                  BIT(19)                              /*!< alternate bytes double transfer rate */
#define OSPI_WTCFG_ALTESZ                 BITS(20,21)                          /*!< alternate bytes size */
#define OSPI_WTCFG_DATAMOD                BITS(24,26)                          /*!< data mode */
#define OSPI_WTCFG_DADTR                  BIT(27)                              /*!< data double transfer rate */
#define OSPI_WTCFG_DQSEN                  BIT(29)                              /*!< dqs enable */

/* OSPI_WTIMCFGx (x = 0, 1) */
#define OSPI_WTIMCFG_DUMYC                BITS(0,4)                            /*!< number of dummy cycles */

/* OSPI_WINSx (x = 0, 1) */
#define OSPI_WINS_INSTRUCTION             BITS(0,31)                           /*!< command information to be send to the flash memory */

/* OSPI_WALTEx (x = 0, 1) */
#define OSPI_WALTE_ALTE                   BITS(0,31)                           /*!< optional data to be send to the flash memory */

/* OSPI_HBLCFG */
#define OSPI_HBLCFG_LMOD                  BIT(0)                               /*!< latency mode */
#define OSPI_HBLCFG_WZLAT                 BIT(1)                               /*!< write zero latency */
#define OSPI_HBLCFG_ACCTM                 BITS(8,15)                           /*!< access time */
#define OSPI_HBLCFG_RWRTM                 BITS(16,23)                          /*!< read write recovery time */

/* constants definitions */
/* ospi csn select */
typedef enum {
    OSPI_CSN0                     = 0U,                                                  /*!< select CSN0 */
    OSPI_CSN1                     = 1U                                                   /*!< select CSN1 */
} ospi_csn_enum;

/* ospi init struct definitions */
typedef struct {
    uint32_t prescaler;                                                        /*!< specifies the prescaler factor for generating clock based on the AHB clock.
                                                                                    this parameter can be a number between 0 and 255 */
    uint32_t fifo_threshold;                                                   /*!< specifies the threshold number of bytes in the FIFO (used only in indirect mode)
                                                                                    this parameter can be a value between 1 and 16 */
    uint32_t sample_shift;                                                     /*!< specifies the Sample Shift. The data is sampled 1/2 clock cycle delay later to
                                                                                    take in account external signal delays. (it should be OSPI_SAMPLE_SHIFTING_NONE in DTR mode) */
    uint32_t device_size;                                                      /*!< specifies the Flash Size. FlashSize+1 is effectively the number of address bits
                                                                                    required to address the flash memory. The flash capacity can be up to 4GB
                                                                                    (addressed using 32 bits) in indirect mode, but the addressable space in
                                                                                    memory-mapped mode is limited to 256MB
                                                                                    this parameter can be a number between 0 and 31 */
    uint32_t cs_hightime;                                                      /*!< specifies the chip select high time. chipselecthightime+1 defines the minimum number
                                                                                    of clock cycles which the chip select must remain high between commands. */
    uint32_t memory_type_select_csn0;                                          /*!< it indicates the external device type for csn0 memory connected to the OSPI */

    uint32_t memory_type_select_csn1;                                          /*!< it indicates the external device type for csn1 memory connected to the OSPI */

    uint32_t free_clock_run;                                                   /*!< it enables or not the free running clock. */

    uint32_t delay_hold_cycle;                                                 /*!< it allows to hold to 1/4 cycle the data. */

    uint32_t sample_delay;                                                     /*!< it enables the sample delay */

    uint32_t cs_boundary;                                                      /*!< it enables the transaction boundary feature and
                                                                                defines the boundary of bytes to release the chip select.
                                                                                this parameter can be a value between 0 and 31 */
    uint32_t refrate;                                                          /*!< it enables the refresh rate feature. The hip select is released every
                                                                                    refrate+1 clock cycles.
                                                                                    this parameter can be a value between 0 and 0xFFFFFFFF */
    uint32_t csn_select;                                                        /*select ncs between 0 and 1 */
} ospi_parameter_struct;

/* ospi regular command struct definitions */
typedef struct {
    uint32_t operation_type;                                                   /*!< it indicates if the configuration applies to the common registers or
                                                                                    to the registers for the write operation (these registers are only
                                                                                    used for memory-mapped mode). */
    uint32_t device_id;                                                        /*!< it indicates which external device is selected for this command (it
                                                                                    applies only if dualquad is disabled in the initialization structure). */
    uint32_t instruction;                                                      /*!< it contains the instruction to be sent to the device.
                                                                                    this parameter can be a value between 0 and 0xFFFFFFFF */
    uint32_t ins_mode;                                                         /*!< it indicates the mode of the instruction. */

    uint32_t ins_size;                                                         /*!< it indicates the size of the instruction. */

    uint32_t ins_dtr_mode;                                                     /*!< it enables or not the DTR mode for the instruction phase. */

    uint32_t address;                                                          /*!< it contains the address to be sent to the device.
                                                                                    this parameter can be a value between 0 and 0xFFFFFFFF */
    uint32_t addr_mode;                                                        /*!< it indicates the mode of the address. */

    uint32_t addr_size;                                                        /*!< it indicates the size of the address. */

    uint32_t addr_dtr_mode;                                                    /*!< it enables or not the DTR mode for the address phase. */

    uint32_t alter_bytes;                                                      /*!< it contains the alternate bytes to be sent to the device.
                                                                                    this parameter can be a value between 0 and 0xFFFFFFFF */
    uint32_t alter_bytes_mode;                                                 /*!< it indicates the mode of the alternate bytes. */

    uint32_t alter_bytes_size;                                                 /*!< it indicates the size of the alternate bytes. */

    uint32_t alter_bytes_dtr_mode;                                             /*!< it enables or not the DTR mode for the alternate bytes phase. */

    uint32_t data_mode;                                                        /*!< it indicates the mode of the data. */

    uint32_t nbdata;                                                           /*!< it indicates the number of data transferred with this command.
                                                                                    this field is only used for indirect mode.
                                                                                    this parameter can be a value between 1 and 0xFFFFFFFF */
    uint32_t data_dtr_mode;                                                    /*!< it enables or not the DTR mode for the data phase. */

    uint32_t dummy_cycles;                                                     /*!< it indicates the number of dummy cycles inserted before data phase.
                                                                                    this parameter can be a value between 0 and 31 */
    uint32_t dqs_mode;                                                         /*!< it enables or not the data strobe management. */

    uint32_t sioo_mode;                                                        /*!< it enables or not the sioo mode. */
} ospi_regular_cmd_struct;

/* ospi hyperbus configuration struct definitions */
typedef struct {
    uint32_t rw_recovery_time;                                                 /*!< it indicates the number of cycles for the device read write recovery time.
                                                                                    this parameter can be a value between 0 and 255 */
    uint32_t access_time;                                                      /*!< it indicates the number of cycles for the device acces time.
                                                                                    this parameter can be a value between 0 and 255 */
    uint32_t write_zero_latency;                                               /*!< it enables or not the latency for the write access. */

    uint32_t latency_mode;                                                     /*!< it configures the latency mode. */
} ospi_hyperbus_cfg_struct;

/* ospi hyperbus command struct definitions */
typedef struct {
    uint32_t addr_space;                                                       /*!< it indicates the address space accessed by the command. */

    uint32_t address;                                                          /*!< it contains the address to be sent tot he device.
                                                                                    this parameter can be a value between 0 and 0xFFFFFFFF */
    uint32_t addr_size;                                                        /*!< it indicates the size of the address. */

    uint32_t nbdata;                                                           /*!< it indicates the number of data transferred with this command.
                                                                                    this field is only used for indirect mode.
                                                                                    this parameter can be a value between 1 and 0xFFFFFFFF
                                                                                    in case of autopolling mode, this parameter can be any value between 1 and 4 */
    uint32_t dqs_mode;                                                         /*!< it enables or not the data strobe management. */
} ospi_hyperbus_cmd_struct;

/* ospi autopolling struct definitions */
typedef struct {
    uint32_t match;                                                            /* specifies the value to be compared with the masked status register to get a match.
                                                                                this parameter can be any value between 0 and 0xFFFFFFFF */
    uint32_t mask;                                                             /* specifies the mask to be applied to the status bytes received.
                                                                                this parameter can be any value between 0 and 0xFFFFFFFF */
    uint32_t interval;                                                         /* specifies the number of clock cycles between two read during automatic polling phases.
                                                                                this parameter can be any value between 0 and 0xFFFF */
    uint32_t match_mode;                                                       /* specifies the method used for determining a match. */

    uint32_t automatic_stop;                                                   /* specifies if automatic polling is stopped after a match. */
} ospi_autopolling_struct;

/* ospi memory mapped struct definitions */
typedef struct {
    uint32_t timeout_activation;                                                 /* specifies if the timeout counter is enabled to release the chip select. */

    uint32_t timeout_period;                                                     /* specifies the number of clock to wait when the FIFO is full before to release the chip select.
                                                                                this parameter can be any value between 0 and 0xFFFF */
} ospi_memorymapped_struct;

/* OSPI configuration */
/* enable OSPI dma */
/* OSPI timeout count */
#define OSPI_TIMEOUT_COUNT_DISABLE        ((uint32_t)0x00000000U)              /*!< OSPI timeout counter disable */
#define OSPI_TIMEOUT_COUNT_ENABLE         OSPI_CTL_TMOUTEN                     /*!< OSPI timeout counter enable */

/* OSPI device select */
#define OSPI_DEVICE0_SELECT               ((uint32_t)0x00000000U)              /*!< OSPI select flash 0 */
#define OSPI_DEVICE1_SELECT               OSPI_CTL_DEVS                        /*!< OSPI select flash 1 */

/* OSPI automatic stop */
#define OSPI_AUTOMATIC_STOP_ABORT         ((uint32_t)0x00000000U)              /*!< status polling mode stop in abort or disable OSPI */
#define OSPI_AUTOMATIC_STOP_MATCH         OSPI_CTL_SPS                         /*!< status polling mode stop in match */

/* OSPI match mode */
#define OSPI_MATCH_MODE_AND               ((uint32_t)0x00000000U)              /*!< OSPI status polling match mode and */
#define OSPI_MATCH_MODE_OR                OSPI_CTL_SPMOD                       /*!< OSPI status polling match mode or */

/* OSPI functional mode */
#define OSPI_FMOD(regval)                 (BITS(28,29) & ((uint32_t)(regval) << 28U))
#define OSPI_INDIRECT_WRITE               OSPI_FMOD(0)                         /*!< OSPI indirect write mode */
#define OSPI_INDIRECT_READ                OSPI_FMOD(1)                         /*!< OSPI indirect read mode */
#define OSPI_STATUS_POLLING               OSPI_FMOD(2)                         /*!< OSPI status polling mode */
#define OSPI_MEMORY_MAPPED                OSPI_FMOD(3)                         /*!< OSPI memory mapped mode */

/* OSPI free running clock */
#define OSPI_CLOCK_FREE_RUN_DISABLE       ((uint32_t)0x00000000U)              /*!< OSPI sck free running disable */
#define OSPI_CLOCK_FREE_RUN_ENABLE        OSPI_DCFG0_FRCK                      /*!< OSPI sck free running enable */

/* OSPI delay block bypass */
#define OSPI_SAMPLE_DELAY_DISABLE         ((uint32_t)0x00000000U)              /*!< OSPI sample delay disable */
#define OSPI_SAMPLE_DELAY_ENABLE          OSPI_DCFG0_RSCKDEN                   /*!< OSPI sample delay enable */

/* OSPI FIFO threshold level set */
#define OSPI_FTL(regval)                  (BITS(8,12) & ((uint32_t)(regval) << 8U))
#define OSPI_FIFO_THRESHOLD_1             OSPI_FTL(0)                          /*!< in indirect write mode, there are 1 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 1 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_2             OSPI_FTL(1)                          /*!< in indirect write mode, there are 2 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 2 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_3             OSPI_FTL(2)                          /*!< in indirect write mode, there are 3 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 3 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_4             OSPI_FTL(3)                          /*!< in indirect write mode, there are 4 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 4 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_5             OSPI_FTL(4)                          /*!< in indirect write mode, there are 5 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 5 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_6             OSPI_FTL(5)                          /*!< in indirect write mode, there are 6 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 6 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_7             OSPI_FTL(6)                          /*!< in indirect write mode, there are 7 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 7 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_8             OSPI_FTL(7)                          /*!< in indirect write mode, there are 8 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 8 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_9             OSPI_FTL(8)                          /*!< in indirect write mode, there are 9 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 9 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_10            OSPI_FTL(9)                          /*!< in indirect write mode, there are 10 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 10 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_11            OSPI_FTL(10)                         /*!< in indirect write mode, there are 11 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 11 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_12            OSPI_FTL(11)                         /*!< in indirect write mode, there are 12 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 12 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_13            OSPI_FTL(12)                         /*!< in indirect write mode, there are 13 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 13 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_14            OSPI_FTL(13)                         /*!< in indirect write mode, there are 14 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 14 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_15            OSPI_FTL(14)                         /*!< in indirect write mode, there are 15 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 15 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_16            OSPI_FTL(15)                         /*!< in indirect write mode, there are 16 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 16 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_17            OSPI_FTL(16)                         /*!< in indirect write mode, there are 17 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 17 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_18            OSPI_FTL(17)                         /*!< in indirect write mode, there are 18 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 18 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_19            OSPI_FTL(18)                         /*!< in indirect write mode, there are 19 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 19 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_20            OSPI_FTL(19)                         /*!< in indirect write mode, there are 20 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 20 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_21            OSPI_FTL(20)                         /*!< in indirect write mode, there are 21 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 21 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_22            OSPI_FTL(21)                         /*!< in indirect write mode, there are 22 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 22 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_23            OSPI_FTL(22)                         /*!< in indirect write mode, there are 23 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 23 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_24            OSPI_FTL(23)                         /*!< in indirect write mode, there are 24 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 24 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_25            OSPI_FTL(24)                         /*!< in indirect write mode, there are 25 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 25 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_26            OSPI_FTL(25)                         /*!< in indirect write mode, there are 26 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 26 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_27            OSPI_FTL(26)                         /*!< in indirect write mode, there are 27 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 27 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_28            OSPI_FTL(27)                         /*!< in indirect write mode, there are 28 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 28 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_29            OSPI_FTL(28)                         /*!< in indirect write mode, there are 29 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 29 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_30            OSPI_FTL(29)                         /*!< in indirect write mode, there are 30 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 30 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_31            OSPI_FTL(30)                         /*!< in indirect write mode, there are 31 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 31 or more free bytes available to be read from the FIFO */
#define OSPI_FIFO_THRESHOLD_32            OSPI_FTL(31)                         /*!< in indirect write mode, there are 32 or more free bytes available to be written to the FIFO, 
                                                                                    in indirect read mode, there are 32 or more free bytes available to be read from the FIFO */

/* OSPI chip select high cycle */
#define OSPI_CSHC(regval)                 (BITS(8,13) & ((uint32_t)(regval) << 8U))
#define OSPI_CS_HIGH_TIME_1_CYCLE         OSPI_CSHC(0)                         /*!< OSPI csn stays high for at least 1 cycle */
#define OSPI_CS_HIGH_TIME_2_CYCLE         OSPI_CSHC(1)                         /*!< OSPI csn stays high for at least 2 cycle */
#define OSPI_CS_HIGH_TIME_3_CYCLE         OSPI_CSHC(2)                         /*!< OSPI csn stays high for at least 3 cycle */
#define OSPI_CS_HIGH_TIME_4_CYCLE         OSPI_CSHC(3)                         /*!< OSPI csn stays high for at least 4 cycle */
#define OSPI_CS_HIGH_TIME_5_CYCLE         OSPI_CSHC(4)                         /*!< OSPI csn stays high for at least 5 cycle */
#define OSPI_CS_HIGH_TIME_6_CYCLE         OSPI_CSHC(5)                         /*!< OSPI csn stays high for at least 6 cycle */
#define OSPI_CS_HIGH_TIME_7_CYCLE         OSPI_CSHC(6)                         /*!< OSPI csn stays high for at least 7 cycle */
#define OSPI_CS_HIGH_TIME_8_CYCLE         OSPI_CSHC(7)                         /*!< OSPI csn stays high for at least 8 cycle */
#define OSPI_CS_HIGH_TIME_9_CYCLE         OSPI_CSHC(8)                         /*!< OSPI csn stays high for at least 9 cycle */
#define OSPI_CS_HIGH_TIME_10_CYCLE        OSPI_CSHC(9)                         /*!< OSPI csn stays high for at least 10 cycle */
#define OSPI_CS_HIGH_TIME_11_CYCLE        OSPI_CSHC(10)                        /*!< OSPI csn stays high for at least 11 cycle */
#define OSPI_CS_HIGH_TIME_12_CYCLE        OSPI_CSHC(11)                        /*!< OSPI csn stays high for at least 12 cycle */
#define OSPI_CS_HIGH_TIME_13_CYCLE        OSPI_CSHC(12)                        /*!< OSPI csn stays high for at least 13 cycle */
#define OSPI_CS_HIGH_TIME_14_CYCLE        OSPI_CSHC(13)                        /*!< OSPI csn stays high for at least 14 cycle */
#define OSPI_CS_HIGH_TIME_15_CYCLE        OSPI_CSHC(14)                        /*!< OSPI csn stays high for at least 15 cycle */
#define OSPI_CS_HIGH_TIME_16_CYCLE        OSPI_CSHC(15)                        /*!< OSPI csn stays high for at least 16 cycle */
#define OSPI_CS_HIGH_TIME_17_CYCLE        OSPI_CSHC(16)                        /*!< OSPI csn stays high for at least 17 cycle */
#define OSPI_CS_HIGH_TIME_18_CYCLE        OSPI_CSHC(17)                        /*!< OSPI csn stays high for at least 18 cycle */
#define OSPI_CS_HIGH_TIME_19_CYCLE        OSPI_CSHC(18)                        /*!< OSPI csn stays high for at least 19 cycle */
#define OSPI_CS_HIGH_TIME_20_CYCLE        OSPI_CSHC(19)                        /*!< OSPI csn stays high for at least 20 cycle */
#define OSPI_CS_HIGH_TIME_21_CYCLE        OSPI_CSHC(20)                        /*!< OSPI csn stays high for at least 21 cycle */
#define OSPI_CS_HIGH_TIME_22_CYCLE        OSPI_CSHC(21)                        /*!< OSPI csn stays high for at least 22 cycle */
#define OSPI_CS_HIGH_TIME_23_CYCLE        OSPI_CSHC(22)                        /*!< OSPI csn stays high for at least 23 cycle */
#define OSPI_CS_HIGH_TIME_24_CYCLE        OSPI_CSHC(23)                        /*!< OSPI csn stays high for at least 24 cycle */
#define OSPI_CS_HIGH_TIME_25_CYCLE        OSPI_CSHC(24)                        /*!< OSPI csn stays high for at least 25 cycle */
#define OSPI_CS_HIGH_TIME_26_CYCLE        OSPI_CSHC(25)                        /*!< OSPI csn stays high for at least 26 cycle */
#define OSPI_CS_HIGH_TIME_27_CYCLE        OSPI_CSHC(26)                        /*!< OSPI csn stays high for at least 27 cycle */
#define OSPI_CS_HIGH_TIME_28_CYCLE        OSPI_CSHC(27)                        /*!< OSPI csn stays high for at least 28 cycle */
#define OSPI_CS_HIGH_TIME_29_CYCLE        OSPI_CSHC(28)                        /*!< OSPI csn stays high for at least 29 cycle */
#define OSPI_CS_HIGH_TIME_30_CYCLE        OSPI_CSHC(29)                        /*!< OSPI csn stays high for at least 30 cycle */
#define OSPI_CS_HIGH_TIME_31_CYCLE        OSPI_CSHC(30)                        /*!< OSPI csn stays high for at least 31 cycle */
#define OSPI_CS_HIGH_TIME_32_CYCLE        OSPI_CSHC(31)                        /*!< OSPI csn stays high for at least 32 cycle */
#define OSPI_CS_HIGH_TIME_33_CYCLE        OSPI_CSHC(32)                        /*!< OSPI csn stays high for at least 33 cycle */
#define OSPI_CS_HIGH_TIME_34_CYCLE        OSPI_CSHC(33)                        /*!< OSPI csn stays high for at least 34 cycle */
#define OSPI_CS_HIGH_TIME_35_CYCLE        OSPI_CSHC(34)                        /*!< OSPI csn stays high for at least 35 cycle */
#define OSPI_CS_HIGH_TIME_36_CYCLE        OSPI_CSHC(35)                        /*!< OSPI csn stays high for at least 36 cycle */
#define OSPI_CS_HIGH_TIME_37_CYCLE        OSPI_CSHC(36)                        /*!< OSPI csn stays high for at least 37 cycle */
#define OSPI_CS_HIGH_TIME_38_CYCLE        OSPI_CSHC(37)                        /*!< OSPI csn stays high for at least 38 cycle */
#define OSPI_CS_HIGH_TIME_39_CYCLE        OSPI_CSHC(38)                        /*!< OSPI csn stays high for at least 39 cycle */
#define OSPI_CS_HIGH_TIME_40_CYCLE        OSPI_CSHC(39)                        /*!< OSPI csn stays high for at least 40 cycle */
#define OSPI_CS_HIGH_TIME_41_CYCLE        OSPI_CSHC(40)                        /*!< OSPI csn stays high for at least 41 cycle */
#define OSPI_CS_HIGH_TIME_42_CYCLE        OSPI_CSHC(41)                        /*!< OSPI csn stays high for at least 42 cycle */
#define OSPI_CS_HIGH_TIME_43_CYCLE        OSPI_CSHC(42)                        /*!< OSPI csn stays high for at least 43 cycle */
#define OSPI_CS_HIGH_TIME_44_CYCLE        OSPI_CSHC(43)                        /*!< OSPI csn stays high for at least 44 cycle */
#define OSPI_CS_HIGH_TIME_45_CYCLE        OSPI_CSHC(44)                        /*!< OSPI csn stays high for at least 45 cycle */
#define OSPI_CS_HIGH_TIME_46_CYCLE        OSPI_CSHC(45)                        /*!< OSPI csn stays high for at least 46 cycle */
#define OSPI_CS_HIGH_TIME_47_CYCLE        OSPI_CSHC(46)                        /*!< OSPI csn stays high for at least 47 cycle */
#define OSPI_CS_HIGH_TIME_48_CYCLE        OSPI_CSHC(47)                        /*!< OSPI csn stays high for at least 48 cycle */
#define OSPI_CS_HIGH_TIME_49_CYCLE        OSPI_CSHC(48)                        /*!< OSPI csn stays high for at least 49 cycle */
#define OSPI_CS_HIGH_TIME_50_CYCLE        OSPI_CSHC(49)                        /*!< OSPI csn stays high for at least 50 cycle */
#define OSPI_CS_HIGH_TIME_51_CYCLE        OSPI_CSHC(50)                        /*!< OSPI csn stays high for at least 51 cycle */
#define OSPI_CS_HIGH_TIME_52_CYCLE        OSPI_CSHC(51)                        /*!< OSPI csn stays high for at least 52 cycle */
#define OSPI_CS_HIGH_TIME_53_CYCLE        OSPI_CSHC(52)                        /*!< OSPI csn stays high for at least 53 cycle */
#define OSPI_CS_HIGH_TIME_54_CYCLE        OSPI_CSHC(53)                        /*!< OSPI csn stays high for at least 54 cycle */
#define OSPI_CS_HIGH_TIME_55_CYCLE        OSPI_CSHC(54)                        /*!< OSPI csn stays high for at least 55 cycle */
#define OSPI_CS_HIGH_TIME_56_CYCLE        OSPI_CSHC(55)                        /*!< OSPI csn stays high for at least 56 cycle */
#define OSPI_CS_HIGH_TIME_57_CYCLE        OSPI_CSHC(56)                        /*!< OSPI csn stays high for at least 57 cycle */
#define OSPI_CS_HIGH_TIME_58_CYCLE        OSPI_CSHC(57)                        /*!< OSPI csn stays high for at least 58 cycle */
#define OSPI_CS_HIGH_TIME_59_CYCLE        OSPI_CSHC(58)                        /*!< OSPI csn stays high for at least 59 cycle */
#define OSPI_CS_HIGH_TIME_60_CYCLE        OSPI_CSHC(59)                        /*!< OSPI csn stays high for at least 60 cycle */
#define OSPI_CS_HIGH_TIME_61_CYCLE        OSPI_CSHC(60)                        /*!< OSPI csn stays high for at least 61 cycle */
#define OSPI_CS_HIGH_TIME_62_CYCLE        OSPI_CSHC(61)                        /*!< OSPI csn stays high for at least 62 cycle */
#define OSPI_CS_HIGH_TIME_63_CYCLE        OSPI_CSHC(62)                        /*!< OSPI csn stays high for at least 63 cycle */
#define OSPI_CS_HIGH_TIME_64_CYCLE        OSPI_CSHC(63)                        /*!< OSPI csn stays high for at least 64 cycle */

/* OSPI flash memory size */
#define OSPI_MESZ(regval)                 (BITS(16,20) & ((uint32_t)(regval) << 16U))
#define OSPI_MESZ_2_BYTES                 OSPI_MESZ(0)                         /*!< the size of external memory is 2 bytes */
#define OSPI_MESZ_4_BYTES                 OSPI_MESZ(1)                         /*!< the size of external memory is 4 bytes */
#define OSPI_MESZ_8_BYTES                 OSPI_MESZ(2)                         /*!< the size of external memory is 8 bytes */
#define OSPI_MESZ_16_BYTES                OSPI_MESZ(3)                         /*!< the size of external memory is 16 bytes */
#define OSPI_MESZ_32_BYTES                OSPI_MESZ(4)                         /*!< the size of external memory is 32 bytes */
#define OSPI_MESZ_64_BYTES                OSPI_MESZ(5)                         /*!< the size of external memory is 64 bytes */
#define OSPI_MESZ_128_BYTES               OSPI_MESZ(6)                         /*!< the size of external memory is 128 bytes */
#define OSPI_MESZ_256_BYTES               OSPI_MESZ(7)                         /*!< the size of external memory is 256 bytes */
#define OSPI_MESZ_512_BYTES               OSPI_MESZ(8)                         /*!< the size of external memory is 512 bytes */
#define OSPI_MESZ_1024_BYTES              OSPI_MESZ(9)                         /*!< the size of external memory is 1024 bytes */
#define OSPI_MESZ_2_KBS                   OSPI_MESZ(10)                        /*!< the size of external memory is 2 KB */
#define OSPI_MESZ_4_KBS                   OSPI_MESZ(11)                        /*!< the size of external memory is 4 KB */
#define OSPI_MESZ_8_KBS                   OSPI_MESZ(12)                        /*!< the size of external memory is 8 KB */
#define OSPI_MESZ_16_KBS                  OSPI_MESZ(13)                        /*!< the size of external memory is 16 KB */
#define OSPI_MESZ_32_KBS                  OSPI_MESZ(14)                        /*!< the size of external memory is 32 KB */
#define OSPI_MESZ_64_KBS                  OSPI_MESZ(15)                        /*!< the size of external memory is 64 KB */
#define OSPI_MESZ_128_KBS                 OSPI_MESZ(16)                        /*!< the size of external memory is 128 KB */
#define OSPI_MESZ_256_KBS                 OSPI_MESZ(17)                        /*!< the size of external memory is 256 KB */
#define OSPI_MESZ_512_KBS                 OSPI_MESZ(18)                        /*!< the size of external memory is 512 KB */
#define OSPI_MESZ_1024_KBS                OSPI_MESZ(19)                        /*!< the size of external memory is 1024 KBS */
#define OSPI_MESZ_2_MBS                   OSPI_MESZ(20)                        /*!< the size of external memory is 2 MB */
#define OSPI_MESZ_4_MBS                   OSPI_MESZ(21)                        /*!< the size of external memory is 4 MB */
#define OSPI_MESZ_8_MBS                   OSPI_MESZ(22)                        /*!< the size of external memory is 8 MB */
#define OSPI_MESZ_16_MBS                  OSPI_MESZ(23)                        /*!< the size of external memory is 16 MB */
#define OSPI_MESZ_32_MBS                  OSPI_MESZ(24)                        /*!< the size of external memory is 32 MB */
#define OSPI_MESZ_64_MBS                  OSPI_MESZ(25)                        /*!< the size of external memory is 64 MB */
#define OSPI_MESZ_128_MBS                 OSPI_MESZ(26)                        /*!< the size of external memory is 128 MB */
#define OSPI_MESZ_256_MBS                 OSPI_MESZ(27)                        /*!< the size of external memory is 256 MB */
#define OSPI_MESZ_512_MBS                 OSPI_MESZ(28)                        /*!< the size of external memory is 512 MB */
#define OSPI_MESZ_1024_MBS                OSPI_MESZ(29)                        /*!< the size of external memory is 1024 MB */
#define OSPI_MESZ_2048_MBS                OSPI_MESZ(30)                        /*!< the size of external memory is 2048 MB */
#define OSPI_MESZ_4096_MBS                OSPI_MESZ(31)                        /*!< the size of external memory is 4096 MB */

/* OSPI device type select */
#define OSPI_DTYSEL_CSN0(regval)          (BITS(24,26) & ((uint32_t)(regval) << 24U))
#define OSPI_DTYSEL_CSN1(regval)          (BITS(27,29) & ((uint32_t)(regval) << 27U))
#define OSPI_MICRON_MODE                  (0x00000000U)                        /*!< device type select micron mode */
#define OSPI_MACRONIX_MODE                (0x00000001U)                        /*!< device type select micronix mode */
#define OSPI_STANDARD_MODE                (0x00000002U)                        /*!< device type select standard mode */
#define OSPI_MACRONIX_RAM_MODE            (0x00000003U)                        /*!< device type select micronix ram mode */
#define OSPI_HYPERBUS_MEMORY_MODE         (0x00000004U)                        /*!< device type select hyperbus memory mode */
#define OSPI_HYPERBUS_REGISTER_MODE       (0x00000005U)                        /*!< device type select hyperbus register mode */
#define OSPI_RESERVE_MODE                 (0x00000007U)                        /*!< reserve mode, not use */

/* OSPI prescaler set */
#define OSPI_PSC(regval)                  (BITS(0,7) & ((uint32_t)(regval) << 0U))

/* OSPI transmit configuration */
/* OSPI operation type */
#define OSPI_OPTYPE_COMMON_CFG           ((uint32_t)0x00000000U)               /*!< Common configuration (indirect or auto-polling mode) */
#define OSPI_OPTYPE_READ_CFG             ((uint32_t)0x00000001U)               /*!< Read configuration (memory-mapped mode) */
#define OSPI_OPTYPE_WRITE_CFG            ((uint32_t)0x00000002U)               /*!< Write configuration (memory-mapped mode) */
#define OSPI_OPTYPE_WRAP_CFG             ((uint32_t)0x00000003U)               /*!< Wrap configuration (memory-mapped mode) */

/* OSPI instruction mode */
#define OSPI_IMOD(regval)                 (BITS(0,2) & ((uint32_t)(regval) << 0U))
#define OSPI_INSTRUCTION_NONE             OSPI_IMOD(0)                         /*!< no instruction mode */
#define OSPI_INSTRUCTION_1_LINE           OSPI_IMOD(1)                         /*!< instruction mode on a single line */
#define OSPI_INSTRUCTION_2_LINES          OSPI_IMOD(2)                         /*!< instruction mode on two lines */
#define OSPI_INSTRUCTION_4_LINES          OSPI_IMOD(3)                         /*!< instruction mode on four lines */
#define OSPI_INSTRUCTION_8_LINES          OSPI_IMOD(4)                         /*!< instruction mode on eight lines */

/* OSPI instruction size */
#define OSPI_INSSZ(regval)                (BITS(4,5) & ((uint32_t)(regval) << 4U))
#define OSPI_INSTRUCTION_8_BITS           OSPI_INSSZ(0)                        /*!< instruction size on 8-bit address */
#define OSPI_INSTRUCTION_16_BITS          OSPI_INSSZ(1)                        /*!< instruction size on 16-bit address */
#define OSPI_INSTRUCTION_24_BITS          OSPI_INSSZ(2)                        /*!< instruction size on 24-bit address */
#define OSPI_INSTRUCTION_32_BITS          OSPI_INSSZ(3)                        /*!< instruction size on 32-bit address */

/* OSPI instruction double transfer rate */
#define OSPI_INSDTR_MODE_DISABLE          ((uint32_t)0x00000000U)              /*!< instruction double transfer rate mode disable */
#define OSPI_INSDTR_MODE_ENABLE           OSPI_TCFG_INSDTR                     /*!< instruction double transfer rate mode enable */

/* OSPI address mode */
#define OSPI_ADDRMOD(regval)              (BITS(8,10) & ((uint32_t)(regval) << 8U))
#define OSPI_ADDRESS_NONE                 OSPI_ADDRMOD(0)                      /*!< no address mode */
#define OSPI_ADDRESS_1_LINE               OSPI_ADDRMOD(1)                      /*!< address mode on a single line */
#define OSPI_ADDRESS_2_LINES              OSPI_ADDRMOD(2)                      /*!< address mode on two lines */
#define OSPI_ADDRESS_4_LINES              OSPI_ADDRMOD(3)                      /*!< address mode on four lines */
#define OSPI_ADDRESS_8_LINES              OSPI_ADDRMOD(4)                      /*!< address mode on eight lines */

/* OSPI address size */
#define OSPI_ADDRSZ(regval)               (BITS(12,13) & ((uint32_t)(regval) << 12U))
#define OSPI_ADDRESS_8_BITS               OSPI_ADDRSZ(0)                       /*!< address size on 8-bit address */
#define OSPI_ADDRESS_16_BITS              OSPI_ADDRSZ(1)                       /*!< address size on 16-bit address */
#define OSPI_ADDRESS_24_BITS              OSPI_ADDRSZ(2)                       /*!< address size on 24-bit address */
#define OSPI_ADDRESS_32_BITS              OSPI_ADDRSZ(3)                       /*!< address size on 32-bit address */

/* OSPI address double transfer rate */
#define OSPI_ADDRDTR_MODE_DISABLE         ((uint32_t)0x00000000U)              /*!< address double transfer rate mode disable */
#define OSPI_ADDRDTR_MODE_ENABLE          OSPI_TCFG_ADDRDTR                    /*!< address double transfer rate mode disable */

/* OSPI alternate bytes mode */
#define OSPI_ALTEMOD(regval)              (BITS(16,18) & ((uint32_t)(regval) << 16U))
#define OSPI_ALTERNATE_BYTES_NONE         OSPI_ALTEMOD(0)                      /*!< no alternate bytes mode */
#define OSPI_ALTERNATE_BYTES_1_LINE       OSPI_ALTEMOD(1)                      /*!< alternate bytes mode on a single line */
#define OSPI_ALTERNATE_BYTES_2_LINES      OSPI_ALTEMOD(2)                      /*!< alternate bytes mode on two lines */
#define OSPI_ALTERNATE_BYTES_4_LINES      OSPI_ALTEMOD(3)                      /*!< alternate bytes mode on four lines */
#define OSPI_ALTERNATE_BYTES_8_LINES      OSPI_ALTEMOD(4)                      /*!< alternate bytes mode on eight lines */

/* OSPI alternate bytes size */
#define OSPI_ALTESZ(regval)               (BITS(20,21) & ((uint32_t)(regval) << 20U))
#define OSPI_ALTERNATE_BYTES_8_BITS       OSPI_ALTESZ(0)                       /*!< alternate bytes size on 8-bit address */
#define OSPI_ALTERNATE_BYTES_16_BITS      OSPI_ALTESZ(1)                       /*!< alternate bytes size on 16-bit address */
#define OSPI_ALTERNATE_BYTES_24_BITS      OSPI_ALTESZ(2)                       /*!< alternate bytes size on 24-bit address */
#define OSPI_ALTERNATE_BYTES_32_BITS      OSPI_ALTESZ(3)                       /*!< alternate bytes size on 32-bit address */

/* OSPI alternate bytes double transfer rate */
#define OSPI_ABDTR_MODE_DISABLE           ((uint32_t)0x00000000U)              /*!< alternate bytes double transfer rate mode disable */
#define OSPI_ABDTR_MODE_ENABLE            OSPI_TCFG_ABDTR                      /*!< alternate bytes double transfer rate mode enable */

/* OSPI data mode */
#define OSPI_DATAMOD(regval)              (BITS(24,26) & ((uint32_t)(regval) << 24U))
#define OSPI_DATA_NONE                    OSPI_DATAMOD(0)                      /*!< no data mode */
#define OSPI_DATA_1_LINE                  OSPI_DATAMOD(1)                      /*!< data mode on a single line */
#define OSPI_DATA_2_LINES                 OSPI_DATAMOD(2)                      /*!< data mode on two lines */
#define OSPI_DATA_4_LINES                 OSPI_DATAMOD(3)                      /*!< data mode on four lines */
#define OSPI_DATA_8_LINES                 OSPI_DATAMOD(4)                      /*!< data mode on eight lines */

/* OSPI data double transfer rate */
#define OSPI_DADTR_MODE_DISABLE           ((uint32_t)0x00000000U)              /*!< data double transfer rate mode disable */
#define OSPI_DADTR_MODE_ENABLE            OSPI_TCFG_DADTR                      /*!< data double transfer rate mode enable */

/* OSPI DQS */
#define OSPI_DQS_DISABLE                  ((uint32_t)0x00000000U)              /*!< OSPI dqs mode disable */
#define OSPI_DQS_ENABLE                   OSPI_TCFG_DQSEN                      /*!< OSPI dqs mode enable */

/* OSPI sioo mode */
#define OSPI_SIOO_INST_EVERY_CMD          ((uint32_t)0x00000000U)              /*!< OSPI send instruction on every commmand sequence */
#define OSPI_SIOO_INST_ONLY_FIRST_CMD     OSPI_TCFG_SIOO                       /*!< OSPI send instruction only for the first sequence */

/* OSPI dummy cycles */
#define OSPI_DUMYC(regval)                (BITS(0,4) & ((uint32_t)(regval) << 0U))

/* OSPI delay hold quarter cycle */
#define OSPI_DELAY_HOLD_NONE              ((uint32_t)0x00000000U)              /*!< OSPI no delay hold cycle */
#define OSPI_DELAY_HOLD_QUARTER_CYCLE     OSPI_TIMCFG0_DEHQC                    /*!< OSPI delay hold 1/4 cycle */

/* OSPI sample shift */
#define OSPI_SAMPLE_SHIFTING_NONE         ((uint32_t)0x00000000U)              /*!< OSPI no sample shift */
#define OSPI_SAMPLE_SHIFTING_HALF_CYCLE   OSPI_TIMCFG0_SSAMPLE                  /*!< OSPI have 1/2 cycle sample shift */

/* OSPI sample shift(more than 1/2) */
#define DCFG0_SSAMPLE(regval)             (BITS(4,6) & ((uint32_t)(regval) << 4))
#define OSPI_SHIFTING_NONE                DCFG0_SSAMPLE(0)                     /*!< no shift when sample data */
#define OSPI_SHIFTING_1_CYCLE             DCFG0_SSAMPLE(1)                     /*!< 1 SCK cycle shift when sample data */
#define OSPI_SHIFTING_2_CYCLE             DCFG0_SSAMPLE(2)                     /*!< 2 SCK cycle shift when sample data */
#define OSPI_SHIFTING_3_CYCLE             DCFG0_SSAMPLE(3)                     /*!< 3 SCK cycle shift when sample data */
#define OSPI_SHIFTING_4_CYCLE             DCFG0_SSAMPLE(4)                     /*!< 4 SCK cycle shift when sample data */
#define OSPI_SHIFTING_5_CYCLE             DCFG0_SSAMPLE(5)                     /*!< 5 SCK cycle shift when sample data */
#define OSPI_SHIFTING_6_CYCLE             DCFG0_SSAMPLE(6)                     /*!< 6 SCK cycle shift when sample data */
#define OSPI_SHIFTING_7_CYCLE             DCFG0_SSAMPLE(7)                     /*!< 7 SCK cycle shift when sample data */

/* OSPI dummy cycles */
#define OSPI_DUMYC(regval)                (BITS(0,4) & ((uint32_t)(regval) << 0U))
#define OSPI_DUMYC_CYCLES_0               OSPI_DUMYC(0)                        /*!< duration of the dummy instruction phase is 0 cycle */
#define OSPI_DUMYC_CYCLES_1               OSPI_DUMYC(1)                        /*!< duration of the dummy instruction phase is 1 cycle */
#define OSPI_DUMYC_CYCLES_2               OSPI_DUMYC(2)                        /*!< duration of the dummy instruction phase is 2 cycle */
#define OSPI_DUMYC_CYCLES_3               OSPI_DUMYC(3)                        /*!< duration of the dummy instruction phase is 3 cycle */
#define OSPI_DUMYC_CYCLES_4               OSPI_DUMYC(4)                        /*!< duration of the dummy instruction phase is 4 cycle */
#define OSPI_DUMYC_CYCLES_5               OSPI_DUMYC(5)                        /*!< duration of the dummy instruction phase is 5 cycle */
#define OSPI_DUMYC_CYCLES_6               OSPI_DUMYC(6)                        /*!< duration of the dummy instruction phase is 6 cycle */
#define OSPI_DUMYC_CYCLES_7               OSPI_DUMYC(7)                        /*!< duration of the dummy instruction phase is 7 cycle */
#define OSPI_DUMYC_CYCLES_8               OSPI_DUMYC(8)                        /*!< duration of the dummy instruction phase is 8 cycle */
#define OSPI_DUMYC_CYCLES_9               OSPI_DUMYC(9)                        /*!< duration of the dummy instruction phase is 9 cycle */
#define OSPI_DUMYC_CYCLES_10              OSPI_DUMYC(10)                       /*!< duration of the dummy instruction phase is 10 cycle */
#define OSPI_DUMYC_CYCLES_11              OSPI_DUMYC(11)                       /*!< duration of the dummy instruction phase is 11 cycle */
#define OSPI_DUMYC_CYCLES_12              OSPI_DUMYC(12)                       /*!< duration of the dummy instruction phase is 12 cycle */
#define OSPI_DUMYC_CYCLES_13              OSPI_DUMYC(13)                       /*!< duration of the dummy instruction phase is 13 cycle */
#define OSPI_DUMYC_CYCLES_14              OSPI_DUMYC(14)                       /*!< duration of the dummy instruction phase is 14 cycle */
#define OSPI_DUMYC_CYCLES_15              OSPI_DUMYC(15)                       /*!< duration of the dummy instruction phase is 15 cycle */
#define OSPI_DUMYC_CYCLES_16              OSPI_DUMYC(16)                       /*!< duration of the dummy instruction phase is 16 cycle */
#define OSPI_DUMYC_CYCLES_17              OSPI_DUMYC(17)                       /*!< duration of the dummy instruction phase is 17 cycle */
#define OSPI_DUMYC_CYCLES_18              OSPI_DUMYC(18)                       /*!< duration of the dummy instruction phase is 18 cycle */
#define OSPI_DUMYC_CYCLES_19              OSPI_DUMYC(19)                       /*!< duration of the dummy instruction phase is 19 cycle */
#define OSPI_DUMYC_CYCLES_20              OSPI_DUMYC(20)                       /*!< duration of the dummy instruction phase is 20 cycle */
#define OSPI_DUMYC_CYCLES_21              OSPI_DUMYC(21)                       /*!< duration of the dummy instruction phase is 21 cycle */
#define OSPI_DUMYC_CYCLES_22              OSPI_DUMYC(22)                       /*!< duration of the dummy instruction phase is 22 cycle */
#define OSPI_DUMYC_CYCLES_23              OSPI_DUMYC(23)                       /*!< duration of the dummy instruction phase is 23 cycle */
#define OSPI_DUMYC_CYCLES_24              OSPI_DUMYC(24)                       /*!< duration of the dummy instruction phase is 24 cycle */
#define OSPI_DUMYC_CYCLES_25              OSPI_DUMYC(25)                       /*!< duration of the dummy instruction phase is 25 cycle */
#define OSPI_DUMYC_CYCLES_26              OSPI_DUMYC(26)                       /*!< duration of the dummy instruction phase is 26 cycle */
#define OSPI_DUMYC_CYCLES_27              OSPI_DUMYC(27)                       /*!< duration of the dummy instruction phase is 27 cycle */
#define OSPI_DUMYC_CYCLES_28              OSPI_DUMYC(28)                       /*!< duration of the dummy instruction phase is 28 cycle */
#define OSPI_DUMYC_CYCLES_29              OSPI_DUMYC(29)                       /*!< duration of the dummy instruction phase is 29 cycle */
#define OSPI_DUMYC_CYCLES_30              OSPI_DUMYC(30)                       /*!< duration of the dummy instruction phase is 30 cycle */
#define OSPI_DUMYC_CYCLES_31              OSPI_DUMYC(31)                       /*!< duration of the dummy instruction phase is 31 cycle */

/* OSPI ncs output */
#define OSPI_CSN0_OUTPUT                  0x00000000U                          /*!< OSPI ncs0 output */
#define OSPI_CSN1_OUTPUT                  OSPI_CTL_CSN1EN                      /*!< OSPI ncs1 output */

/* hyperbus configuration */
/* latency mode */
#define OSPI_VAR_INIT_LATENCY             ((uint32_t)0x00000000U)              /*!< variable initial latency mode */
#define OSPI_FIXED_LATENCY                OSPI_HBLCFG_LMOD                     /*!< fixed latency mode */

/* write zero latency */
#define OSPI_WRITE_ZERO_LATENCY_DISABLE   ((uint32_t)0x00000000U)              /*!< write operation zero latency disable */
#define OSPI_WRITE_ZERO_LATENCY_ENABLE    OSPI_HBLCFG_WZLAT                    /*!< write operation zero latency enable */

/* access time */
#define OSPI_ACCTM(regval)                (BITS(8,15) & ((uint32_t)(regval) << 8U))

/* read write recovery time */
#define OSPI_RWRTM(regval)                (BITS(16,23) & ((uint32_t)(regval) << 16U))

/* select address space */
#define OSPI_MEMORY_ADDRESS_SPACE         OSPI_HYPERBUS_MEMORY_MODE            /*!< select memory address space */
#define OSPI_REGISTER_ADDRESS_SPACE       OSPI_HYPERBUS_REGISTER_MODE          /*!< select register address space */

/* OSPI interrupt enable/disable constants definitions */
#define OSPI_INT_TERR                     OSPI_CTL_TERRIE                      /*!< transfer error interrupt enable */
#define OSPI_INT_TC                       OSPI_CTL_TCIE                        /*!< transfer complete interrupt enable */
#define OSPI_INT_FT                       OSPI_CTL_FTIE                        /*!< fifo threshold interrupt enable */
#define OSPI_INT_SM                       OSPI_CTL_SMIE                        /*!< status match interrupt enable */
#define OSPI_INT_TMOUT                    OSPI_CTL_TMOUTIE                     /*!< timeout interrupt enable */

/* OSPI interrupt flag constants definitions */
#define OSPI_INT_FLAG_TERR                ((uint8_t)0x00U)                     /*!< transfer error interrupt flag */
#define OSPI_INT_FLAG_TC                  ((uint8_t)0x01U)                     /*!< transfer complete interrupt flag */
#define OSPI_INT_FLAG_FT                  ((uint8_t)0x02U)                     /*!< fifo threshold interrupt flag */
#define OSPI_INT_FLAG_SM                  ((uint8_t)0x03U)                     /*!< status match interrupt flag */
#define OSPI_INT_FLAG_TMOUT               ((uint8_t)0x04U)                     /*!< timeout interrupt flag */

/* OSPI flag definitions */
#define OSPI_FLAG_TERR                    OSPI_STAT_TERR                       /*!< transfer error flag */
#define OSPI_FLAG_TC                      OSPI_STAT_TC                         /*!< transfer complete flag */
#define OSPI_FLAG_FT                      OSPI_STAT_FT                         /*!< fifo threshold flag */
#define OSPI_FLAG_SM                      OSPI_STAT_SM                         /*!< status match flag */
#define OSPI_FLAG_TMOUT                   OSPI_STAT_TMOUT                      /*!< timeout flag */
#define OSPI_FLAG_BUSY                    OSPI_STAT_BUSY                       /*!< busy flag */

/* function declarations */
/* initialization functions */
/* reset OSPI */
void ospi_deinit(void);
/* initialize the parameters of OSPI struct with the default values */
void ospi_struct_init(ospi_parameter_struct *ospi_struct);
/* initialize OSPI parameter */
void ospi_init(ospi_parameter_struct *ospi_struct);
/* enable OSPI */
void ospi_enable(void);
/* disable OSPI */
void ospi_disable(void);

/* device configure functions */
/* select device */
void ospi_device_select(uint32_t deviceid);
/* configure device memory type */
void ospi_device_memory_type_config(ospi_csn_enum csn, uint32_t dtysel);
/* configure device memory size */
void ospi_device_memory_size_config(uint32_t mesz);

/* functional mode functions */
/* select functional mode */
void ospi_functional_mode_config(uint32_t fmod);
/* select which csn to output in indirect model */
void ospi_csn_output_config(uint32_t csn_sel);
/* enable OSPI double csn mode in memmap mode */
void ospi_double_csn_enable(void);
/* disable OSPI double csn mode in memmap mode */
void ospi_double_csn_disable(void);
/* configure status polling mode */
void ospi_status_polling_config(uint32_t stop, uint32_t mode);
/* configure status mask */
void ospi_status_mask_config(uint32_t mask);
/* configure status match */
void ospi_status_match_config(uint32_t match);
/* configure interval cycle */
void ospi_interval_cycle_config(uint16_t interval);
/* configure timeout cycle */
void ospi_timeout_cycle_config(uint16_t timeout);

/* OSPI mode functions */
/* enable OSPI timeout counter */
void ospi_timeout_enable(void);
/* disable OSPI timeout counter */
void ospi_timeout_disable(void);
/* configure OSPI FIFO threshold level */
void ospi_fifo_level_config(uint32_t ftl);
/* enable clock free running when OSPI is free */
void ospi_free_clk_run_enable(void);
/* disable clock free running when OSPI is free */
void ospi_free_clk_run_disable(void);
/* configure chip select high cycle */
void ospi_chip_select_high_cycle_config(uint32_t cshc);
/* configure OSPI prescaler */
void ospi_prescaler_config(uint32_t psc);
/* configure cs boundary */
void ospi_cs_boundary_config(uint32_t csbnd);
/* configure refresh rate */
void ospi_refresh_config(uint32_t refrate);
/* enable OSPI DQS mode */
void ospi_dqs_mode_enable(ospi_csn_enum csn);
/* disable OSPI DQS mode */
void ospi_dqs_mode_disable(ospi_csn_enum csn);
/* configure send instruction only once mode */
void ospi_send_instruction_mode_config(ospi_csn_enum csn, uint32_t sioo);
/* configure dummy cycles number */
void ospi_dummy_cycles_config(ospi_csn_enum csn, uint32_t dumyc);
/* configure delay hold 1/4 cycle */
void ospi_delay_hold_cycle_config(uint32_t dehqc);
/* configure sample shift */
void ospi_sample_shift_config(uint32_t ssample);
/* configure sample shift2 */
void ospi_sample_shift2_config(uint32_t sample_shift2);
/* enable OSPI receive delay block */
void ospi_receive_delay_block_enable(void);
/* disable OSPI receive delay block */
void ospi_receive_delay_block_disable(void);
/* enable OSPI CSN add 1/2 cycle mode */
void ospi_csn_add_enable(void);
/* disable OSPI CSN add 1/2 cycle mode */
void ospi_csn_add_disable(void);
/* enable OSPI DQS rck add mode */
void ospi_dqs_rck_add_enable(void);
/* disable OSPI DQS rck add mode */
void ospi_dqs_rck_add_disable(void);
/* enable OSPI DQS output mode */
void ospi_dqs_output_enable(void);
/* disable OSPI DQS output mode */
void ospi_dqs_output_disable(void);
/* configure DQS output delay chain */
void ospi_dqs_output_delay_chain_config(uint32_t delay);
/* enable OSPI DQS output delay chain */
void ospi_dqs_output_delay_chain_enable(void);
/* disable OSPI DQS output delay chain */
void ospi_dqs_output_delay_chain_disable(void);
/* configure OSPI transmit clock delay chain */
void ospi_tck_delay_chain_config(uint32_t delay);
/* enable OSPI OSPI transmit clock delay chain */
void ospi_tck_delay_chain_enable(void);
/* disable OSPI OSPI transmit clock delay chain */
void ospi_tck_delay_chain_disable(void);
/* configure OSPI receive clock delay chain */
void ospi_rck_delay_chain_config(uint32_t delay);

/* OSPI transfer configure functions */
/* configure data length */
void ospi_data_length_config(uint32_t dtlen);
/* configure instruction mode */
void ospi_instruction_config(ospi_csn_enum csn, uint32_t imod, uint32_t insdtr, uint32_t inssz, uint32_t instruction);
/* configure address mode */
void ospi_address_config(ospi_csn_enum csn, uint32_t addrmod, uint32_t addrdtr, uint32_t addrsz, uint32_t addr);
/* configure alternate bytes mode */
void ospi_alternate_bytes_config(ospi_csn_enum csn, uint32_t atlemod, uint32_t abdtr, uint32_t altesz, uint32_t alte);
/* configure data mode */
void ospi_data_config(ospi_csn_enum csn, uint32_t datamod, uint32_t dadtr);
/* OSPI transmit data */
void ospi_data_transmit(uint32_t data);
/* OSPI receive data */
uint32_t ospi_data_receive(void);

/* OSPI DMA functions */
/* enable OSPI DMA */
void ospi_dma_enable(void);
/* disable OSPI DMA */
void ospi_dma_disable(void);

/* OSPI abort functions */
/* abort the current transmission */
void ospi_transmission_abort(void);
/* abort the current transmission(non-blocking function) */
void ospi_interrupt_transmission_abort(void);

/* OSPI wrap configure functions */
/* configure wrap instruction mode */
void ospi_wrap_instruction_config(ospi_csn_enum csn, uint32_t imod, uint32_t insdtr, uint32_t inssz, uint32_t instruction);
/* configure wrap address mode */
void ospi_wrap_address_config(ospi_csn_enum csn, uint32_t addrmod, uint32_t addrdtr, uint32_t addrsz, uint32_t addr);
/* configure wrap alternate bytes mode */
void ospi_wrap_alternate_bytes_config(ospi_csn_enum csn, uint32_t atlemod, uint32_t abdtr, uint32_t altesz, uint32_t alte);
/* configure wrap data mode */
void ospi_wrap_data_config(ospi_csn_enum csn, uint32_t datamod, uint32_t dadtr);
/* enable OSPI wrap DQS mode */
void ospi_wrap_dqs_enable(ospi_csn_enum csn);
/* disable OSPI wrap DQS mode */
void ospi_wrap_dqs_disable(ospi_csn_enum csn);
/* configure wrap dummy cycles number */
void ospi_wrap_dummy_cycles_config(ospi_csn_enum csn, uint32_t dumyc);

/* OSPI write configure functions */
/* configure write instruction mode */
void ospi_write_instruction_config(ospi_csn_enum csn, uint32_t imod, uint32_t insdtr, uint32_t inssz, uint32_t instruction);
/* configure write address mode */
void ospi_write_address_config(ospi_csn_enum csn, uint32_t addrmod, uint32_t addrdtr, uint32_t addrsz, uint32_t addr);
/* configure write alternate bytes mode */
void ospi_write_alternate_bytes_config(ospi_csn_enum csn, uint32_t atlemod, uint32_t abdtr, uint32_t altesz, uint32_t alte);
/* configure write data mode */
void ospi_write_data_config(ospi_csn_enum csn, uint32_t datamod, uint32_t dadtr);
/* enable OSPI write DQS mode */
void ospi_write_dqs_enable(ospi_csn_enum csn);
/* disable OSPI write DQS mode */
void ospi_write_dqs_disable(ospi_csn_enum csn);
/* configure write dummy cycles number */
void ospi_write_dummy_cycles_config(ospi_csn_enum csn, uint32_t dumyc);

/* OSPI hyperbus functions */
/* latency mode */
void ospi_latency_mode_config(uint32_t lmod);
/* enable write zero latency */
void ospi_write_zero_latency_enable(void);
/* disable write zero latency */
void ospi_write_zero_latency_disable(void);

/* OSPI senior functions */
/* configure OSPI regular command parameter */
void ospi_command_config(ospi_parameter_struct *ospi_struct, ospi_regular_cmd_struct *cmd_struct);
/* configure OSPI hyperbus parameter */
void ospi_hyperbus_config(ospi_hyperbus_cfg_struct *hyperbus_cfg_struct);
/* configure OSPI hyperbus command parameter */
void ospi_hyperbus_cmd_config(ospi_parameter_struct *ospi_struct, ospi_hyperbus_cmd_struct *hyperbus_cmd_struct);
/* OSPI transmit */
void ospi_transmit(uint8_t *pdata);
/* OSPI receive */
void ospi_receive(ospi_parameter_struct *ospi_struct, uint8_t *pdata);
/* configure OSPI autopolling mode */
void ospi_autopolling_mode(ospi_parameter_struct *ospi_struct, ospi_autopolling_struct *autopl_cfg_struct);
/* configure the OSPI memory mapped mode */
void ospi_memorymapped_mode(ospi_memorymapped_struct *memapped_cfg_struct);

/* flag & interrupt functions */
/* enable OSPI interrupt */
void ospi_interrupt_enable(uint32_t interrupt);
/* disable OSPI interrupt */
void ospi_interrupt_disable(uint32_t interrupt);
/* get OSPI FIFO level */
uint32_t ospi_fifo_level_get(void);
/* get OSPI flag status */
FlagStatus ospi_flag_get(uint32_t flag);
/* clear OSPI flag status */
void ospi_flag_clear(uint32_t flag);
/* get OSPI interrupt status */
FlagStatus ospi_interrupt_flag_get(uint8_t interrupt);
/* clear OSPI interrupt flag status */
void ospi_interrupt_flag_clear(uint32_t flag);

#endif /* GD32E53X_OSPI_H */
