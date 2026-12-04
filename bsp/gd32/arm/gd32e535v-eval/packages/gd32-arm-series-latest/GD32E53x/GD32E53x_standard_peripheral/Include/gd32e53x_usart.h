/*!
    \file    gd32e53x_usart.h
    \brief   definitions for the USART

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

#ifndef GD32E53X_USART_H
#define GD32E53X_USART_H

#include "gd32e53x.h"

/* USARTx(x=0,1,2,5)/UARTx(x=3,4) definitions */
#define USART0                        (USART_BASE+0x0000F400U)              /*!< USART0 base address */
#define USART1                        USART_BASE                            /*!< USART1 base address */
#define USART2                        (USART_BASE+0x00000400U)              /*!< USART2 base address */
#define UART3                         (USART_BASE+0x00000800U)              /*!< UART3 base address */
#define UART4                         (USART_BASE+0x00000C00U)              /*!< UART4 base address */
#define USART5                        (USART_BASE+0x00012C00U)              /*!< USART5 base address */

/* USART registers definitions */
/* USARTx(x=0,1,2)/UARTx(x=3,4)registers definitions */
#define USART_STAT0(usartx)           REG32((usartx) + 0x000000000U)        /*!< USART status register 0 */
#define USART_DATA(usartx)            REG32((usartx) + 0x000000004U)        /*!< USART data register */
#define USART_BAUD(usartx)            REG32((usartx) + 0x000000008U)        /*!< USART baud rate register */
#define USART_CTL0(usartx)            REG32((usartx) + 0x00000000CU)        /*!< USART control register 0 */
#define USART_CTL1(usartx)            REG32((usartx) + 0x000000010U)        /*!< USART control register 1 */
#define USART_CTL2(usartx)            REG32((usartx) + 0x000000014U)        /*!< USART control register 2 */
#define USART_GP(usartx)              REG32((usartx) + 0x000000018U)        /*!< USART guard time and prescaler register */
#define USART_IMCTL                   REG32((USART2) + 0x000000020U)        /*!< USART infrared modulation control register */
#define USART_IMPW                    REG32((USART2) + 0x000000024U)        /*!< USART infrared modulated pulse width register  */
#define USART_IMPRE                   REG32((USART2) + 0x000000028U)        /*!< USART infrared modulation predivision register  */
#define USART_CTL3(usartx)            REG32((usartx) + 0x000000080U)        /*!< USART control register 3 */
#define USART_RT(usartx)              REG32((usartx) + 0x000000084U)        /*!< USART receiver timeout register */
#define USART_STAT1(usartx)           REG32((usartx) + 0x000000088U)        /*!< USART status register 1 */
#define USART_CHC(usartx)             REG32((usartx) + 0x0000000C0U)        /*!< USART5 coherence control register */
/* USART5 registers definitions */
#define USART5_CTL0                   REG32((USART5) + 0x000000000U)        /*!< USART5 control register 0 */
#define USART5_CTL1                   REG32((USART5) + 0x000000004U)        /*!< USART5 control register 1 */
#define USART5_CTL2                   REG32((USART5) + 0x000000008U)        /*!< USART5 control register 2 */
#define USART5_BAUD                   REG32((USART5) + 0x00000000CU)        /*!< USART5 baud rate register */
#define USART5_GP                     REG32((USART5) + 0x000000010U)        /*!< USART5 guard time and prescaler register */
#define USART5_RT                     REG32((USART5) + 0x000000014U)        /*!< USART5 receiver timeout register */
#define USART5_CMD                    REG32((USART5) + 0x000000018U)        /*!< USART5 command register */
#define USART5_STAT                   REG32((USART5) + 0x00000001CU)        /*!< USART5 status register */
#define USART5_INTC                   REG32((USART5) + 0x000000020U)        /*!< USART5 interrupt status clear register */
#define USART5_RDATA                  REG32((USART5) + 0x000000024U)        /*!< USART5 receive data register */
#define USART5_TDATA                  REG32((USART5) + 0x000000028U)        /*!< USART5 transmit data register */
#define USART5_CHC                    REG32((USART5) + 0x0000000C0U)        /*!< USART5 coherence control register */
#define USART5_FCS                    REG32((USART5) + 0x0000000D0U)        /*!< USART5 receive FIFO control and status register */

/* USART bits definitions */
/* USARTx(x=0,1,2)/UARTx(x=3,4) bits definitions */
/* USARTx_STAT0 */
#define USART_STAT0_PERR              BIT(0)                                /*!< parity error flag */
#define USART_STAT0_FERR              BIT(1)                                /*!< frame error flag */
#define USART_STAT0_NERR              BIT(2)                                /*!< noise error flag */
#define USART_STAT0_ORERR             BIT(3)                                /*!< overrun error */
#define USART_STAT0_IDLEF             BIT(4)                                /*!< IDLE frame detected flag */
#define USART_STAT0_RBNE              BIT(5)                                /*!< read data buffer not empty */
#define USART_STAT0_TC                BIT(6)                                /*!< transmission complete */
#define USART_STAT0_TBE               BIT(7)                                /*!< transmit data buffer empty */
#define USART_STAT0_LBDF              BIT(8)                                /*!< LIN break detected flag */
#define USART_STAT0_CTSF              BIT(9)                                /*!< CTS change flag */

/* USARTx_DATA */
#define USART_DATA_DATA               BITS(0,8)                             /*!< transmit or read data value */

/* USARTx_BAUD */
#define USART_BAUD_FRADIV             BITS(0,3)                             /*!< fraction part of baud-rate divider */
#define USART_BAUD_INTDIV             BITS(4,17)                            /*!< integer part of baud-rate divider */

/* USARTx_CTL0 */
#define USART_CTL0_SBKCMD             BIT(0)                               /*!< send break command */
#define USART_CTL0_RWU                BIT(1)                               /*!< receiver wakeup from mute mode */
#define USART_CTL0_REN                BIT(2)                               /*!< enable receiver */
#define USART_CTL0_TEN                BIT(3)                               /*!< enable transmitter */
#define USART_CTL0_IDLEIE             BIT(4)                               /*!< enable idle line detected interrupt */
#define USART_CTL0_RBNEIE             BIT(5)                               /*!< enable read data buffer not empty interrupt and overrun error interrupt */
#define USART_CTL0_TCIE               BIT(6)                               /*!< enable transmission complete interrupt */
#define USART_CTL0_TBEIE              BIT(7)                               /*!< enable transmitter buffer empty interrupt */
#define USART_CTL0_PERRIE             BIT(8)                               /*!< enable parity error interrupt */
#define USART_CTL0_PM                 BIT(9)                               /*!< parity mode */
#define USART_CTL0_PCEN               BIT(10)                              /*!< enable parity check function */
#define USART_CTL0_WM                 BIT(11)                              /*!< wakeup method in mute mode */
#define USART_CTL0_WL                 BIT(12)                              /*!< word length */
#define USART_CTL0_UEN                BIT(13)                              /*!< enable USART */
#define USART_CTL0_OVSMOD             BIT(15)                              /*!< oversample mode */

/* USARTx_CTL1 */
#define USART_CTL1_ADDR               BITS(0,3)                            /*!< address of USART */
#define USART_CTL1_LBLEN              BIT(5)                               /*!< LIN break frame length */
#define USART_CTL1_LBDIE              BIT(6)                               /*!< enable LIN break detected interrupt */
#define USART_CTL1_CLEN               BIT(8)                               /*!< CK length */
#define USART_CTL1_CPH                BIT(9)                               /*!< CK phase */
#define USART_CTL1_CPL                BIT(10)                              /*!< CK polarity */
#define USART_CTL1_CKEN               BIT(11)                              /*!< enable CK pin */
#define USART_CTL1_STB                BITS(12,13)                          /*!< STOP bits length */
#define USART_CTL1_LMEN               BIT(14)                              /*!< enable LIN mode */

/* USARTx_CTL2 */
#define USART_CTL2_ERRIE              BIT(0)                               /*!< enable error interrupt */
#define USART_CTL2_IREN               BIT(1)                               /*!< enable IrDA mode */
#define USART_CTL2_IRLP               BIT(2)                               /*!< IrDA low-power */
#define USART_CTL2_HDEN               BIT(3)                               /*!< enable half-duplex */
#define USART_CTL2_NKEN               BIT(4)                               /*!< mode NACK enable in smartcard */
#define USART_CTL2_SCEN               BIT(5)                               /*!< senable martcard mode */
#define USART_CTL2_DENR               BIT(6)                               /*!< enable DMA request for reception */
#define USART_CTL2_DENT               BIT(7)                               /*!< enable DMA request for transmission */
#define USART_CTL2_RTSEN              BIT(8)                               /*!< enable RTS */
#define USART_CTL2_CTSEN              BIT(9)                               /*!< enable CTS */
#define USART_CTL2_CTSIE              BIT(10)                              /*!< enable CTS interrupt */
#define USART_CTL2_OSB                BIT(11)                              /*!< one sample bit method */

/* USARTx_GP */
#define USART_GP_PSC                  BITS(0,7)                            /*!< prescaler value for dividing the system clock */
#define USART_GP_GUAT                 BITS(8,15)                           /*!< guard time value in smartcard mode */

/*USART2_IRCON*/
#define USART_IMCTL_OPSEL             BIT(1)                               /*infrared modulation output polarity selection*/
#define USART_IMCTL_IMEN              BIT(0)                               /*infrared modulation function enable control*/

/*USART2_IRDUTY*/
#define USART_IMPW_WFCFG              BITS(0,1)                            /*infrared modulation waveform duty cycle configuration*/

/*USART2_IR38KDIV*/
#define USART_IIMPRE_CFDIV            BITS(0,7)                            /*infrared modulation clock frequency division configuration*/

/* USARTx_CTL3 */
#define USART_CTL3_RTEN               BIT(0)                               /*!< receiver timeout enable */
#define USART_CTL3_SCRTNUM            BITS(1,3)                            /*!< smartcard auto-retry number */
#define USART_CTL3_RTIE               BIT(4)                               /*!< interrupt enable bit of receive timeout event */
#define USART_CTL3_EBIE               BIT(5)                               /*!< interrupt enable bit of end of block event */
#define USART_CTL3_RINV               BIT(8)                               /*!< RX pin level inversion */
#define USART_CTL3_TINV               BIT(9)                               /*!< TX pin level inversion */
#define USART_CTL3_DINV               BIT(10)                              /*!< data bit level inversion */
#define USART_CTL3_MSBF               BIT(11)                              /*!< most significant bit first */

/* USARTx_RT */
#define USART_RT_RT                   BITS(0,23)                           /*!< receiver timeout threshold */
#define USART_RT_BL                   BITS(24,31)                          /*!< block length */

/* USARTx_STAT1 */
#define USART_STAT1_RTF               BIT(11)                              /*!< receiver timeout flag */
#define USART_STAT1_EBF               BIT(12)                              /*!< end of block flag */
#define USART_STAT1_BSY               BIT(16)                              /*!< busy flag */

/* USARTx_CHC */
#define USART_CHC_HCM                 BIT(0)                               /*!< Hardware flow control coherence mode */
#define USART_CHC_PCM                 BIT(1)                               /*!< Parity check coherence mode */
#define USART_CHC_BCM                 BIT(2)                               /*!< Break frame coherence mode */
#define USART_CHC_EPERR               BIT(8)                               /*!< early parity error flag */

/* USART5 bits definitions */
/* USART5_CTL0 */
#define USART5_CTL0_UEN                BIT(0)                              /*!< enable USART */
#define USART5_CTL0_UESM               BIT(1)                              /*!< enable USART in deep-sleep mode */
#define USART5_CTL0_REN                BIT(2)                              /*!< enable receiver */
#define USART5_CTL0_TEN                BIT(3)                              /*!< enable transmitter */
#define USART5_CTL0_IDLEIE             BIT(4)                              /*!< enable idle line detected interrupt */
#define USART5_CTL0_RBNEIE             BIT(5)                              /*!< enable read data buffer not empty interrupt and overrun error interrupt (when FIFO is disabled) */
#define USART5_CTL0_RFNEIE             BIT(5)                              /*!< enable receive FIFO not empty interrupt and overrun error interrupt (when FIFO is enabled) */
#define USART5_CTL0_TCIE               BIT(6)                              /*!< enable transmission complete interrupt */
#define USART5_CTL0_TBEIE              BIT(7)                              /*!< enable transmitter register empty interrupt (when FIFO is disabled) */
#define USART5_CTL0_TFNFIE             BIT(7)                              /*!< enable transmit FIFO not full interrupt (when FIFO is enabled) */
#define USART5_CTL0_PERRIE             BIT(8)                              /*!< enable parity error interrupt */
#define USART5_CTL0_PM                 BIT(9)                              /*!< parity mode */
#define USART5_CTL0_PCEN               BIT(10)                             /*!< enable parity control */
#define USART5_CTL0_WM                 BIT(11)                             /*!< wakeup method in mute mode */
#define USART5_CTL0_WL0                BIT(12)                             /*!< word length 0 */
#define USART5_CTL0_MEN                BIT(13)                             /*!< enable mute mode */
#define USART5_CTL0_AMIE0              BIT(14)                             /*!< enable address 0 character match interrupt */
#define USART5_CTL0_OVSMOD             BIT(15)                             /*!< oversample mode */
#define USART5_CTL0_DED                BITS(16,20)                         /*!< enable driver deassertion time */
#define USART5_CTL0_DEA                BITS(21,25)                         /*!< enable driver assertion time */
#define USART5_CTL0_RTIE               BIT(26)                             /*!< enable receiver timeout interrupt */
#define USART5_CTL0_EBIE               BIT(27)                             /*!< enable end of block interrupt */
#define USART5_CTL0_WL1                BIT(28)                             /*!< word length 1 */
#define USART5_CTL0_AMIE1              BIT(31)                             /*!< enable address 1 character match interrupt */

/* USART5_CTL1 */
#define USART5_CTL1_AMEN0              BIT(0)                              /*!< enable address 0 match mode */
#define USART5_CTL1_LBEN               BIT(1)                              /*!< enable loopback mode */
#define USART5_CTL1_ADDM0              BIT(4)                              /*!< address 0 detection mode */
#define USART5_CTL1_LBLEN              BIT(5)                              /*!< LIN break frame length */
#define USART5_CTL1_LBDIE              BIT(6)                              /*!< enable LIN break detection interrupt */
#define USART5_CTL1_CLEN               BIT(8)                              /*!< last bit clock pulse */
#define USART5_CTL1_CPH                BIT(9)                              /*!< clock phase */
#define USART5_CTL1_CPL                BIT(10)                             /*!< clock polarity */
#define USART5_CTL1_CKEN               BIT(11)                             /*!< enable ck pin */
#define USART5_CTL1_STB                BITS(12,13)                         /*!< stop bits length */
#define USART5_CTL1_LMEN               BIT(14)                             /*!< enable LIN mode */
#define USART5_CTL1_STRP               BIT(15)                             /*!< swap TX/RX pins */
#define USART5_CTL1_RINV               BIT(16)                             /*!< RX pin level inversion */
#define USART5_CTL1_TINV               BIT(17)                             /*!< TX pin level inversion */
#define USART5_CTL1_DINV               BIT(18)                             /*!< data bit level inversion */
#define USART5_CTL1_MSBF               BIT(19)                             /*!< most significant bit first */
#define USART5_CTL1_RTEN               BIT(23)                             /*!< enable receiver timeout */
#define USART5_CTL1_ADDR0              BITS(24,31)                         /*!< address 0 of the USART terminal */

/* USART5_CTL2 */
#define USART5_CTL2_ERRIE              BIT(0)                              /*!< error interrupt enable in multibuffer communication */
#define USART5_CTL2_IREN               BIT(1)                              /*!< IrDA mode enable */
#define USART5_CTL2_IRLP               BIT(2)                              /*!< IrDA low-power */
#define USART5_CTL2_HDEN               BIT(3)                              /*!< half-duplex enable */
#define USART5_CTL2_NKEN               BIT(4)                              /*!< NACK enable in smartcard mode */
#define USART5_CTL2_SCEN               BIT(5)                              /*!< smartcard mode enable */
#define USART5_CTL2_DENR               BIT(6)                              /*!< DMA enable for reception */
#define USART5_CTL2_DENT               BIT(7)                              /*!< DMA enable for transmission */
#define USART5_CTL2_RTSEN              BIT(8)                              /*!< RTS enable*/
#define USART5_CTL2_CTSEN              BIT(9)                              /*!< CTS enable*/
#define USART5_CTL2_CTSIE              BIT(10)                             /*!< CTS interrupt enable*/
#define USART5_CTL2_OSB                BIT(11)                             /*!< one sample bit mode */
#define USART5_CTL2_OVRD               BIT(12)                             /*!< overrun disable */
#define USART5_CTL2_DDRE               BIT(13)                             /*!< disable DMA on reception error */
#define USART5_CTL2_DEM                BIT(14)                             /*!< Driver enable mode */
#define USART5_CTL2_DEP                BIT(15)                             /*!< Driver enable polarity mode */
#define USART5_CTL2_AMEN1              BIT(16)                             /*!< Match Address Mode Enable 1 */
#define USART5_CTL2_SCRTNUM            BITS(17,19)                         /*!< smartcard auto-retry number */
#define USART5_CTL2_WUM                BITS(20,21)                         /*!< wakeup mode from deep-sleep mode */
#define USART5_CTL2_WUIE               BIT(22)                             /*!< wakeup from deep-sleep mode interrupt enable */
#define USART5_CTL2_ADDM1              BIT(23)                             /*!< Address detection mode */
#define USART5_CTL2_ADDR1              BITS(24,31)                         /*!< Address of the USART terminal */

/* USART5_BAUD */
#define USART5_BAUD_FRADIV             BITS(0,3)                           /*!< fraction of baud-rate divider */
#define USART5_BAUD_INTDIV             BITS(4,19)                          /*!< integer of baud-rate divider */

/* USART5_GP */
#define USART5_GP_PSC                  BITS(0,7)                           /*!< prescaler value for dividing the system clock */
#define USART5_GP_GUAT                 BITS(8,15)                          /*!< guard time value in smartcard mode */

/* USART5_RT */
#define USART5_RT_RT                   BITS(0,23)                          /*!< receiver timeout threshold */
#define USART5_RT_BL                   BITS(24,31)                         /*!< block length */

/* USART5_CMD */
#define USART5_CMD_SBKCMD              BIT(1)                              /*!< send break command */
#define USART5_CMD_MMCMD               BIT(2)                              /*!< mute mode command */
#define USART5_CMD_RXFCMD              BIT(3)                              /*!< receive data flush command */
#define USART5_CMD_TXFCMD              BIT(4)                              /*!< transmit data flush request */

/* USART5_STAT */
#define USART5_STAT_PERR               BIT(0)                              /*!< parity error flag */
#define USART5_STAT_FERR               BIT(1)                              /*!< frame error flag */
#define USART5_STAT_NERR               BIT(2)                              /*!< noise error flag */
#define USART5_STAT_ORERR              BIT(3)                              /*!< overrun error */
#define USART5_STAT_IDLEF              BIT(4)                              /*!< idle line detected flag */
#define USART5_STAT_RBNE               BIT(5)                              /*!< read data buffer not empty(when FIFO is disabled) */
#define USART5_STAT_RFNE               BIT(5)                              /*!< receive FIFO not empty(when FIFO is enabled) */
#define USART5_STAT_TC                 BIT(6)                              /*!< transmission completed */
#define USART5_STAT_TBE                BIT(7)                              /*!< transmit data register empty(when FIFO is disabled) */
#define USART5_STAT_TFNF               BIT(7)                              /*!< transmit FIFO not full(when FIFO is enabled) */
#define USART5_STAT_LBDF               BIT(8)                              /*!< LIN break detected flag */
#define USART5_STAT_CTSF               BIT(9)                              /*!< CTS change flag */
#define USART5_STAT_CTS                BIT(10)                             /*!< CTS level */
#define USART5_STAT_RTF                BIT(11)                             /*!< receiver timeout flag */
#define USART5_STAT_EBF                BIT(12)                             /*!< end of block flag */
#define USART5_STAT_AMF1               BIT(13)                             /*!< address 1 character match flag */
#define USART5_STAT_BSY                BIT(16)                             /*!< busy flag */
#define USART5_STAT_AMF0               BIT(17)                             /*!< address 0 character match flag */
#define USART5_STAT_SBF                BIT(18)                             /*!< send break flag */
#define USART5_STAT_RWU                BIT(19)                             /*!< receiver wakeup from mute mode */
#define USART5_STAT_WUF                BIT(20)                             /*!< wakeup from deep-sleep mode flag */
#define USART5_STAT_TEA                BIT(21)                             /*!< transmit enable acknowledge flag */
#define USART5_STAT_REA                BIT(22)                             /*!< receive enable acknowledge flag */

/* USART5_INTC */
#define USART5_INTC_PEC                BIT(0)                              /*!< parity error clear */
#define USART5_INTC_FEC                BIT(1)                              /*!< frame error flag clear */
#define USART5_INTC_NEC                BIT(2)                              /*!< noise detected clear */
#define USART5_INTC_OREC               BIT(3)                              /*!< overrun error clear */
#define USART5_INTC_IDLEC              BIT(4)                              /*!< idle line detected clear */
#define USART5_INTC_TCC                BIT(6)                              /*!< transmission complete clear */
#define USART5_INTC_LBDC               BIT(8)                              /*!< LIN break detected clear */
#define USART5_INTC_CTSC               BIT(9)                              /*!< clear CTS change */
#define USART5_INTC_RTC                BIT(11)                             /*!< receiver timeout clear */
#define USART5_INTC_EBC                BIT(12)                             /*!< end of timeout clear */
#define USART5_INTC_AMC1               BIT(16)                             /*!< address1 match clear */
#define USART5_INTC_AMC0               BIT(17)                             /*!< address0 match clear */
#define USART5_INTC_WUC                BIT(20)                             /*!< wakeup from deep-sleep mode clear */

/* USART5_RDATA */
#define USART5_RDATA_RDATA             BITS(0,8)                           /*!< receive data value */

/* USART5_TDATA */
#define USART5_TDATA_TDATA             BITS(0,8)                           /*!< transmit data value */

/* USART5_CHC */
#define USART5_CHC_HCM                 BIT(0)                              /*!< Hardware flow control coherence mode */
#define USART5_CHC_EPERR               BIT(8)                              /*!< early parity error flag */

/* USART5_FCS */
#define USART5_FCS_ELNACK              BIT(0)                              /*!< early NACK when smartcard mode is selected */
#define USART5_FCS_RFCNT3_4            BITS(1,2)                           /*!< receive FIFO counter number RFCNT[4:3] */
#define USART5_FCS_RFT                 BIT(4)                              /*!< receive FIFO threshold flag */
#define USART5_FCS_TFT                 BIT(5)                              /*!< transmit FIFO threshold flag */
#define USART5_FCS_TFE                 BIT(6)                              /*!< transmit FIFO empty flag */
#define USART5_FCS_TFF                 BIT(7)                              /*!< transmit FIFO full flag */
#define USART5_FCS_FEN                 BIT(8)                              /*!< enable FIFO */
#define USART5_FCS_RFFIE               BIT(9)                              /*!< enable receive FIFO full interrupt */
#define USART5_FCS_RFE                 BIT(10)                             /*!< receive FIFO empty flag */
#define USART5_FCS_RFF                 BIT(11)                             /*!< receive FIFO full flag */
#define USART5_FCS_RFCNT0_2            BITS(12,14)                         /*!< receive FIFO counter number RFCNT[2:0] */
#define USART5_FCS_RFFIF               BIT(15)                             /*!< receive FIFO full interrupt flag */
#define USART5_FCS_RFTCFG              BITS(16,18)                         /*!< receive FIFO threshold configuration */
#define USART5_FCS_TFTCFG              BITS(19,21)                         /*!< transmit FIFO threshold configuration */
#define USART5_FCS_RFTIF               BIT(22)                             /*!< receive FIFO threshold interrupt flag */
#define USART5_FCS_TFEIF               BIT(24)                             /*!< transmit FIFO empty interrupt flag */
#define USART5_FCS_TFTIF               BIT(25)                             /*!< transmit FIFO threshold interrupt flag */
#define USART5_FCS_TFEC                BIT(26)                             /*!< clear transmit FIFO empty flag */
#define USART5_FCS_RFTIE               BIT(27)                             /*!< enable receive FIFO threshold interrupt */
#define USART5_FCS_TFTIE               BIT(29)                             /*!< enable transmit FIFO threshold interrupt */
#define USART5_FCS_TFEIE               BIT(31)                             /*!< enable transmit FIFO empty interrupt */

/* USARTx(x=0,1,2,5)/UARTx(x=3,4) constants definitions */
/* define the USART bit position and its register index offset */
#define USART_REGIDX_BIT(regidx, bitpos)    (((uint32_t)(regidx) << 6) | (uint32_t)(bitpos))
#define USART_REG_VAL(usartx, offset)       (REG32((usartx) + (((uint32_t)(offset) & 0xFFFFU) >> 6)))
#define USART_BIT_POS(val)                  ((uint32_t)(val) & 0x1FU)
#define USART_REGIDX_BIT2(regidx, bitpos, regidx2, bitpos2)   (((uint32_t)(regidx2) << 22) | (uint32_t)((bitpos2) << 16)\
                                                              | (((uint32_t)(regidx) << 6) | (uint32_t)(bitpos)))
#define USART_REG_VAL2(usartx, offset)      (REG32((usartx) + ((uint32_t)(offset) >> 22)))
#define USART_BIT_POS2(val)                 (((uint32_t)(val) & 0x1F0000U) >> 16)

/* USART register offset */
/* USARTx(x=0,1,2)/UARTx(x=3,4) register offset */
#define USART_STAT0_REG_OFFSET         0x00000000U                         /*!< STAT0 register offset */
#define USART_STAT1_REG_OFFSET         0x00000088U                         /*!< STAT1 register offset */
#define USART_CTL0_REG_OFFSET          0x0000000CU                         /*!< CTL0 register offset */
#define USART_CTL1_REG_OFFSET          0x00000010U                         /*!< CTL1 register offset */
#define USART_CTL2_REG_OFFSET          0x00000014U                         /*!< CTL2 register offset */
#define USART_CTL3_REG_OFFSET          0x00000080U                         /*!< CTL3 register offset */
#define USART_CHC_REG_OFFSET           0x000000C0U                         /*!< CHC register offset */

/* USART5 register offset */
#define USART5_CTL0_REG_OFFSET         0x00000000U                         /*!< CTL0 register offset */
#define USART5_CTL1_REG_OFFSET         0x00000004U                         /*!< CTL1 register offset */
#define USART5_CTL2_REG_OFFSET         0x00000008U                         /*!< CTL2 register offset */
#define USART5_STAT_REG_OFFSET         0x0000001CU                         /*!< STAT register offset */
#define USART5_CHC_REG_OFFSET          0x000000C0U                         /*!< CHC register offset */
#define USART5_FCS_REG_OFFSET          0x000000D0U                         /*!< FCS register offset */

/* USART flag definitions */
/* USARTx(x=0,1,2)/UARTx(x=3,4) flags */
typedef enum {
    /* flags in STAT0 register */
    USART_FLAG_CTS = USART_REGIDX_BIT(USART_STAT0_REG_OFFSET, 9U),         /*!< CTS change flag */
    USART_FLAG_LBD = USART_REGIDX_BIT(USART_STAT0_REG_OFFSET, 8U),         /*!< LIN break detected flag */
    USART_FLAG_TBE = USART_REGIDX_BIT(USART_STAT0_REG_OFFSET, 7U),         /*!< transmit data buffer empty */
    USART_FLAG_TC = USART_REGIDX_BIT(USART_STAT0_REG_OFFSET, 6U),          /*!< transmission complete */
    USART_FLAG_RBNE = USART_REGIDX_BIT(USART_STAT0_REG_OFFSET, 5U),        /*!< read data buffer not empty */
    USART_FLAG_IDLE = USART_REGIDX_BIT(USART_STAT0_REG_OFFSET, 4U),        /*!< IDLE frame detected flag */
    USART_FLAG_ORERR = USART_REGIDX_BIT(USART_STAT0_REG_OFFSET, 3U),       /*!< overrun error flag*/
    USART_FLAG_NERR = USART_REGIDX_BIT(USART_STAT0_REG_OFFSET, 2U),        /*!< noise error flag */
    USART_FLAG_FERR = USART_REGIDX_BIT(USART_STAT0_REG_OFFSET, 1U),        /*!< frame error flag */
    USART_FLAG_PERR = USART_REGIDX_BIT(USART_STAT0_REG_OFFSET, 0U),        /*!< parity error flag */
    /* flags in STAT1 register */
    USART_FLAG_BSY = USART_REGIDX_BIT(USART_STAT1_REG_OFFSET, 16U),        /*!< busy flag */
    USART_FLAG_EBF = USART_REGIDX_BIT(USART_STAT1_REG_OFFSET, 12U),        /*!< end of block flag */
    USART_FLAG_RTF = USART_REGIDX_BIT(USART_STAT1_REG_OFFSET, 11U),        /*!< receiver timeout flag */
    /* flags in CHC register */
    USART_FLAG_EPERR = USART_REGIDX_BIT(USART_CHC_REG_OFFSET, 8U)          /*!< collision detected flag */
} usart_flag_enum;

/* USART5 flags */
typedef enum {
    /* flags in STAT register */
    USART5_FLAG_REA = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 22U),       /*!< receive enable acknowledge flag */
    USART5_FLAG_TEA = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 21U),       /*!< transmit enable acknowledge flag */
    USART5_FLAG_WU = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 20U),        /*!< wakeup from Deep-sleep mode flag */
    USART5_FLAG_RWU = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 19U),       /*!< receiver wakeup from mute mode */
    USART5_FLAG_SB = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 18U),        /*!< send break flag */
    USART5_FLAG_AM0 = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 17U),       /*!< ADDR0 match flag */
    USART5_FLAG_BSY = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 16U),       /*!< busy flag */
    USART5_FLAG_AM1 = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 13U),       /*!< ADDR1 match flag */
    USART5_FLAG_EB = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 12U),        /*!< end of block flag */
    USART5_FLAG_RT = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 11U),        /*!< receiver timeout flag */
    USART5_FLAG_CTS = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 9U),        /*!< LIN break detected flag */
    USART5_FLAG_CTSF = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 9U),       /*!< CTS change flag */
    USART5_FLAG_LBD = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 8U),        /*!< LIN break detected flag */
    USART5_FLAG_TBE = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 7U),        /*!< transmit data buffer empty */
    USART5_FLAG_TFNF = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 7U),       /*!< transmit FIFO not full(when FIFO is enabled) */
    USART5_FLAG_TC = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 6U),         /*!< transmission complete */
    USART5_FLAG_RBNE = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 5U),       /*!< read data buffer not empty */
    USART5_FLAG_RFNE = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 5U),       /*!< receive FIFO not empty(when FIFO is enabled) */
    USART5_FLAG_IDLE = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 4U),       /*!< IDLE line detected flag */
    USART5_FLAG_ORERR = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 3U),      /*!< overrun error */
    USART5_FLAG_NERR = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 2U),       /*!< noise error flag */
    USART5_FLAG_FERR = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 1U),       /*!< frame error flag */
    USART5_FLAG_PERR = USART_REGIDX_BIT(USART5_STAT_REG_OFFSET, 0U),       /*!< parity error flag */
    /* flags in CHC register */
    USART5_FLAG_EPERR = USART_REGIDX_BIT(USART5_CHC_REG_OFFSET, 8U),       /*!< early parity error flag */
    /* flags in FCS register */
    USART5_FLAG_RFF = USART_REGIDX_BIT(USART5_FCS_REG_OFFSET, 11U),        /*!< receive FIFO full flag */
    USART5_FLAG_RFE = USART_REGIDX_BIT(USART5_FCS_REG_OFFSET, 10U),        /*!< receive FIFO empty flag */
    USART5_FLAG_TFF = USART_REGIDX_BIT(USART5_FCS_REG_OFFSET, 7U),         /*!< transmit FIFO full flag */
    USART5_FLAG_TFE = USART_REGIDX_BIT(USART5_FCS_REG_OFFSET, 6U),         /*!< transmit FIFO empty flag */
    USART5_FLAG_TFT = USART_REGIDX_BIT(USART5_FCS_REG_OFFSET, 5U),         /*!< transmit FIFO threshold reach flag */
    USART5_FLAG_RFT = USART_REGIDX_BIT(USART5_FCS_REG_OFFSET, 4U)          /*!< receive FIFO threshold reach flag */
} usart5_flag_enum;

/* USART interrupt enable or disable */
/* USARTx(x=0,1,2)/UARTx(x=3,4) interrupt enable or disable */
typedef enum {
    /* interrupt in CTL0 register */
    USART_INT_PERR = USART_REGIDX_BIT(USART_CTL0_REG_OFFSET, 8U),          /*!< parity error interrupt */
    USART_INT_TBE = USART_REGIDX_BIT(USART_CTL0_REG_OFFSET, 7U),           /*!< transmitter buffer empty interrupt */
    USART_INT_TC = USART_REGIDX_BIT(USART_CTL0_REG_OFFSET, 6U),            /*!< transmission complete interrupt */
    USART_INT_RBNE = USART_REGIDX_BIT(USART_CTL0_REG_OFFSET, 5U),          /*!< read data buffer not empty interrupt and overrun error interrupt */
    USART_INT_IDLE = USART_REGIDX_BIT(USART_CTL0_REG_OFFSET, 4U),          /*!< IDLE line detected interrupt */
    /* interrupt in CTL1 register */
    USART_INT_LBD = USART_REGIDX_BIT(USART_CTL1_REG_OFFSET, 6U),           /*!< LIN break detected interrupt */
    /* interrupt in CTL2 register */
    USART_INT_CTS = USART_REGIDX_BIT(USART_CTL2_REG_OFFSET, 10U),          /*!< CTS interrupt */
    USART_INT_ERR = USART_REGIDX_BIT(USART_CTL2_REG_OFFSET, 0U),           /*!< error interrupt */
    /* interrupt in CTL3 register */
    USART_INT_EBF = USART_REGIDX_BIT(USART_CTL3_REG_OFFSET, 5U),           /*!< interrupt enable bit of end of block event */
    USART_INT_RTF = USART_REGIDX_BIT(USART_CTL3_REG_OFFSET, 4U),           /*!< interrupt enable bit of receive timeout event */
} usart_interrupt_enum;

/* USART5 interrupt enable or disable */
typedef enum {
    /* interrupt in CTL0 register */
    USART5_INT_AM1 = USART_REGIDX_BIT(USART5_CTL0_REG_OFFSET, 31U),        /*!< address 1 match interrupt */
    USART5_INT_EB = USART_REGIDX_BIT(USART5_CTL0_REG_OFFSET, 27U),         /*!< end of block interrupt */
    USART5_INT_RT = USART_REGIDX_BIT(USART5_CTL0_REG_OFFSET, 26U),         /*!< receiver timeout interrupt */
    USART5_INT_AM0 = USART_REGIDX_BIT(USART5_CTL0_REG_OFFSET, 14U),        /*!< address 0 match interrupt */
    USART5_INT_PERR = USART_REGIDX_BIT(USART5_CTL0_REG_OFFSET, 8U),        /*!< parity error interrupt */
    USART5_INT_TBE = USART_REGIDX_BIT(USART5_CTL0_REG_OFFSET, 7U),         /*!< transmitter buffer empty interrupt(when FIFO is disabled) */
    USART5_INT_TFNF = USART_REGIDX_BIT(USART5_CTL0_REG_OFFSET, 7U),        /*!< transmit FIFO not full interrupt(when FIFO is enabled) */
    USART5_INT_TC = USART_REGIDX_BIT(USART5_CTL0_REG_OFFSET, 6U),          /*!< transmission complete interrupt */
    USART5_INT_RBNE = USART_REGIDX_BIT(USART5_CTL0_REG_OFFSET, 5U),        /*!< read data buffer not empty interrupt and overrun error interrupt(when FIFO is disabled) */
    USART5_INT_RFNE = USART_REGIDX_BIT(USART5_CTL0_REG_OFFSET, 5U),        /*!< receive FIFO not empty interrupt and overrun error interrupt(when FIFO is enabled) */
    USART5_INT_IDLE = USART_REGIDX_BIT(USART5_CTL0_REG_OFFSET, 4U),        /*!< IDLE line detected interrupt */
    /* interrupt in CTL1 register */
    USART5_INT_LBD = USART_REGIDX_BIT(USART5_CTL1_REG_OFFSET, 6U),         /*!< LIN break detected interrupt */
    /* interrupt in CTL2 register */
    USART5_INT_WU = USART_REGIDX_BIT(USART5_CTL2_REG_OFFSET, 22U),         /*!< wakeup from deep-sleep mode interrupt */
    USART5_INT_CTS = USART_REGIDX_BIT(USART5_CTL2_REG_OFFSET, 10U),        /*!< CTS interrupt */
    USART5_INT_ERR = USART_REGIDX_BIT(USART5_CTL2_REG_OFFSET, 0U),         /*!< error interrupt */
    /* interrupt in FCS register */
    USART5_INT_TFE = USART_REGIDX_BIT(USART5_FCS_REG_OFFSET, 31U),         /*!< transmit FIFO empty interrupt */
    USART5_INT_TFT = USART_REGIDX_BIT(USART5_FCS_REG_OFFSET, 29U),         /*!< transmit FIFO threshold interrupt */
    USART5_INT_RFT = USART_REGIDX_BIT(USART5_FCS_REG_OFFSET, 27U),         /*!< receive FIFO threshold interrupt */
    USART5_INT_RFF = USART_REGIDX_BIT(USART5_FCS_REG_OFFSET, 9U)           /*!< receive FIFO full interrupt */
} usart5_interrupt_enum;

/* USART interrupt flags */
/* USARTx(x=0,1,2)/UARTx(x=3,4) interrupt flags */
typedef enum {
    /* interrupt flags in CTL0 register */
    USART_INT_FLAG_PERR = USART_REGIDX_BIT2(USART_CTL0_REG_OFFSET, 8U, USART_STAT0_REG_OFFSET, 0U),        /*!< parity error interrupt and flag */
    USART_INT_FLAG_TBE = USART_REGIDX_BIT2(USART_CTL0_REG_OFFSET, 7U, USART_STAT0_REG_OFFSET, 7U),         /*!< transmitter buffer empty interrupt and flag */
    USART_INT_FLAG_TC = USART_REGIDX_BIT2(USART_CTL0_REG_OFFSET, 6U, USART_STAT0_REG_OFFSET, 6U),          /*!< transmission complete interrupt and flag */
    USART_INT_FLAG_RBNE = USART_REGIDX_BIT2(USART_CTL0_REG_OFFSET, 5U, USART_STAT0_REG_OFFSET, 5U),        /*!< read data buffer not empty interrupt and flag */
    USART_INT_FLAG_RBNE_ORERR = USART_REGIDX_BIT2(USART_CTL0_REG_OFFSET, 5U, USART_STAT0_REG_OFFSET, 3U),  /*!< read data buffer not empty interrupt and overrun error flag */
    USART_INT_FLAG_IDLE = USART_REGIDX_BIT2(USART_CTL0_REG_OFFSET, 4U, USART_STAT0_REG_OFFSET, 4U),        /*!< IDLE line detected interrupt and flag */
    /* interrupt flags in CTL1 register */
    USART_INT_FLAG_LBD = USART_REGIDX_BIT2(USART_CTL1_REG_OFFSET, 6U, USART_STAT0_REG_OFFSET, 8U),         /*!< LIN break detected interrupt and flag */
    /* interrupt flags in CTL2 register */
    USART_INT_FLAG_CTS = USART_REGIDX_BIT2(USART_CTL2_REG_OFFSET, 10U, USART_STAT0_REG_OFFSET, 9U),        /*!< CTS interrupt and flag */
    USART_INT_FLAG_ERR_ORERR = USART_REGIDX_BIT2(USART_CTL2_REG_OFFSET, 0U, USART_STAT0_REG_OFFSET, 3U),   /*!< error interrupt and overrun error */
    USART_INT_FLAG_ERR_NERR = USART_REGIDX_BIT2(USART_CTL2_REG_OFFSET, 0U, USART_STAT0_REG_OFFSET, 2U),    /*!< error interrupt and noise error flag */
    USART_INT_FLAG_ERR_FERR = USART_REGIDX_BIT2(USART_CTL2_REG_OFFSET, 0U, USART_STAT0_REG_OFFSET, 1U),    /*!< error interrupt and frame error flag */
    /* interrupt flags in CTL3 register */
    USART_INT_FLAG_EBF = USART_REGIDX_BIT2(USART_CTL3_REG_OFFSET, 5U, USART_STAT1_REG_OFFSET, 12U),        /*!< interrupt enable bit of end of block event and flag */
    USART_INT_FLAG_RTF = USART_REGIDX_BIT2(USART_CTL3_REG_OFFSET, 4U, USART_STAT1_REG_OFFSET, 11U),        /*!< interrupt enable bit of receive timeout event and flag */
} usart_interrupt_flag_enum;

/* USART5 interrupt flags */
typedef enum {
    /* interrupt flags in CTL0 register */
    USART5_INT_FLAG_AM1 = USART_REGIDX_BIT2(USART5_CTL0_REG_OFFSET, 31U, USART5_STAT_REG_OFFSET, 13U),       /*!< address match interrupt and flag */
    USART5_INT_FLAG_EB = USART_REGIDX_BIT2(USART5_CTL0_REG_OFFSET, 27U, USART5_STAT_REG_OFFSET, 12U),       /*!< end of block interrupt and flag */
    USART5_INT_FLAG_RT = USART_REGIDX_BIT2(USART5_CTL0_REG_OFFSET, 26U, USART5_STAT_REG_OFFSET, 11U),       /*!< receiver timeout interrupt and flag */
    USART5_INT_FLAG_AM0 = USART_REGIDX_BIT2(USART5_CTL0_REG_OFFSET, 14U, USART5_STAT_REG_OFFSET, 17U),      /*!< address 0 match interrupt and flag */
    USART5_INT_FLAG_PERR = USART_REGIDX_BIT2(USART5_CTL0_REG_OFFSET, 8U, USART5_STAT_REG_OFFSET, 0U),       /*!< parity error interrupt and flag */
    USART5_INT_FLAG_TBE = USART_REGIDX_BIT2(USART5_CTL0_REG_OFFSET, 7U, USART5_STAT_REG_OFFSET, 7U),        /*!< transmitter buffer empty interrupt and flag */
    USART5_INT_FLAG_TFNF = USART_REGIDX_BIT2(USART5_CTL0_REG_OFFSET, 7U, USART5_STAT_REG_OFFSET, 7U),       /*!< transmit FIFO not full interrupt and flag(when FIFO is enabled) */
    USART5_INT_FLAG_TC = USART_REGIDX_BIT2(USART5_CTL0_REG_OFFSET, 6U, USART5_STAT_REG_OFFSET, 6U),         /*!< transmission complete interrupt and flag */
    USART5_INT_FLAG_RBNE = USART_REGIDX_BIT2(USART5_CTL0_REG_OFFSET, 5U, USART5_STAT_REG_OFFSET, 5U),       /*!< read data buffer not empty interrupt and flag */
    USART5_INT_FLAG_RFNE = USART_REGIDX_BIT2(USART5_CTL0_REG_OFFSET, 5U, USART5_STAT_REG_OFFSET, 5U),       /*!< receive FIFO not empty interrupt and flag(when FIFO is enabled) */
    USART5_INT_FLAG_RBNE_ORERR = USART_REGIDX_BIT2(USART5_CTL0_REG_OFFSET, 5U, USART5_STAT_REG_OFFSET, 3U), /*!< read data buffer not empty interrupt and overrun error flag */
    USART5_INT_FLAG_RFNE_ORERR = USART_REGIDX_BIT2(USART5_CTL0_REG_OFFSET, 5U, USART5_STAT_REG_OFFSET, 3U), /*!< receive FIFO not empty interrupt and overrun error flag(when FIFO is enabled) */
    USART5_INT_FLAG_IDLE = USART_REGIDX_BIT2(USART5_CTL0_REG_OFFSET, 4U, USART5_STAT_REG_OFFSET, 4U),       /*!< IDLE line detected interrupt and flag */
    /* interrupt flags in CTL1 register */
    USART5_INT_FLAG_LBD = USART_REGIDX_BIT2(USART5_CTL1_REG_OFFSET, 6U, USART5_STAT_REG_OFFSET, 8U),        /*!< LIN break detected interrupt and flag */
    /* interrupt flags in CTL2 register */
    USART5_INT_FLAG_WU = USART_REGIDX_BIT2(USART5_CTL2_REG_OFFSET, 22U, USART5_STAT_REG_OFFSET, 20U),       /*!< wakeup from deep-sleep mode interrupt and flag */
    USART5_INT_FLAG_CTS = USART_REGIDX_BIT2(USART5_CTL2_REG_OFFSET, 10U, USART5_STAT_REG_OFFSET, 9U),       /*!< CTS interrupt and flag */
    USART5_INT_FLAG_ERR_NERR = USART_REGIDX_BIT2(USART5_CTL2_REG_OFFSET, 0U, USART5_STAT_REG_OFFSET, 2U),   /*!< error interrupt and noise error flag */
    USART5_INT_FLAG_ERR_ORERR = USART_REGIDX_BIT2(USART5_CTL2_REG_OFFSET, 0U, USART5_STAT_REG_OFFSET, 3U),  /*!< error interrupt and overrun error flag */
    USART5_INT_FLAG_ERR_FERR = USART_REGIDX_BIT2(USART5_CTL2_REG_OFFSET, 0U, USART5_STAT_REG_OFFSET, 1U),   /*!< error interrupt and frame error flag */
    /* interrupt flags in FCS register */
    USART5_INT_FLAG_TFT = USART_REGIDX_BIT2(USART5_FCS_REG_OFFSET, 29U, USART5_FCS_REG_OFFSET, 25U),        /*!< transmit FIFO threshold reach interrupt and flag */
    USART5_INT_FLAG_TFE = USART_REGIDX_BIT2(USART5_FCS_REG_OFFSET, 31U, USART5_FCS_REG_OFFSET, 24U),        /*!< transmit FIFO empty interrupt and flag */
    USART5_INT_FLAG_RFT = USART_REGIDX_BIT2(USART5_FCS_REG_OFFSET, 27U, USART5_FCS_REG_OFFSET, 22U),        /*!< receive FIFO threshold reach interrupt and flag */
    USART5_INT_FLAG_RFF = USART_REGIDX_BIT2(USART5_FCS_REG_OFFSET, 9U, USART5_FCS_REG_OFFSET, 15U)          /*!< receive FIFO full interrupt and flag */
} usart5_interrupt_flag_enum;

/* configure USART invert */
/* USARTx(x=0,1,2)/UARTx(x=3,4) invert configure */
typedef enum {
    /* data bit level inversion */
    USART_DINV_ENABLE,                                                     /*!< data bit level inversion */
    USART_DINV_DISABLE,                                                    /*!< data bit level not inversion */
    /* TX pin level inversion */
    USART_TXPIN_ENABLE,                                                    /*!< TX pin level inversion */
    USART_TXPIN_DISABLE,                                                   /*!< TX pin level not inversion */
    /* RX pin level inversion */
    USART_RXPIN_ENABLE,                                                    /*!< RX pin level inversion */
    USART_RXPIN_DISABLE                                                    /*!< RX pin level not inversion */
} usart_invert_enum;

/* USART5 invert configure */
typedef enum {
    /* data bit level inversion */
    USART5_DINV_ENABLE,                                                 /*!< data bit level inversion */
    USART5_DINV_DISABLE,                                                /*!< data bit level not inversion */
    /* TX pin level inversion */
    USART5_TXPIN_ENABLE,                                                /*!< TX pin level inversion */
    USART5_TXPIN_DISABLE,                                               /*!< TX pin level not inversion */
    /* RX pin level inversion */
    USART5_RXPIN_ENABLE,                                                /*!< RX pin level inversion */
    USART5_RXPIN_DISABLE,                                               /*!< RX pin level not inversion */
    /* swap TX/RX pins */
    USART5_SWAP_ENABLE,                                                 /*!< swap TX/RX pins */
    USART5_SWAP_DISABLE                                                 /*!< not swap TX/RX pins */
} usart5_invert_enum;

/* USART bits configure */
/* USARTx(x=0,1,2,5)/UARTx(X=3,4) bits configure*/
/* USART receiver configure */
#define CTL0_REN(regval)              (BIT(2) & ((uint32_t)(regval) << 2))
#define USART_RECEIVE_ENABLE          CTL0_REN(1)                      /*!< enable receiver */
#define USART_RECEIVE_DISABLE         CTL0_REN(0)                      /*!< disable receiver */

/* USART transmitter configure */
#define CTL0_TEN(regval)              (BIT(3) & ((uint32_t)(regval) << 3))
#define USART_TRANSMIT_ENABLE         CTL0_TEN(1)                      /*!< enable transmitter */
#define USART_TRANSMIT_DISABLE        CTL0_TEN(0)                      /*!< disable transmitter */

/* USART parity bits definitions */
#define CTL0_PM(regval)               (BITS(9,10) & ((uint32_t)(regval) << 9))
#define USART_PM_NONE                 CTL0_PM(0)                       /*!< no parity */
#define USART_PM_EVEN                 CTL0_PM(2)                       /*!< even parity */
#define USART_PM_ODD                  CTL0_PM(3)                       /*!< odd parity */

/* USART wakeup method in mute mode */
#define CTL0_WM(regval)               (BIT(11) & ((uint32_t)(regval) << 11))
#define USART_WM_IDLE                 CTL0_WM(0)                       /*!< idle Line */
#define USART_WM_ADDR                 CTL0_WM(1)                       /*!< address mask */

/* USART oversampling mode definitions */
#define CTL0_OVSMOD(regval)           (BIT(15) & ((uint32_t)(regval) << 15))
#define USART_OVSMOD_16               CTL0_OVSMOD(0)                  /*!< oversampling by 16 */
#define USART_OVSMOD_8                CTL0_OVSMOD(1)                  /*!< oversampling by 8 */

/* USART stop bits definitions */
#define CTL1_STB(regval)              (BITS(12,13) & ((uint32_t)(regval) << 12))
#define USART_STB_1BIT                CTL1_STB(0)                     /*!< 1 bit */
#define USART_STB_0_5BIT              CTL1_STB(1)                     /*!< 0.5 bit */
#define USART_STB_2BIT                CTL1_STB(2)                     /*!< 2 bits */
#define USART_STB_1_5BIT              CTL1_STB(3)                     /*!< 1.5 bits */

/* USART LIN break frame length */
#define CTL1_LBLEN(regval)            (BIT(5) & ((uint32_t)(regval) << 5))
#define USART_LBLEN_10B               CTL1_LBLEN(0)                   /*!< 10 bits break detection */
#define USART_LBLEN_11B               CTL1_LBLEN(1)                   /*!< 11 bits break detection */

/* USART CK length */
#define CTL1_CLEN(regval)             (BIT(8) & ((uint32_t)(regval) << 8))
#define USART_CLEN_NONE               CTL1_CLEN(0)                    /*!< there are 7 CK pulses for an 8 bit frame and 8 CK pulses for a 9 bit frame */
#define USART_CLEN_EN                 CTL1_CLEN(1)                    /*!< there are 8 CK pulses for an 8 bit frame and 9 CK pulses for a 9 bit frame */

/* USART clock phase */
#define CTL1_CPH(regval)              (BIT(9) & ((uint32_t)(regval) << 9))
#define USART_CPH_1CK                 CTL1_CPH(0)                     /*!< first clock transition is the first data capture edge */
#define USART_CPH_2CK                 CTL1_CPH(1)                     /*!< second clock transition is the first data capture edge */

/* USART clock polarity */
#define CTL1_CPL(regval)              (BIT(10) & ((uint32_t)(regval) << 10))
#define USART_CPL_LOW                 CTL1_CPL(0)                     /*!< steady low value on CK pin */
#define USART_CPL_HIGH                CTL1_CPL(1)                     /*!< steady high value on CK pin */

/* USART IrDA low-power enable */
#define CTL2_IRLP(regval)             (BIT(2) & ((uint32_t)(regval) << 2))
#define USART_IRLP_LOW                CTL2_IRLP(1)                    /*!< low-power */
#define USART_IRLP_NORMAL             CTL2_IRLP(0)                    /*!< normal */

/* USART DMA request for receive configure */
#define CTL2_DENR(regval)    (BIT(6) & ((uint32_t)(regval) << 6))
#define USART_RECEIVE_DMA_ENABLE      CTL2_DENR(1)                    /* enable DMA request for reception */
#define USART_RECEIVE_DMA_DISABLE     CTL2_DENR(0)                    /* disable DMA request for reception */

/* USART DMA request for transmission configure */
#define CTL2_DENT(regval)   (BIT(7) & ((uint32_t)(regval) << 7))
#define USART_TRANSMIT_DMA_ENABLE     CTL2_DENT(1)                    /* enable DMA request for transmission */
#define USART_TRANSMIT_DMA_DISABLE    CTL2_DENT(0)                    /* disable DMA request for transmission */

/* USART RTS hardware flow control configure */
#define CTL2_RTSEN(regval)            (BIT(8) & ((uint32_t)(regval) << 8))
#define USART_RTS_ENABLE              CTL2_RTSEN(1)                   /*!< enable RTS  */
#define USART_RTS_DISABLE             CTL2_RTSEN(0)                   /*!< disable RTS */

/* USART CTS hardware flow control configure */
#define CTL2_CTSEN(regval)            (BIT(9) & ((uint32_t)(regval) << 9))
#define USART_CTS_ENABLE              CTL2_CTSEN(1)                   /*!< enable CTS */
#define USART_CTS_DISABLE             CTL2_CTSEN(0)                   /*!< disable CTS  */

/* USART one sample bit method configure */
#define CTL2_OSB(regval)              (BIT(11) & ((uint32_t)(regval) << 11))
#define USART_OSB_1BIT                CTL2_OSB(1)                     /*!< 1 sample bit */
#define USART_OSB_3BIT                CTL2_OSB(0)                     /*!< 3 sample bits */

/* USART hardware flow control coherence mode */
#define CHC_HCM(regval)               (BIT(0) & ((uint32_t)(regval) << 0))
#define USART_HCM_NONE                CHC_HCM(0)                      /*!< nRTS signal equals to the rxne status register */
#define USART_HCM_EN                  CHC_HCM(1)                      /*!< nRTS signal is set when the last data bit has been sampled */

/* USARTx(x=0,1,2)/UARTx(x=3,4) bits configure*/
/* USART word length definitions */
#define CTL0_WL(regval)               (BIT(12) & ((uint32_t)(regval) << 12))
#define USART_WL_8BIT                 CTL0_WL(0)                      /*!< 8 bits */
#define USART_WL_9BIT                 CTL0_WL(1)                      /*!< 9 bits */

/* USART infrared modulation output polarity selection*/
#define IMCTL_OPSEL(regval)           (BIT(1) & ((uint32_t)(regval) << 1))
#define  USART_IM_OPSEL_POSITIVE      IMCTL_OPSEL(0)
#define  USART_IM_OPSEL_NEGATIVE      IMCTL_OPSEL(1)

/* USART infrared modulation waveform duty cycle set*/
#define IMPW_WFCFG(regval)            (BITS(0,1) & ((uint32_t)(regval) << 0))
#define  USART_IM_DUTY_50_PERCENT     IMPW_WFCFG(0)
#define  USART_IM_DUTY_25_PERCENT     IMPW_WFCFG(1)
#define  USART_IM_DUTY_12_1_PERCENT   IMPW_WFCFG(2)
#define  USART_IM_DUTY_6_25_PERCENT   IMPW_WFCFG(3)

/* USART data is transmitted/received with the LSB/MSB first */
#define CTL3_MSBF(regval)             (BIT(11) & ((uint32_t)(regval) << 11))
#define USART_MSBF_LSB                CTL3_MSBF(0)                   /*!< LSB first */
#define USART_MSBF_MSB                CTL3_MSBF(1)                   /*!< MSB first */

/* break frame coherence mode */
#define CHC_BCM(regval)               (BIT(2) & ((uint32_t)(regval) << 2))
#define USART_BCM_NONE                CHC_BCM(0)                     /*!< no parity error is detected */
#define USART_BCM_EN                  CHC_BCM(1)                     /*!< parity error is detected */

/* USART parity check coherence mode */
#define CHC_PCM(regval)               (BIT(1) & ((uint32_t)(regval) << 1))
#define USART_PCM_NONE                CHC_PCM(0)                     /*!< not check parity */
#define USART_PCM_EN                  CHC_PCM(1)                     /*!< check the parity */

/* USART5 bits configure */
/* USART5 word length definitions */
#define USART5_CTL0_WL(regval1, regval2)     ((BIT(28) & ((uint32_t)(regval1) << 28)) | (BIT(12) & ((uint32_t)(regval2) << 12)))
#define USART5_WL_8BIT                USART5_CTL0_WL(0, 0)           /*!< 8 bits */
#define USART5_WL_9BIT                USART5_CTL0_WL(0, 1)           /*!< 9 bits */
#define USART5_WL_7BIT                USART5_CTL0_WL(1, 0)           /*!< 7 bits */
#define USART5_WL_10BIT               USART5_CTL0_WL(1, 1)           /*!< 10 bits */

/* USART last bit clock pulse */
#define CTL1_CLEN(regval)             (BIT(8) & ((uint32_t)(regval) << 8))
#define USART5_CLEN_NONE              CTL1_CLEN(0)                   /*!< clock pulse of the last data bit (MSB) is not output to the CK pin */
#define USART5_CLEN_EN                CTL1_CLEN(1)                   /*!< clock pulse of the last data bit (MSB) is output to the CK pin */

/* USART5 data is transmitted/received with the LSB/MSB first */
#define CTL1_MSBF(regval)             (BIT(19) & ((uint32_t)(regval) << 19))
#define USART5_MSBF_LSB               CTL1_MSBF(0)                   /*!< LSB first */
#define USART5_MSBF_MSB               CTL1_MSBF(1)                   /*!< MSB first */

/* USART driver enable polarity mode */
#define CTL2_DEP(regval)              (BIT(15) & ((uint32_t)(regval) << 15))
#define USART5_DEP_HIGH               CTL2_DEP(0)                    /*!< DE signal is active high */
#define USART5_DEP_LOW                CTL2_DEP(1)                    /*!< DE signal is active low */

/* USART wakeup mode from deep-sleep mode */
#define CTL2_WUM(regval)              (BITS(20,21) & ((uint32_t)(regval) << 20))
#define USART5_WUM_ADDR               CTL2_WUM(0)                    /*!< WUF active on address match */
#define USART5_WUM_STARTB             CTL2_WUM(2)                    /*!< WUF active on start bit */
#define USART5_WUM_RBNE               CTL2_WUM(3)                    /*!< WUF active on RBNE */

/* USART address 0 detection mode */
#define CTL1_ADDM0(regval)            (BIT(4) & ((uint32_t)(regval) << 4))
#define USART5_ADDM0_4BIT             CTL1_ADDM0(0)                  /*!< 4-bit address detection */
#define USART5_ADDM0_FULLBIT          CTL1_ADDM0(1)                  /*!< full-bit address detection */

/* USART address 1 detection mode */
#define CTL2_ADDM1(regval)            (BIT(23) & ((uint32_t)(regval) << 23))
#define USART5_ADDM1_4BIT             CTL2_ADDM1(0)                  /*!< 4-bit address detection */
#define USART5_ADDM1_FULLBIT          CTL2_ADDM1(1)                  /*!< full-bit address detection */


/* configure USART transmit FIFO threshold */
#define FCS_TFTCFG(regval)             (BITS(19,21) & ((uint32_t)(regval) << 19))
#define USART5_TFTCFG_THRESHOLD_1_8    FCS_TFTCFG(0)                 /*!< transmit FIFO reaches 1/8 of its depth */
#define USART5_TFTCFG_THRESHOLD_1_4    FCS_TFTCFG(1)                 /*!< transmit FIFO reaches 1/4 of its depth */
#define USART5_TFTCFG_THRESHOLD_1_2    FCS_TFTCFG(2)                 /*!< transmit FIFO reaches 1/2 of its depth */
#define USART5_TFTCFG_THRESHOLD_3_4    FCS_TFTCFG(3)                 /*!< transmit FIFO reaches 3/4 of its depth */
#define USART5_TFTCFG_THRESHOLD_7_8    FCS_TFTCFG(4)                 /*!< transmit FIFO reaches 7/8 of its depth */
#define USART5_TFTCFG_THRESHOLD_EMPTY  FCS_TFTCFG(5)                 /*!< transmit FIFO becomes empty */

/* configure USART receive FIFO threshold */
#define FCS_RFTCFG(regval)             (BITS(16,18) & ((uint32_t)(regval) << 16))
#define USART5_RFTCFG_THRESHOLD_1_8    FCS_RFTCFG(0)                 /*!< receive FIFO reaches 1/8 of its depth */
#define USART5_RFTCFG_THRESHOLD_1_4    FCS_RFTCFG(1)                 /*!< receive FIFO reaches 1/4 of its depth */
#define USART5_RFTCFG_THRESHOLD_1_2    FCS_RFTCFG(2)                 /*!< receive FIFO reaches 1/2 of its depth */
#define USART5_RFTCFG_THRESHOLD_3_4    FCS_RFTCFG(3)                 /*!< receive FIFO reaches 3/4 of its depth */
#define USART5_RFTCFG_THRESHOLD_7_8    FCS_RFTCFG(4)                 /*!< receive FIFO reaches 7/8 of its depth */
#define USART5_RFTCFG_THRESHOLD_FULL   FCS_RFTCFG(5)                 /*!< receive FIFO becomes full */

/* parameter check definitions */
#ifdef FW_DEBUG_ERR_REPORT
/* check USART baud rate */
#define NOT_USART_BAUDRATE(baudval)             ((baudval) == 0U)
/* check USART receive timeout */
#define NOT_USART_RECEIVE_TIMEOUT(rtimeout)     (0x00FFFFFFU < (rtimeout))
#endif /* FW_DEBUG_ERR_REPORT */

/* USARTx(x=0,1,2,5)/UARTx(x=3,4) function declarations */
/* initialization functions */
/* reset USART */
void usart_deinit(uint32_t usart_periph);
/* configure usart baud rate value */
void usart_baudrate_set(uint32_t usart_periph, uint32_t baudval);
/* configure usart parity function */
void usart_parity_config(uint32_t usart_periph, uint32_t paritycfg);
/* configure usart word length */
void usart_word_length_set(uint32_t usart_periph, uint32_t wlen);
/* configure usart stop bit length */
void usart_stop_bit_set(uint32_t usart_periph, uint32_t stblen);
/* enable usart */
void usart_enable(uint32_t usart_periph);
/* disable usart */
void usart_disable(uint32_t usart_periph);
/* configure USART transmitter */
void usart_transmit_config(uint32_t usart_periph, uint32_t txconfig);
/* configure USART receiver */
void usart_receive_config(uint32_t usart_periph, uint32_t rxconfig);

/* normal mode communication */
/* data is transmitted/received with the LSB/MSB first */
void usart_data_first_config(uint32_t usart_periph, uint32_t msbf);
/* configure the USART oversample mode */
void usart_oversample_config(uint32_t usart_periph, uint32_t oversamp);
/* configure sample bit method */
void usart_sample_bit_config(uint32_t usart_periph, uint32_t obsm);
/* enable receiver timeout */
void usart_receiver_timeout_enable(uint32_t usart_periph);
/* disable receiver timeout */
void usart_receiver_timeout_disable(uint32_t usart_periph);
/* configure receiver timeout threshold */
void usart_receiver_timeout_threshold_config(uint32_t usart_periph, uint32_t rtimeout);
/* USART transmit data function */
void usart_data_transmit(uint32_t usart_periph, uint16_t data);
/* USART receive data function */
uint16_t usart_data_receive(uint32_t usart_periph);

/* multi-processor communication */
/* enable mute mode */
void usart_mute_mode_enable(uint32_t usart_periph);
/* disable mute mode */
void usart_mute_mode_disable(uint32_t usart_periph);
/* configure wakeup method in mute mode */
void usart_mute_mode_wakeup_config(uint32_t usart_periph, uint32_t wmethod);

/* LIN mode communication */
/* enable LIN mode */
void usart_lin_mode_enable(uint32_t usart_periph);
/* disable LIN mode */
void usart_lin_mode_disable(uint32_t usart_periph);
/* configure lin break frame length */
void usart_lin_break_detection_length_config(uint32_t usart_periph, uint32_t lblen);
/* send break frame */
void usart_send_break(uint32_t usart_periph);

/* half-duplex communication */
/* enable half-duplex mode */
void usart_halfduplex_enable(uint32_t usart_periph);
/* disable half-duplex mode */
void usart_halfduplex_disable(uint32_t usart_periph);

/* synchronous communication */
/* enable CK pin in synchronous mode */
void usart_synchronous_clock_enable(uint32_t usart_periph);
/* disable CK pin in synchronous mode */
void usart_synchronous_clock_disable(uint32_t usart_periph);
/* configure usart synchronous mode parameters */
void usart_synchronous_clock_config(uint32_t usart_periph, uint32_t clen, uint32_t cph, uint32_t cpl);

/* smartcard communication */
/* configure guard time value in smartcard mode */
void usart_guard_time_config(uint32_t usart_periph, uint8_t guat);
/* enable smartcard mode */
void usart_smartcard_mode_enable(uint32_t usart_periph);
/* disable smartcard mode */
void usart_smartcard_mode_disable(uint32_t usart_periph);
/* enable NACK in smartcard mode */
void usart_smartcard_mode_nack_enable(uint32_t usart_periph);
/* disable NACK in smartcard mode */
void usart_smartcard_mode_nack_disable(uint32_t usart_periph);
/* configure smartcard auto-retry number */
void usart_smartcard_autoretry_config(uint32_t usart_periph, uint8_t scrtnum);
/* configure block length */
void usart_block_length_config(uint32_t usart_periph, uint8_t bl);

/* IrDA communication */
/* enable IrDA mode */
void usart_irda_mode_enable(uint32_t usart_periph);
/* disable IrDA mode */
void usart_irda_mode_disable(uint32_t usart_periph);
/* configure the peripheral clock prescaler */
void usart_prescaler_config(uint32_t usart_periph, uint8_t psc);
/* configure IrDA low-power */
void usart_irda_lowpower_config(uint32_t usart_periph, uint32_t irlp);

/* hardware flow communication */
/* configure hardware flow control RTS */
void usart_hardware_flow_rts_config(uint32_t usart_periph, uint32_t rtsconfig);
/* configure hardware flow control CTS */
void usart_hardware_flow_cts_config(uint32_t usart_periph, uint32_t ctsconfig);
/* configure hardware flow control coherence mode */
void usart_hardware_flow_coherence_config(uint32_t usart_periph, uint32_t hcm);

/* DMA communication */
/* configure USART DMA reception */
void usart_dma_receive_config(uint32_t usart_periph, uint8_t dmacmd);
/* configure USART DMA transmission */
void usart_dma_transmit_config(uint32_t usart_periph, uint8_t dmacmd);

/* USARTx(x=0,1,2)/UARTx(x=3,4) function declarations */
/* USART normal mode communication */
/* configure USART inverted */
void usart_invert_config(uint32_t usart_periph, usart_invert_enum invertpara);

/* multi-processor communication */
/* configure address of the USART */
void usart_address_config(uint32_t usart_periph, uint8_t addr);

/* coherence control */
/* configure break frame coherence mode */
void usart_break_frame_coherence_config(uint32_t usart_periph, uint32_t bcm);
/* configure parity check coherence mode */
void usart_parity_check_coherence_config(uint32_t usart_periph, uint32_t pcm);

/* flag & interrupt functions */
/* get flag in STAT0/STAT1 register */
FlagStatus usart_flag_get(uint32_t usart_periph, usart_flag_enum flag);
/* clear flag in STAT0/STAT1 register */
void usart_flag_clear(uint32_t usart_periph, usart_flag_enum flag);
/* enable USART interrupt */
void usart_interrupt_enable(uint32_t usart_periph, usart_interrupt_enum interrupt);
/* disable USART interrupt */
void usart_interrupt_disable(uint32_t usart_periph, usart_interrupt_enum interrupt);
/* get USART interrupt and flag status */
FlagStatus usart_interrupt_flag_get(uint32_t usart_periph, usart_interrupt_flag_enum int_flag);
/* clear interrupt flag in STAT0/STAT1 register */
void usart_interrupt_flag_clear(uint32_t usart_periph, usart_interrupt_flag_enum int_flag);

/* USART2 function declarations */
/* USART2 infrared modulation function declarations */
/* enable USART2 infrared modulation function */
void usart2_im_enable(void);
/* disable USART2 infrared modulation function */
void usart2_im_disable(void);
/* USART2 infrared modulation output polarity selection */
void usart2_im_polarity_selection(uint32_t mode);
/* USART2 infrared modulation waveform duty cycle set */
void usart2_im_duty_cycle_set(uint32_t duty_select);
/* USART2 infrared modulation clock frequency division set */
void usart2_im_clock_div(uint8_t div);

/* USART5 function declarations */
/* USART5 normal mode communication */
/* configure USART5 inverted */
void usart5_invert_config(usart5_invert_enum invertpara);
/* enable the USART5 overrun function */
void usart5_overrun_enable(void);
/* disable the USART5 overrun function */
void usart5_overrun_disable(void);
/* USART5 enable USART command */
void usart5_command_enable(uint32_t cmdtype);

/* USART5 multi-processor communication */
/* USART5 enable address 0 match mode */
void usart5_address_0_match_mode_enable(void);
/* USART5 disable address 0 match mode */
void usart5_address_0_match_mode_disable(void);
/* USART5 enable address 1 match mode */
void usart5_address_1_match_mode_enable(void);
/* USART5 disable address 1 match mode */
void usart5_address_1_match_mode_disable(void);
/* configure address 0 of the USART5 */
void usart5_address_0_config(uint8_t addr);
/* configure address 1 of the USART5 */
void usart5_address_1_config(uint8_t addr);
/* USART5 configure address 0 detection mode */
void usart5_address_0_detection_mode_config(uint32_t addmod);
/* USART5 configure address 1 detection mode */
void usart5_address_1_detection_mode_config(uint32_t addmod);

/* USART5 smartcard communication */
/* USART5 enable early NACK in smartcard mode */
void usart5_smartcard_mode_early_nack_enable(void);
/* USART5 disable early NACK in smartcard mode */
void usart5_smartcard_mode_early_nack_disable(void);

/* USART5 enable RS485 driver */
void usart5_rs485_driver_enable(void);
/* USART5 disable RS485 driver */
void usart5_rs485_driver_disable(void);
/* USART5 configure driver enable assertion time */
void usart5_driver_assertime_config(uint32_t deatime);
/* USART5 configure driver enable de-assertion time */
void usart5_driver_deassertime_config(uint32_t dedtime);
/* USART5 configure driver enable polarity mode */
void usart5_depolarity_config(uint32_t dep);

/* USART5 DMA communication */
/* USART5 enable DMA on reception error */
void usart5_reception_error_dma_enable(void);
/* USART5 disable DMA on reception error */
void usart5_reception_error_dma_disable(void);

/* enable USART5 to wakeup the mcu from deep-sleep mode */
void usart5_wakeup_enable(void);
/* disable USART5 to wakeup the mcu from deep-sleep mode */
void usart5_wakeup_disable(void);
/* configure the USART5 wakeup mode from deep-sleep mode */
void usart5_wakeup_mode_config(uint32_t wum);

/* USART5 FIFO */
/* USART5 enable FIFO */
void usart5_fifo_enable(void);
/* USART5 disable FIFO */
void usart5_fifo_disable(void);
/* USART5 configure transmit FIFO threshold */
void usart5_transmit_fifo_threshold_config(uint32_t txthreshold);
/* USART5 configure receive FIFO threshold */
void usart5_receive_fifo_threshold_config(uint32_t rxthreshold);
/* USART5 read receive FIFO counter number */
uint8_t usart5_receive_fifo_counter_number(void);

/* USART5 LOOPBACK */
/* USART5 enable loopback */
void usart5_loopback_enable(void);
/* USART5 disable loopback */
void usart5_loopback_disable(void);

/* USART5 flag & interrupt functions */
/* USART5 get flag in STAT/RFCS register */
FlagStatus usart5_flag_get(usart5_flag_enum flag);
/* USART5 clear USART status */
void usart5_flag_clear(usart5_flag_enum flag);
/* USART5 enable USART interrupt */
void usart5_interrupt_enable(usart5_interrupt_enum interrupt);
/* USART5 disable USART interrupt */
void usart5_interrupt_disable(usart5_interrupt_enum interrupt);
/* USART5 get USART interrupt and flag status */
FlagStatus usart5_interrupt_flag_get(usart5_interrupt_flag_enum int_flag);
/* USART5 clear USART interrupt flag */
void usart5_interrupt_flag_clear(usart5_interrupt_flag_enum int_flag);

#endif /* GD32E53X_USART_H */
