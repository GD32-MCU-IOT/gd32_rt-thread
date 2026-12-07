/*!
    \file    gd32e53x_usart.c
    \brief   USART driver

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
#include "gd32e53x_usart.h"

/* USART register bit offset */
#define GP_GUAT_OFFSET            ((uint32_t)8U)       /* bit offset of GUAT in USART_GP */
#define CTL2_SCRTNUM_OFFSET       ((uint32_t)17U)      /* bit offset of SCRTNUM in USART5_CTL2 */
#define CTL3_SCRTNUM_OFFSET       ((uint32_t)1U)       /* bit offset of SCRTNUM in USART_CTL3 */
#define RT_BL_OFFSET              ((uint32_t)24U)      /* bit offset of BL in USART_RT */
#define CTL1_ADDR0_OFFSET         ((uint32_t)24U)      /* bit offset of ADDR0 in USART5_CTL1 */
#define CTL2_ADDR1_OFFSET         ((uint32_t)24U)      /* bit offset of ADDR1 in USART5_CTL2 */
#define CTL0_DEA_OFFSET           ((uint32_t)21U)      /* bit offset of DEA in USART5_CTL0 */
#define CTL0_DED_OFFSET           ((uint32_t)16U)      /* bit offset of DED in USART5_CTL0 */
#define FCS_RFCNT_3_4_OFFSET      ((uint32_t)3U)       /* bit offset of RFCNT[4:3] in USART5_FCS */

/* USART parameter mask */
#define USART5_CMD_MASK            (0x0000001EU)        /* USART command mask */

/*!
    \brief      reset USART/UART (API_ID(0x0001U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[out] none
    \retval     none
*/
void usart_deinit(uint32_t usart_periph)
{
    switch(usart_periph) {
    case USART0:
        rcu_periph_reset_enable(RCU_USART0RST);
        rcu_periph_reset_disable(RCU_USART0RST);
        break;
    case USART1:
        rcu_periph_reset_enable(RCU_USART1RST);
        rcu_periph_reset_disable(RCU_USART1RST);
        break;
    case USART2:
        rcu_periph_reset_enable(RCU_USART2RST);
        rcu_periph_reset_disable(RCU_USART2RST);
        break;
    case UART3:
        rcu_periph_reset_enable(RCU_UART3RST);
        rcu_periph_reset_disable(RCU_UART3RST);
        break;
    case UART4:
        rcu_periph_reset_enable(RCU_UART4RST);
        rcu_periph_reset_disable(RCU_UART4RST);
        break;
    case USART5:
        rcu_periph_reset_enable(RCU_USART5RST);
        rcu_periph_reset_disable(RCU_USART5RST);
        break;
    default:
        break;
    }
}

/*!
    \brief      configure USART baud rate value (API_ID(0x0002U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in]  baudval: baud rate value
    \param[out] none
    \retval     none
*/
void usart_baudrate_set(uint32_t usart_periph, uint32_t baudval)
{
    uint32_t uclk = 0U, intdiv = 0U, fradiv = 0U, udiv = 0U;

#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_USART_BAUDRATE(baudval)) {
        fw_debug_report_err(USART_MODULE_ID, API_ID(0x0002U), ERR_PARAM_OUT_OF_RANGE);
    } else
#endif
    {
        switch(usart_periph) {
        /* get clock frequency */
        case USART0:
            uclk = rcu_clock_freq_get(CK_APB2);
            break;
        case USART1:
            uclk = rcu_clock_freq_get(CK_APB1);
            break;
        case USART2:
            uclk = rcu_clock_freq_get(CK_APB1);
            break;
        case UART3:
            uclk = rcu_clock_freq_get(CK_APB1);
            break;
        case UART4:
            uclk = rcu_clock_freq_get(CK_APB1);
            break;
        case USART5:
            uclk = rcu_clock_freq_get(CK_USART5);
            break;
        default:
            break;
        }

        if(USART5 == usart_periph) {
            /* configure USART5 baud rate value */
            if(USART5_CTL0 & USART5_CTL0_OVSMOD) {
                /* when oversampling by 8, configure the value of USART_BAUD */
                udiv = ((2U * uclk) + baudval / 2U) / baudval;
                intdiv = udiv & 0x0003fff0U;
                fradiv = (udiv >> 1) & 0x00000007U;
            } else {
                /* when oversampling by 16, configure the value of USART_BAUD */
                udiv = (uclk + baudval / 2U) / baudval;
                intdiv = udiv & 0x0003fff0U;
                fradiv = udiv & 0x0000000fU;
            }
            USART5_BAUD = ((USART5_BAUD_FRADIV | USART5_BAUD_INTDIV) & (intdiv | fradiv));
        } else {
            /* configure USARTx(x=0,1,2)/UARTx(x=3,4) baud rate value */
            if(USART_CTL0(usart_periph) & USART_CTL0_OVSMOD) {
                /* when oversampling by 8, configure the value of USART_BAUD */
                udiv = ((2U * uclk) + baudval / 2U) / baudval;
                intdiv = udiv & 0x0003fff0U;
                fradiv = (udiv >> 1) & 0x00000007U;
            } else {
                /* when oversampling by 16, configure the value of USART_BAUD */
                udiv = (uclk + baudval / 2U) / baudval;
                intdiv = udiv & 0x0003fff0U;
                fradiv = udiv & 0x0000000fU;
            }
            USART_BAUD(usart_periph) = ((USART_BAUD_FRADIV | USART_BAUD_INTDIV) & (intdiv | fradiv));
        }
    }
}

/*!
    \brief     configure USART parity function (API_ID(0x0003U))
    \param[in] usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in] paritycfg: configure USART parity
               only one parameter can be selected which is shown as below:
      \arg       USART_PM_NONE: no parity
      \arg       USART_PM_EVEN: even parity
      \arg       USART_PM_ODD:  odd parity
    \param[out] none
    \retval     none
*/
void usart_parity_config(uint32_t usart_periph, uint32_t paritycfg)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* clear USART5_CTL0 PM,PCEN Bits */
        USART5_CTL0 &= ~(USART5_CTL0_PM | USART5_CTL0_PCEN);
        /* configure USART5 parity mode */
        USART5_CTL0 |= (paritycfg & (USART5_CTL0_PM | USART5_CTL0_PCEN));
    } else {
        /* clear USART_CTL0 PM,PCEN Bits */
        USART_CTL0(usart_periph) &= ~(USART_CTL0_PM | USART_CTL0_PCEN);
        /* configure USARTx(x=0,1,2)/UARTx(x=3,4) parity mode */
        USART_CTL0(usart_periph) |= (paritycfg & (USART_CTL0_PM | USART_CTL0_PCEN));
    }
}

/*!
    \brief     configure USART word length (API_ID(0x0004U))
    \param[in] usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in] wlen: USART word length configure
               only one parameter can be selected which is shown as below:
      USARTx(x=0,1,2)/UARTx(x=3,4):
      \arg       USART_WL_8BIT: 8 bits
      \arg       USART_WL_9BIT: 9 bits
      USART5:
      \arg       USART5_WL_7BIT: 7 bits
      \arg       USART5_WL_8BIT: 8 bits
      \arg       USART5_WL_9BIT: 9 bits
      \arg       USART5_WL_10BIT: 10 bits
    \param[out] none
    \retval     none
*/
void usart_word_length_set(uint32_t usart_periph, uint32_t wlen)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* clear USART5_CTL0 WL bit */
        USART5_CTL0 &= ~(USART5_CTL0_WL0 | USART5_CTL0_WL1);
        /* configure USART word length */
        USART5_CTL0 |= (wlen & (USART5_CTL0_WL0 | USART5_CTL0_WL1));
    } else {
        /* clear USART_CTL0 WL bit */
        USART_CTL0(usart_periph) &= ~USART_CTL0_WL;
        /* configure USARTx(x=0,1,2)/UARTx(x=3,4) word length */
        USART_CTL0(usart_periph) |= (wlen & USART_CTL0_WL);
    }
}

/*!
    \brief     configure USART stop bit length (API_ID(0x0005U))
    \param[in] usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in] stblen: USART stop bit configure
               only one parameter can be selected which is shown as below:
      \arg       USART_STB_1BIT:   1 bit
      \arg       USART_STB_0_5BIT: 0.5 bit(not available for UARTx(x=3,4))
      \arg       USART_STB_2BIT:   2 bits
      \arg       USART_STB_1_5BIT: 1.5 bits(not available for UARTx(x=3,4))
    \param[out] none
    \retval     none
*/
void usart_stop_bit_set(uint32_t usart_periph, uint32_t stblen)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* clear USART5_CTL1 STB bits */
        USART5_CTL1 &= ~USART5_CTL1_STB;
        /* configure USART stop bits */
        USART5_CTL1 |= (stblen & USART5_CTL1_STB);
    } else {
        /* clear USART_CTL1 STB bits */
        USART_CTL1(usart_periph) &= ~USART_CTL1_STB;
        /* configure USARTx(x=0,1,2)/UARTx(x=3,4) stop bits */
        USART_CTL1(usart_periph) |= (stblen & USART_CTL1_STB);
    }
}

/*!
    \brief      enable USART (API_ID(0x0006U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[out] none
    \retval     none
*/
void usart_enable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* enable USART5 */
        USART5_CTL0 |= USART5_CTL0_UEN;
    } else {
        /* enable USARTx(x=0,1,2)/UARTx(x=3,4) */
        USART_CTL0(usart_periph) |= USART_CTL0_UEN;
    }
}

/*!
    \brief     disable USART (API_ID(0x0007U))
    \param[in] usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[out] none
    \retval     none
*/
void usart_disable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
    } else {
        /* disable USARTx(x=0,1,2)/UARTx(x=3,4) */
        USART_CTL0(usart_periph) &= ~(USART_CTL0_UEN);
    }
}

/*!
    \brief      configure USART transmitter (API_ID(0x0008U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in]  txconfig: enable or disable USART transmitter
                only one parameter can be selected which is shown as below:
      \arg        USART_TRANSMIT_ENABLE: enable USART transmission
      \arg        USART_TRANSMIT_DISABLE: disable USART transmission
    \param[out] none
    \retval     none
*/
void usart_transmit_config(uint32_t usart_periph, uint32_t txconfig)
{
    uint32_t ctl = 0U;

    if(USART5 == usart_periph) {
        ctl = USART5_CTL0;
        ctl &= ~USART5_CTL0_TEN;
        ctl |= (USART5_CTL0_TEN & txconfig);
        /* configure USART5 transfer mode */
        USART5_CTL0 = ctl;
    } else {
        ctl = USART_CTL0(usart_periph);
        ctl &= ~USART_CTL0_TEN;
        ctl |= (USART_CTL0_TEN & txconfig);
        /* configure USARTx(x=0,1,2)/UARTx(x=3,4) transfer mode */
        USART_CTL0(usart_periph) = ctl;
    }
}

/*!
    \brief      configure USART receiver (API_ID(0x0009U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in]  rxconfig: enable or disable USART receiver
                only one parameter can be selected which is shown as below:
      \arg        USART_RECEIVE_ENABLE: enable USART reception
      \arg        USART_RECEIVE_DISABLE: disable USART reception
    \param[out] none
    \retval     none
*/
void usart_receive_config(uint32_t usart_periph, uint32_t rxconfig)
{
    uint32_t ctl = 0U;

    if(USART5 == usart_periph) {
        ctl = USART5_CTL0;
        ctl &= ~USART5_CTL0_REN;
        ctl |= (USART5_CTL0_REN & rxconfig);
        /* configure USART5 receive mode */
        USART5_CTL0 = ctl;
    } else {
        ctl = USART_CTL0(usart_periph);
        ctl &= ~USART_CTL0_REN;
        ctl |= (USART_CTL0_REN & rxconfig);
        /* configure USARTx(x=0,1,2)/UARTx(x=3,4) receive mode */
        USART_CTL0(usart_periph) = ctl;
    }
}

/*!
    \brief      data is transmitted/received with the LSB/MSB first (API_ID(0x000AU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[in]  msbf: LSB/MSB
                only one parameter can be selected which is shown as below:
      USARTx(x=0,1,2):
      \arg        USART_MSBF_LSB: LSB first
      \arg        USART_MSBF_MSB: MSB first
      USART5:
      \arg        USART5_MSBF_LSB: LSB first
      \arg        USART5_MSBF_MSB: MSB first
    \param[out] none
    \retval     none
*/
void usart_data_first_config(uint32_t usart_periph, uint32_t msbf)
{
    uint32_t ctl = 0U;

    if(USART5 == usart_periph) {
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        ctl = USART5_CTL1;
        ctl &= ~(USART5_CTL1_MSBF);
        ctl |= (USART5_CTL1_MSBF & msbf);
        /* configure USART5 data transmitted/received mode */
        USART5_CTL1 = ctl;
    } else {
        ctl = USART_CTL3(usart_periph);
        ctl &= ~(USART_CTL3_MSBF);
        ctl |= (USART_CTL3_MSBF & msbf);
        /* configure USARTx(x=0,1,2) data transmitted/received mode */
        USART_CTL3(usart_periph) = ctl;
    }
}

/*!
    \brief      configure the USART oversample mode (API_ID(0x000BU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in]  oversamp: oversample value
                only one parameter can be selected which is shown as below:
      \arg        USART_OVSMOD_8: 8 bits
      \arg        USART_OVSMOD_16: 16 bits
    \param[out] none
    \retval     none
*/
void usart_oversample_config(uint32_t usart_periph, uint32_t oversamp)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* clear OVSMOD bit */
        USART5_CTL0 &= ~(USART5_CTL0_OVSMOD);
        /* configure the USART5 oversample mode */
        USART5_CTL0 |= (oversamp & USART5_CTL0_OVSMOD);
    } else {
        /* clear OVSMOD bit */
        USART_CTL0(usart_periph) &= ~(USART_CTL0_OVSMOD);
        /* configure the USARTx(x=0,1,2)/UARTx(x=3,4) oversample mode */
        USART_CTL0(usart_periph) |= (oversamp & USART_CTL0_OVSMOD);
    }
}

/*!
    \brief      configure sample bit method (API_ID(0x000CU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in]  obsm: sample bit
                only one parameter can be selected which is shown as below:
      \arg        USART_OSB_1BIT: 1 bit
      \arg        USART_OSB_3BIT: 3 bits
    \param[out] none
    \retval     none
*/
void usart_sample_bit_config(uint32_t usart_periph, uint32_t obsm)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* clear USART5 OSB bit */
        USART5_CTL2 &= ~(USART5_CTL2_OSB);
        /* configure USART5 sample bit method */
        USART5_CTL2 |= (obsm & USART5_CTL2_OSB);
    } else {
        USART_CTL2(usart_periph) &= ~(USART_CTL2_OSB);
        /* configure USARTx(x=0,1,2)/UARTx(x=3,4) sample bit method */
        USART_CTL2(usart_periph) |= (obsm & USART_CTL2_OSB);
    }
}

/*!
    \brief      enable receiver timeout (API_ID(0x000DU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[out] none
    \retval     none
*/
void usart_receiver_timeout_enable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* enable receiver timeout of USART5 */
        USART5_CTL1 |= USART5_CTL1_RTEN;
    } else {
        /* enable receiver timeout of USARTx(x=0,1,2) */
        USART_CTL3(usart_periph) |= USART_CTL3_RTEN;
    }
}

/*!
    \brief      disable receiver timeout (API_ID(0x000EU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[out] none
    \retval     none
*/
void usart_receiver_timeout_disable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable receiver timeout of USART5 */
        USART5_CTL1 &= ~USART5_CTL1_RTEN;
    } else {
        /* disable receiver timeout of USARTx(x=0,1,2) */
        USART_CTL3(usart_periph) &= ~(USART_CTL3_RTEN);
    }
}

/*!
    \brief      configure receiver timeout threshold (API_ID(0x000FU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[in]  rtimeout: 0x00000000-0x00FFFFFF
    \param[out] none
    \retval     none
*/
void usart_receiver_timeout_threshold_config(uint32_t usart_periph, uint32_t rtimeout)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_USART_RECEIVE_TIMEOUT(rtimeout)) {
        fw_debug_report_err(USART_MODULE_ID, API_ID(0x000FU), ERR_PARAM_OUT_OF_RANGE);
    } else
#endif
    {
        if(USART5 == usart_periph) {
            USART5_RT &= ~(USART5_RT_RT);
            /* configure USART5 receiver timeout threshold */
            USART5_RT |= (rtimeout & USART5_RT_RT);
        } else {
            USART_RT(usart_periph) &= ~(USART_RT_RT);
            /* configure USARTx(x=0,1,2) receiver timeout threshold */
            USART_RT(usart_periph) |= (rtimeout & USART_RT_RT);
        }
    }
}

/*!
    \brief      USART transmit data function (API_ID(0x0010U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in]  data: data of transmission (0-0x1FF)
    \param[out] none
    \retval     none
*/
void usart_data_transmit(uint32_t usart_periph, uint16_t data)
{
    if(USART5 == usart_periph) {
        /* USART5 transmit data */
        USART5_TDATA = USART5_TDATA_TDATA & (uint32_t)data;
    } else {
        /* USARTx(x=0,1,2)/UARTx(x=3,4) transmit data */
        USART_DATA(usart_periph) = USART_DATA_DATA & (uint32_t)data;
    }
}

/*!
    \brief      USART receive data function (API_ID(0x0011U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[out] none
    \retval     data of received
*/
uint16_t usart_data_receive(uint32_t usart_periph)
{
    uint16_t ret_val = 0U;

    if(USART5 == usart_periph) {
        /* USART5 receive data */
        ret_val =  (uint16_t)(GET_BITS(USART5_RDATA, 0U, 8U));
    } else {
        /* USARTx(x=0,1,2)/UARTx(x=3,4) receive data */
        ret_val = (uint16_t)(GET_BITS(USART_DATA(usart_periph), 0U, 8U));
    }
    return ret_val;
}

/*!
    \brief      enable mute mode (API_ID(0x0012U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[out] none
    \retval     none
*/
void usart_mute_mode_enable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* enable USART5 mute mode */
        USART5_CTL0 |= USART5_CTL0_MEN;
    } else {
        /* enable USARTx(x=0,1,2)/UARTx(x=3,4) mute mode */
        USART_CTL0(usart_periph) |= USART_CTL0_RWU;
    }
}

/*!
    \brief      disable mute mode (API_ID(0x0013U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[out] none
    \retval     none
*/
void usart_mute_mode_disable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART5 mute mode */
        USART5_CTL0 &= ~(USART5_CTL0_MEN);
    } else {
        /* disable USARTx(x=0,1,2)/UARTx(x=3,4) mute mode */
        USART_CTL0(usart_periph) &= ~(USART_CTL0_RWU);
    }
}

/*!
    \brief      configure wakeup method in mute mode (API_ID(0x0014U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in]  wmethod: two method are used to enter or exit the mute mode
                only one parameter can be selected which is shown as below:
      \arg        USART_WM_IDLE: idle line
      \arg        USART_WM_ADDR: address mask
    \param[out] none
    \retval     none
*/
void usart_mute_mode_wakeup_config(uint32_t usart_periph, uint32_t wmethod)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* clear USART5 WM bit */
        USART5_CTL0 &= ~(USART5_CTL0_WM);
        /* configure USART5 wakeup method in mute mode */
        USART5_CTL0 |= (wmethod & USART5_CTL0_WM);
    } else {
        /* clear USARTx(x=0,1,2)/UARTx(x=3,4) WM bit */
        USART_CTL0(usart_periph) &= ~(USART_CTL0_WM);
        /* configure USARTx(x=0,1,2)/UARTx(x=3,4) wakeup method in mute mode */
        USART_CTL0(usart_periph) |= (wmethod & USART_CTL0_WM);
    }
}

/*!
    \brief      enable LIN mode (API_ID(0x0015U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[out] none
    \retval     none
*/
void usart_lin_mode_enable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* enable USART5 LIN mode */
        USART5_CTL1 |= USART5_CTL1_LMEN;
    } else {
        /* enable USARTx(x=0,1,2)/UARTx(x=3,4) LIN mode */
        USART_CTL1(usart_periph) |= USART_CTL1_LMEN;
    }
}

/*!
    \brief      disable LIN mode (API_ID(0x0016U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[out] none
    \retval     none
*/
void usart_lin_mode_disable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* disable USART5 LIN mode */
        USART5_CTL1 &= ~(USART5_CTL1_LMEN);
    } else {
        /* disable USARTx(x=0,1,2)/UARTx(x=3,4) LIN mode */
        USART_CTL1(usart_periph) &= ~(USART_CTL1_LMEN);
    }
}

/*!
    \brief      configure lin break frame length (API_ID(0x0017U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in]  lblen: lin break frame length
                only one parameter can be selected which is shown as below:
      \arg        USART_LBLEN_10B: 10 bits
      \arg        USART_LBLEN_11B: 11 bits
    \param[out] none
    \retval     none
*/
void usart_lin_break_detection_length_config(uint32_t usart_periph, uint32_t lblen)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);

        USART5_CTL1 &= ~(USART5_CTL1_LBLEN);
        /* configure USART5 lin break frame length */
        USART5_CTL1 |= (lblen & USART5_CTL1_LBLEN);
    } else {
        USART_CTL1(usart_periph) &= ~(USART_CTL1_LBLEN);
        /* configure USARTx(x=0,1,2)/UARTx(x=3,4) lin break frame length */
        USART_CTL1(usart_periph) |= (lblen & USART_CTL1_LBLEN);
    }
}

/*!
    \brief    send break frame (API_ID(0x0018U))
    \param[in]   usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[out] none
    \retval     none
*/
void usart_send_break(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* use USART5 to send break frame */
        USART5_CMD |= USART5_CMD_SBKCMD;
    } else {
        /* use USARTx(x=0,1,2)/UARTx(x=3,4) to send break frame */
        USART_CTL0(usart_periph) |= USART_CTL0_SBKCMD;
    }
}

/*!
    \brief      enable half-duplex mode (API_ID(0x0019U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[out] none
    \retval     none
*/
void usart_halfduplex_enable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* enable USART5 half duplex mode */
        USART5_CTL2 |= (USART5_CTL2_HDEN);
    } else {
        /* enable USARTx(x=0,1,2)/UARTx(x=3,4) half duplex mode */
        USART_CTL2(usart_periph) |= USART_CTL2_HDEN;
    }
}

/*!
    \brief      disable half-duplex mode (API_ID(0x001AU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[out] none
    \retval     none
*/
void usart_halfduplex_disable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* disable USART5 half duplex mode */
        USART5_CTL2 &= ~(USART5_CTL2_HDEN);
    } else {
        /* disable USARTx(x=0,1,2)/UARTx(x=3,4) half duplex mode */
        USART_CTL2(usart_periph) &= ~(USART_CTL2_HDEN);
    }
}

/*!
    \brief      enable CK pin in synchronous mode (API_ID(0x001BU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[out] none
    \retval     none
*/
void usart_synchronous_clock_enable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* enable USART5 CK pin in synchronous mode */
        USART5_CTL1 |= USART5_CTL1_CKEN;
    } else {
        /* enable USARTx(x=0,1,2) CK pin in synchronous mode */
        USART_CTL1(usart_periph) |= USART_CTL1_CKEN;
    }
}

/*!
    \brief      disable CK pin in synchronous mode (API_ID(0x001CU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[out] none
    \retval     none
*/
void usart_synchronous_clock_disable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* disable USART5 CK pin in synchronous mode */
        USART5_CTL1 &= ~(USART5_CTL1_CKEN);
    } else {
        /* disable USARTx(x=0,1,2) CK pin in synchronous mode */
        USART_CTL1(usart_periph) &= ~(USART_CTL1_CKEN);
    }
}

/*!
    \brief      configure USART synchronous mode parameters (API_ID(0x001DU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[in]  clen: CK length
                only one parameter can be selected which is shown as below:
      \arg        USART_CLEN_NONE: there are 7 CK pulses for an 8 bit frame and 8 CK pulses for a 9 bit frame
      \arg        USART_CLEN_EN:   there are 8 CK pulses for an 8 bit frame and 9 CK pulses for a 9 bit frame
    \param[in]  cph: clock phase
                only one parameter can be selected which is shown as below:
      \arg        USART_CPH_1CK: first clock transition is the first data capture edge
      \arg        USART_CPH_2CK: second clock transition is the first data capture edge
    \param[in]  cpl: clock polarity
                only one parameter can be selected which is shown as below:
      \arg        USART_CPL_LOW:  steady low value on CK pin
      \arg        USART_CPL_HIGH: steady high value on CK pin
    \param[out] none
    \retval     none
*/
void usart_synchronous_clock_config(uint32_t usart_periph, uint32_t clen, uint32_t cph, uint32_t cpl)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);

        USART5_CTL1 &= ~(USART_CTL1_CLEN | USART_CTL1_CPH | USART_CTL1_CPL);
        USART5_CTL1 |= (clen & USART_CTL1_CLEN) | (cph & USART_CTL1_CPH) | (cpl & USART_CTL1_CPL);
    } else {
        USART_CTL1(usart_periph) &= ~(USART_CTL1_CLEN | USART_CTL1_CPH | USART_CTL1_CPL);
        USART_CTL1(usart_periph) |= (clen & USART_CTL1_CLEN) | (cph & USART_CTL1_CPH) | (cpl & USART_CTL1_CPL);
    }
}

/*!
    \brief      configure guard time value in smartcard mode (API_ID(0x001EU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[in]  guat: guard time value, 0x00-0xFF
    \param[out] none
    \retval     none
*/
void usart_guard_time_config(uint32_t usart_periph, uint8_t guat)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);

        USART5_GP &= ~(USART5_GP_GUAT);
        /* configure USART5 guard time value */
        USART5_GP |= (USART5_GP_GUAT & ((uint32_t)guat << GP_GUAT_OFFSET));
    } else {
        USART_GP(usart_periph) &= ~(USART_GP_GUAT);
        /* configure USARTx(x=0,1,2) guard time value */
        USART_GP(usart_periph) |= (USART_GP_GUAT & ((uint32_t)guat << GP_GUAT_OFFSET));
    }
}

/*!
    \brief      enable smartcard mode (API_ID(0x001FU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[out] none
    \retval     none
*/
void usart_smartcard_mode_enable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);

        /* enable USART5 smartcard mode */
        USART5_CTL2 |= USART5_CTL2_SCEN;
    } else {
        /* enable USARTx(x=0,1,2) smartcard mode */
        USART_CTL2(usart_periph) |= USART_CTL2_SCEN;
    }
}

/*!
    \brief      disable smartcard mode (API_ID(0x0020U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[out] none
    \retval     none
*/
void usart_smartcard_mode_disable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* disable USART5 smartcard mode */
        USART5_CTL2 &= ~(USART5_CTL2_SCEN);
    } else {
        /* disable USARTx(x=0,1,2) smartcard mode */
        USART_CTL2(usart_periph) &= ~(USART_CTL2_SCEN);
    }
}

/*!
    \brief      enable NACK in smartcard mode (API_ID(0x0021U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[out] none
    \retval     none
*/
void usart_smartcard_mode_nack_enable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* enable USART5 NACK in smartcard mode */
        USART5_CTL2 |= USART5_CTL2_NKEN;
    } else {
        /* enable USARTx(x=0,1,2) NACK in smartcard mode */
        USART_CTL2(usart_periph) |= USART_CTL2_NKEN;
    }
}

/*!
    \brief      disable NACK in smartcard mode (API_ID(0x0022U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[out] none
    \retval     none
*/
void usart_smartcard_mode_nack_disable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* disable USART5 NACK in smartcard mode */
        USART5_CTL2 &= ~(USART5_CTL2_NKEN);
    } else {
        /* disable USARTx(x=0,1,2) NACK in smartcard mode */
        USART_CTL2(usart_periph) &= ~(USART_CTL2_NKEN);
    }
}

/*!
    \brief      configure smartcard auto-retry number (API_ID(0x0023U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[in]  scrtnum: smartcard auto-retry number, 0x00-0x07
    \param[out] none
    \retval     none
*/
void usart_smartcard_autoretry_config(uint32_t usart_periph, uint8_t scrtnum)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);

        USART5_CTL2 &= ~(USART5_CTL2_SCRTNUM);
        /* configure USART5 smartcard auto-retry number */
        USART5_CTL2 |= (USART5_CTL2_SCRTNUM & ((uint32_t)scrtnum << CTL2_SCRTNUM_OFFSET));
    } else {
        USART_CTL3(usart_periph) &= ~(USART_CTL3_SCRTNUM);
        /* configure USARTx(x=0,1,2) smartcard auto-retry number */
        USART_CTL3(usart_periph) |= (USART_CTL3_SCRTNUM & ((uint32_t)scrtnum << CTL3_SCRTNUM_OFFSET));
    }
}

/*!
    \brief      configure block length (API_ID(0x0024U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[in]  bl: block length, 0x00-0xFF
    \param[out] none
    \retval     none
*/
void usart_block_length_config(uint32_t usart_periph, uint8_t bl)
{
    if(USART5 == usart_periph) {
        USART5_RT &= ~(USART5_RT_BL);
        /* configure USART5 block length */
        USART5_RT |= (USART5_RT_BL & ((uint32_t)bl << RT_BL_OFFSET));
    } else {
        USART_RT(usart_periph) &= ~(USART_RT_BL);
        /* configure USARTx(x=0,1,2) block length */
        USART_RT(usart_periph) |= (USART_RT_BL & ((uint32_t)bl << RT_BL_OFFSET));
    }
}

/*!
    \brief      enable IrDA mode (API_ID(0x0025U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[out] none
    \retval     none
*/
void usart_irda_mode_enable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* enable USART5 IrDA mode */
        USART5_CTL2 |= USART5_CTL2_IREN;
    } else {
        /* enable USARTx(x=0,1,2)/UARTx(x=3,4) IrDA mode */
        USART_CTL2(usart_periph) |= USART_CTL2_IREN;
    }
}

/*!
    \brief      disable IrDA mode (API_ID(0x0026U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[out] none
    \retval     none
*/
void usart_irda_mode_disable(uint32_t usart_periph)
{
    if(USART5 == usart_periph) {
        /* disable USART */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);
        /* disable USART5 IrDA mode */
        USART5_CTL2 &= ~(USART5_CTL2_IREN);
    } else {
        /* disable USARTx(x=0,1,2)/UARTx(x=3,4) IrDA mode */
        USART_CTL2(usart_periph) &= ~(USART_CTL2_IREN);
    }
}

/*!
    \brief      configure the peripheral clock prescaler (API_ID(0x0027U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in]  psc: 0x00-0xFF
    \param[out] none
    \retval     none
*/
void usart_prescaler_config(uint32_t usart_periph, uint8_t psc)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);

        USART5_GP &= ~(USART5_GP_PSC);
        /* configure the psc in USART5 */
        USART5_GP |= (uint32_t)psc;
    } else {
        USART_GP(usart_periph) &= ~(USART_GP_PSC);
        /* configure the psc in USARTx(x=0,1,2)/UARTx(x=3,4) */
        USART_GP(usart_periph) |= (uint32_t)psc;
    }
}

/*!
    \brief      configure IrDA low-power (API_ID(0x0028U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in]  irlp: IrDA low-power or normal
                only one parameter can be selected which is shown as below:
      \arg        USART_IRLP_LOW: low-power
      \arg        USART_IRLP_NORMAL: normal
    \param[out] none
    \retval     none
*/
void usart_irda_lowpower_config(uint32_t usart_periph, uint32_t irlp)
{
    if(USART5 == usart_periph) {
        /* disable USART5 */
        USART5_CTL0 &= ~(USART5_CTL0_UEN);

        USART5_CTL2 &= ~(USART5_CTL2_IRLP);
        /* configure USART5 IrDA low-power */
        USART5_CTL2 |= (irlp & USART5_CTL2_IRLP);
    } else {
        USART_CTL2(usart_periph) &= ~(USART_CTL2_IRLP);
        /* configure USARTx(x=0,1,2)/UARTx(x=3,4) IrDA low-power */
        USART_CTL2(usart_periph) |= (irlp & USART_CTL2_IRLP);
    }
}

/*!
    \brief      configure hardware flow control RTS (API_ID(0x0029U))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[in]  rtsconfig: enable or disable RTS
                only one parameter can be selected which is shown as below:
      \arg        USART_RTS_ENABLE:  enable RTS
      \arg        USART_RTS_DISABLE: disable RTS
    \param[out] none
    \retval     none
*/
void usart_hardware_flow_rts_config(uint32_t usart_periph, uint32_t rtsconfig)
{
    if(USART5 == usart_periph) {
        USART5_CTL2 &= ~(USART5_CTL2_RTSEN);
        USART5_CTL2 |= (rtsconfig & USART5_CTL2_RTSEN);
    } else {
        USART_CTL2(usart_periph) &= ~(USART_CTL2_RTSEN);
        USART_CTL2(usart_periph) |= (rtsconfig & USART_CTL2_RTSEN);
    }
}

/*!
    \brief      configure hardware flow control CTS (API_ID(0x002AU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)
    \param[in]  ctsconfig: enable or disable CTS
                only one parameter can be selected which is shown as below:
      \arg        USART_CTS_ENABLE:  enable CTS
      \arg        USART_CTS_DISABLE: disable CTS
    \param[out] none
    \retval     none
*/
void usart_hardware_flow_cts_config(uint32_t usart_periph, uint32_t ctsconfig)
{
    if(USART5 == usart_periph) {
        USART5_CTL2 &= ~(USART5_CTL2_CTSEN);
        USART5_CTL2 |= (ctsconfig & USART5_CTL2_CTSEN);
    } else {
        USART_CTL2(usart_periph) &= ~(USART_CTL2_CTSEN);
        USART_CTL2(usart_periph) |= (ctsconfig & USART_CTL2_CTSEN);
    }
}

/*!
    \brief    configure hardware flow control coherence mode (API_ID(0x002BU))
    \param[in]  usart_periph: USARTx(x=0,1,2)
    \param[in]  hcm:
                only one parameter can be selected which is shown as below:
      \arg        USART_HCM_NONE: nRTS signal equals to the rxne status register
      \arg        USART_HCM_EN:   nRTS signal is set when the last data bit has been sampled
    \param[out] none
    \retval     none
*/
void usart_hardware_flow_coherence_config(uint32_t usart_periph, uint32_t hcm)
{
    if(USART5 == usart_periph) {
        USART5_CHC &= ~USART5_CHC_HCM;
        USART5_CHC |= (hcm & USART5_CHC_HCM);
    } else {
        USART_CHC(usart_periph) &= ~(USART_CHC_HCM);
        USART_CHC(usart_periph) |= (hcm & USART_CHC_HCM);
    }
}

/*!
    \brief      configure USART DMA reception (API_ID(0x002CU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in]  dmacmd: enable or disable DMA for reception
                only one parameter can be selected which is shown as below:
      \arg        USART_RECEIVE_DMA_ENABLE:  DMA enable for reception
      \arg        USART_RECEIVE_DMA_DISABLE: DMA disable for reception
    \param[out] none
    \retval     none
*/
void usart_dma_receive_config(uint32_t usart_periph, uint8_t dmacmd)
{
    uint32_t ctl = 0U;

    if(USART5 == usart_periph) {
        ctl = USART5_CTL2;
        ctl &= ~USART5_CTL2_DENR;
        /* configure USART5 DMA reception */
        USART5_CTL2 = ctl | (dmacmd & USART5_CTL2_DENR);
    } else {
        ctl = USART_CTL2(usart_periph);
        ctl &= ~USART_CTL2_DENR;
        /* configure USARTx(x=0,1,2)/UARTx(x=3,4) DMA reception */
        USART_CTL2(usart_periph) =  ctl | (dmacmd & USART_CTL2_DENR);
    }
}

/*!
    \brief      configure USART DMA transmission (API_ID(0x002DU))
    \param[in]  usart_periph: USARTx(x=0,1,2,5)/UARTx(x=3,4)
    \param[in]  dmaconfig: enable or disable DMA for transmission
                only one parameter can be selected which is shown as below:
      \arg        USART_TRANSMIT_DMA_ENABLE:  DMA enable for transmission
      \arg        USART_TRANSMIT_DMA_DISABLE: DMA disable for transmission
    \param[out] none
    \retval     none
*/
void usart_dma_transmit_config(uint32_t usart_periph, uint8_t dmacmd)
{
    uint32_t ctl = 0U;

    if(USART5 == usart_periph) {
        ctl = USART5_CTL2;
        ctl &= ~USART5_CTL2_DENT;
        /* configure USART5 DMA transmission */
        USART5_CTL2 = ctl | (dmacmd & USART5_CTL2_DENT);
    } else {
        ctl = USART_CTL2(usart_periph);
        ctl &= ~USART_CTL2_DENT;
        /* configure USARTx(x=0,1,2)/UARTx(x=3,4) DMA transmission */
        USART_CTL2(usart_periph) = ctl | (dmacmd & USART_CTL2_DENT);
    }
}

/*!
    \brief      configure USART inversion (API_ID(0x002EU))
    \param[in]  usart_periph: USARTx(x=0,1,2)
    \param[in]  invertpara: refer to enum USART_INVERT_CONFIG
                only one parameter can be selected which is shown as below:
      \arg        USART_DINV_ENABLE: data bit level inversion
      \arg        USART_DINV_DISABLE: data bit level not inversion
      \arg        USART_TXPIN_ENABLE: TX pin level inversion
      \arg        USART_TXPIN_DISABLE: TX pin level not inversion
      \arg        USART_RXPIN_ENABLE: RX pin level inversion
      \arg        USART_RXPIN_DISABLE: RX pin level not inversion
    \param[out] none
    \retval     none
*/
void usart_invert_config(uint32_t usart_periph, usart_invert_enum invertpara)
{
    /* inverted or not the USARTx(x=0,1,2) specified signal */
    switch(invertpara) {
    case USART_DINV_ENABLE:
        USART_CTL3(usart_periph) |= USART_CTL3_DINV;
        break;
    case USART_DINV_DISABLE:
        USART_CTL3(usart_periph) &= ~(USART_CTL3_DINV);
        break;
    case USART_TXPIN_ENABLE:
        USART_CTL3(usart_periph) |= USART_CTL3_TINV;
        break;
    case USART_TXPIN_DISABLE:
        USART_CTL3(usart_periph) &= ~(USART_CTL3_TINV);
        break;
    case USART_RXPIN_ENABLE:
        USART_CTL3(usart_periph) |= USART_CTL3_RINV;
        break;
    case USART_RXPIN_DISABLE:
        USART_CTL3(usart_periph) &= ~(USART_CTL3_RINV);
        break;
    default:
        break;
    }
}

/*!
    \brief    configure address of the USART (API_ID(0x002FU))
    \param[in]   usart_periph: USARTx(x=0,1,2)/UARTx(x=3,4)
    \param[in]  addr: address of USART/UART
    \param[out] none
    \retval     none
*/
void usart_address_config(uint32_t usart_periph, uint8_t addr)
{
    USART_CTL1(usart_periph) &= ~(USART_CTL1_ADDR);
    USART_CTL1(usart_periph) |= ((uint32_t)addr & USART_CTL1_ADDR);
}

/*!
    \brief    configure break frame coherence mode (API_ID(0x0030U))
    \param[in]  usart_periph: USARTx(x=0,1,2)
    \param[in]  bcm:
                only one parameter can be selected which is shown as below:
      \arg        USART_BCM_NONE: no parity error is detected
      \arg        USART_BCM_EN:   parity error is detected
    \param[out] none
    \retval     none
*/
void usart_break_frame_coherence_config(uint32_t usart_periph, uint32_t bcm)
{
    USART_CHC(usart_periph) &= ~(USART_CHC_BCM);
    USART_CHC(usart_periph) |= (bcm & USART_CHC_BCM);
}

/*!
    \brief    configure parity check coherence mode (API_ID(0x0031U))
    \param[in]   usart_periph: USARTx(x=0,1,2)/UARTx(x=3,4)
    \param[in]  pcm:
                only one parameter can be selected which is shown as below:
      \arg        USART_PCM_NONE: not check parity
      \arg        USART_PCM_EN:   check the parity
    \param[out] none
    \retval     none
*/
void usart_parity_check_coherence_config(uint32_t usart_periph, uint32_t pcm)
{
    USART_CHC(usart_periph) &= ~(USART_CHC_PCM);
    USART_CHC(usart_periph) |= (pcm & USART_CHC_PCM);
}

/*!
    \brief    get USART flag status (API_ID(0x0032U))
    \param[in]   usart_periph: USARTx(x=0,1,2)/UARTx(x=3,4)
    \param[in]  flag: USART flags, refer to usart_flag_enum
                only one parameter can be selected which is shown as below:
      \arg        USART_FLAG_CTS: CTS change flag
      \arg        USART_FLAG_LBD: LIN break detected flag
      \arg        USART_FLAG_TBE: transmit data buffer empty
      \arg        USART_FLAG_TC: transmission complete
      \arg        USART_FLAG_RBNE: read data buffer not empty
      \arg        USART_FLAG_IDLE: IDLE frame detected flag
      \arg        USART_FLAG_ORERR: overrun error
      \arg        USART_FLAG_NERR: noise error flag
      \arg        USART_FLAG_FERR: frame error flag
      \arg        USART_FLAG_PERR: parity error flag
      \arg        USART_FLAG_BSY: busy flag
      \arg        USART_FLAG_EBF: end of block flag
      \arg        USART_FLAG_RTF: receiver timeout flag
      \arg        USART_FLAG_EPERR: early parity error flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus usart_flag_get(uint32_t usart_periph, usart_flag_enum flag)
{
    FlagStatus status = RESET;

    if(RESET != (USART_REG_VAL(usart_periph, flag) & BIT(USART_BIT_POS(flag)))) {
        status = SET;
    } else {
        status = RESET;
    }
    return status;
}

/*!
    \brief    clear USART flag status (API_ID(0x0033U))
    \param[in]   usart_periph: USARTx(x=0,1,2)/UARTx(x=3,4)
    \param[in]  flag: USART flags, refer to usart_flag_enum
                only one parameter can be selected which is shown as below:
      \arg        USART_FLAG_CTS: CTS change flag
      \arg        USART_FLAG_LBD: LIN break detected flag
      \arg        USART_FLAG_TC: transmission complete
      \arg        USART_FLAG_RBNE: read data buffer not empty
      \arg        USART_FLAG_EBF: end of block flag
      \arg        USART_FLAG_RTF: receiver timeout flag
      \arg        USART_FLAG_EPERR: early parity error flag
    \param[out] none
    \retval     none
*/
void usart_flag_clear(uint32_t usart_periph, usart_flag_enum flag)
{
    if(USART_FLAG_EPERR == flag) {
        USART_REG_VAL(usart_periph, flag) &= ~BIT(USART_BIT_POS(flag));
    } else {
        USART_REG_VAL(usart_periph, flag) = ~BIT(USART_BIT_POS(flag));
    }
}

/*!
    \brief    enable USART interrupt (API_ID(0x0034U))
    \param[in]   usart_periph: USARTx(x=0,1,2)/UARTx(x=3,4)
    \param[in]  interrupt: USART interrupts, refer to usart_interrupt_enum
                only one parameter can be selected which is shown as below:
      \arg        USART_INT_PERR: parity error interrupt
      \arg        USART_INT_TBE: transmitter buffer empty interrupt
      \arg        USART_INT_TC: transmission complete interrupt
      \arg        USART_INT_RBNE: read data buffer not empty interrupt and overrun error interrupt
      \arg        USART_INT_IDLE: IDLE line detected interrupt
      \arg        USART_INT_LBD: LIN break detected interrupt
      \arg        USART_INT_ERR: error interrupt
      \arg        USART_INT_CTS: CTS interrupt
      \arg        USART_INT_RTF: interrupt enable bit of receive timeout event
      \arg        USART_INT_EBF: interrupt enable bit of end of block event
    \param[out] none
    \retval     none
*/
void usart_interrupt_enable(uint32_t usart_periph, usart_interrupt_enum interrupt)
{
    USART_REG_VAL(usart_periph, interrupt) |= BIT(USART_BIT_POS(interrupt));
}

/*!
    \brief    disable USART interrupt (API_ID(0x0035U))
    \param[in]   usart_periph: USARTx(x=0,1,2)/UARTx(x=3,4)
    \param[in]  interrupt: USART interrupts, refer to usart_interrupt_enum
                only one parameter can be selected which is shown as below:
      \arg        USART_INT_PERR: parity error interrupt
      \arg        USART_INT_TBE: transmitter buffer empty interrupt
      \arg        USART_INT_TC: transmission complete interrupt
      \arg        USART_INT_RBNE: read data buffer not empty interrupt and overrun error interrupt
      \arg        USART_INT_IDLE: IDLE line detected interrupt
      \arg        USART_INT_LBD: LIN break detected interrupt
      \arg        USART_INT_ERR: error interrupt
      \arg        USART_INT_CTS: CTS interrupt
      \arg        USART_INT_RTF: interrupt enable bit of receive timeout event
      \arg        USART_INT_EBF: interrupt enable bit of end of block event
    \param[out] none
    \retval     none
*/
void usart_interrupt_disable(uint32_t usart_periph, usart_interrupt_enum interrupt)
{
    USART_REG_VAL(usart_periph, interrupt) &= ~BIT(USART_BIT_POS(interrupt));
}

/*!
    \brief    get USART interrupt and flag status (API_ID(0x0036U))
    \param[in]   usart_periph: USARTx(x=0,1,2)/UARTx(x=3,4)
    \param[in]  int_flag: USART interrupt flags, refer to usart_interrupt_flag_enum
                only one parameter can be selected which is shown as below:
      \arg        USART_INT_FLAG_PERR: parity error interrupt and flag
      \arg        USART_INT_FLAG_TBE: transmitter buffer empty interrupt and flag
      \arg        USART_INT_FLAG_TC: transmission complete interrupt and flag
      \arg        USART_INT_FLAG_RBNE: read data buffer not empty interrupt and flag
      \arg        USART_INT_FLAG_RBNE_ORERR: read data buffer not empty interrupt and overrun error flag
      \arg        USART_INT_FLAG_IDLE: IDLE line detected interrupt and flag
      \arg        USART_INT_FLAG_LBD: LIN break detected interrupt and flag
      \arg        USART_INT_FLAG_CTS: CTS interrupt and flag
      \arg        USART_INT_FLAG_ERR_ORERR: error interrupt and overrun error
      \arg        USART_INT_FLAG_ERR_NERR: error interrupt and noise error flag
      \arg        USART_INT_FLAG_ERR_FERR: error interrupt and frame error flag
      \arg        USART_INT_FLAG_EBF: interrupt enable bit of end of block event and flag
      \arg        USART_INT_FLAG_RTF: interrupt enable bit of receive timeout event and flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus usart_interrupt_flag_get(uint32_t usart_periph, usart_interrupt_flag_enum int_flag)
{
    FlagStatus status = RESET;
    uint32_t intenable = 0U, flagstatus = 0U;
    /* get the interrupt enable bit status */
    intenable = (USART_REG_VAL(usart_periph, int_flag) & BIT(USART_BIT_POS(int_flag)));
    /* get the corresponding flag bit status */
    flagstatus = (USART_REG_VAL2(usart_periph, int_flag) & BIT(USART_BIT_POS2(int_flag)));

    if((0U != flagstatus) && (0U != intenable)) {
        status = SET;
    } else {
        status = RESET;
    }
    return status;
}

/*!
    \brief    clear interrupt flag and flag status (API_ID(0x0037U))
    \param[in]   usart_periph: USARTx(x=0,1,2)/UARTx(x=3,4)
    \param[in]  int_flag: USART interrupt flags, refer to usart_interrupt_flag_enum
                only one parameter can be selected which is shown as below:
      \arg        USART_INT_FLAG_CTS: CTS change flag
      \arg        USART_INT_FLAG_LBD: LIN break detected flag
      \arg        USART_INT_FLAG_TC: transmission complete
      \arg        USART_INT_FLAG_RBNE: read data buffer not empty
      \arg        USART_INT_FLAG_EBF: end of block flag
      \arg        USART_INT_FLAG_RTF: receiver timeout flag
    \param[out] none
    \retval     none
*/
void usart_interrupt_flag_clear(uint32_t usart_periph, usart_interrupt_flag_enum int_flag)
{
    USART_REG_VAL2(usart_periph, int_flag) = ~BIT(USART_BIT_POS2(int_flag));
}

/*!
    \brief      enable USART2 infrared modulation function (API_ID(0x0038U))
    \param[in]  none
    \param[out] none
    \retval     none

*/
void usart2_im_enable(void)
{
    USART_IMCTL |= USART_IMCTL_IMEN;
}

/*!
    \brief      disable USART2 infrared modulation function (API_ID(0x0039U))
    \param[in]  none
    \param[out] none
    \retval     none

*/
void usart2_im_disable(void)
{
    USART_IMCTL &= ~USART_IMCTL_IMEN;
}

/*!
    \brief      USART2 infrared modulation output polarity selection (API_ID(0x003AU))
    \param[in]  mode: infrared modulation output polarity selection
                only one parameter can be selected which is shown as below:
      \arg        USART_IM_OPSEL_POSITIVE: positive polarity
      \arg        USART_IM_OPSEL_NEGATIVE: negative polarity
    \param[out] none
    \retval     none
*/
void usart2_im_polarity_selection(uint32_t mode)
{
    USART_IMCTL &= ~USART_IMCTL_OPSEL;
    USART_IMCTL |= mode & USART_IMCTL_OPSEL;
}

/*!
    \brief      USART2 infrared modulation waveform duty cycle set (API_ID(0x003BU))
    \param[in]  duty_select: infrared modulation waveform duty cycle configuration
      \arg        USART_IM_DUTY_50_PERCENT: 50%
      \arg        USART_IM_DUTY_25_PERCENT: 25%
      \arg        USART_IM_DUTY_12_1_PERCENT: 12.5%
      \arg        USART_IM_DUTY_6_25_PERCENT: 6.25%
    \param[out] none
    \retval     none

*/
void usart2_im_duty_cycle_set(uint32_t duty_select)
{
    uint32_t reg = 0U;

    reg = USART_IMPW;
    reg &= ~USART_IMPW_WFCFG;
    reg |= duty_select & USART_IMPW_WFCFG;
    USART_IMPW = reg;
}

/*!
    \brief      USART2 infrared modulation clock frequency division set (API_ID(0x003CU))
    \param[in]  div: infrared modulation clock frequency division
    \param[out] none
    \retval     none

*/
void usart2_im_clock_div(uint8_t div)
{
    USART_IMPRE &= ~USART_IIMPRE_CFDIV;
    USART_IMPRE |= (uint32_t)div & USART_IIMPRE_CFDIV;
}

/*!
    \brief      configure USART5 inverted (API_ID(0x003DU))
    \param[in]  invertpara: refer to enum USART_INVERT_CONFIG
                only one parameter can be selected which is shown as below:
      \arg        USART5_DINV_ENABLE: data bit level inversion
      \arg        USART5_DINV_DISABLE: data bit level not inversion
      \arg        USART5_TXPIN_ENABLE: TX pin level inversion
      \arg        USART5_TXPIN_DISABLE: TX pin level not inversion
      \arg        USART5_RXPIN_ENABLE: RX pin level inversion
      \arg        USART5_RXPIN_DISABLE: RX pin level not inversion
      \arg        USART5_SWAP_ENABLE: swap TX/RX pins
      \arg        USART5_SWAP_DISABLE: not swap TX/RX pins
    \param[out] none
    \retval     none
*/
void usart5_invert_config(usart5_invert_enum invertpara)
{
    /* inverted or not the USART5 specified signal */
    switch(invertpara) {
    case USART5_DINV_ENABLE:
        USART5_CTL1 |= USART5_CTL1_DINV;
        break;
    case USART5_DINV_DISABLE:
        USART5_CTL1 &= ~(USART5_CTL1_DINV);
        break;
    case USART5_TXPIN_ENABLE:
        USART5_CTL1 |= USART5_CTL1_TINV;
        break;
    case USART5_TXPIN_DISABLE:
        USART5_CTL1 &= ~(USART5_CTL1_TINV);
        break;
    case USART5_RXPIN_ENABLE:
        USART5_CTL1 |= USART5_CTL1_RINV;
        break;
    case USART5_RXPIN_DISABLE:
        USART5_CTL1 &= ~(USART5_CTL1_RINV);
        break;
    case USART5_SWAP_ENABLE:
        USART5_CTL1 |= USART5_CTL1_STRP;
        break;
    case USART5_SWAP_DISABLE:
        USART5_CTL1 &= ~(USART5_CTL1_STRP);
        break;
    default:
        break;
    }
}

/*!
    \brief      USART5 enable the USART overrun function (API_ID(0x003EU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_overrun_enable(void)
{
    USART5_CTL0 &= ~USART5_CTL0_UEN;
    /* enable overrun function */
    USART5_CTL2 &= ~USART5_CTL2_OVRD;
}

/*!
    \brief      disable the USART5 overrun function (API_ID(0x003FU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_overrun_disable(void)
{
    USART5_CTL0 &= ~(USART5_CTL0_UEN);
    /* disable overrun function */
    USART5_CTL2 |= USART5_CTL2_OVRD;
}

/*!
    \brief      USART5 enable command (API_ID(0x0040U))
    \param[in]  cmdtype: command type
                only one parameter can be selected which is shown as below:
      \arg        USART5_CMD_SBKCMD: send break command
      \arg        USART5_CMD_MMCMD: mute mode command
      \arg        USART5_CMD_RXFCMD: receive data flush command
      \arg        USART5_CMD_TXFCMD: transmit data flush request
    \param[out] none
    \retval     none
*/
void usart5_command_enable(uint32_t cmdtype)
{
    USART5_CMD |= (cmdtype & USART5_CMD_MASK);
}

/*!
    \brief      USART5 enable address 0 match mode (API_ID(0x0041U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_address_0_match_mode_enable(void)
{
    /* disable USART5 */
    USART5_CTL0 &= ~USART5_CTL0_UEN;
    /* enable address 0 match mode */
    USART5_CTL1 |= USART5_CTL1_AMEN0;
}

/*!
    \brief      USART5 disable address 0 match mode (API_ID(0x0042U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_address_0_match_mode_disable(void)
{
    /* disable USART5 */
    USART5_CTL0 &= ~USART5_CTL0_UEN;
    /* disable address 0 match mode */
    USART5_CTL1 &= ~USART5_CTL1_AMEN0;
}

/*!
    \brief      USART5 enable address 1 match mode (API_ID(0x0043U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_address_1_match_mode_enable(void)
{
    /* disable USART5 */
    USART5_CTL0 &= ~USART5_CTL0_UEN;
    /* enable address 1 match mode */
    USART5_CTL2 |= USART5_CTL2_AMEN1;
}

/*!
    \brief      USART5 disable address 1 match mode (API_ID(0x0044U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_address_1_match_mode_disable(void)
{
    /* disable USART5 */
    USART5_CTL0 &= ~USART5_CTL0_UEN;
    /* disable address 1 match mode */
    USART5_CTL2 &= ~USART5_CTL2_AMEN1;
}

/*!
    \brief      configure address 0 of the USART5 (API_ID(0x0045U))
    \param[in]  addr: 0x00-0xFF, address of USART terminal
    \param[out] none
    \retval     none
*/
void usart5_address_0_config(uint8_t addr)
{
    /* disable USART */
    USART5_CTL0 &= ~USART5_CTL0_UEN;
    USART5_CTL1 &= ~USART5_CTL1_ADDR0;
    USART5_CTL1 |= (((uint32_t)addr) << CTL1_ADDR0_OFFSET) & USART5_CTL1_ADDR0;
}

/*!
    \brief      configure address 1 of the USART5 (API_ID(0x0046U))
    \param[in]  addr: 0x00-0xFF, address of USART terminal
    \param[out] none
    \retval     none
*/
void usart5_address_1_config(uint8_t addr)
{
    /* disable USART5 */
    USART5_CTL0 &= ~USART5_CTL0_UEN;
    USART5_CTL2 &= ~USART5_CTL2_ADDR1;
    USART5_CTL2 |= (((uint32_t)addr) << CTL2_ADDR1_OFFSET) & USART5_CTL2_ADDR1;
}

/*!
    \brief      USART5 configure address 0 detection mode (API_ID(0x0047U))
    \param[in]  addmod: address detection mode
                only one parameter can be selected which is shown as below:
      \arg        USART5_ADDM0_4BIT: 4 bits
      \arg        USART5_ADDM0_FULLBIT: full bits
    \param[out] none
    \retval     none
*/
void usart5_address_0_detection_mode_config(uint32_t addmod)
{
    /* disable USART5 */
    USART5_CTL0 &= ~USART5_CTL0_UEN;
    USART5_CTL1 &= ~USART5_CTL1_ADDM0;
    USART5_CTL1 |= addmod & USART5_CTL1_ADDM0;
}

/*!
    \brief      USART5 configure address 1 detection mode (API_ID(0x0048U))
    \param[in]  addmod: address detection mode
                only one parameter can be selected which is shown as below:
      \arg        USART5_ADDM1_4BIT: 4 bits
      \arg        USART5_ADDM1_FULLBIT: full bits
    \param[out] none
    \retval     none
*/
void usart5_address_1_detection_mode_config(uint32_t addmod)
{
    /* disable USART5 */
    USART5_CTL0 &= ~USART5_CTL0_UEN;
    USART5_CTL2 &= ~USART5_CTL2_ADDM1;
    USART5_CTL2 |= addmod & USART5_CTL2_ADDM1;
}

/*!
    \brief      USART5 enable early NACK in smartcard mode (API_ID(0x0049U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_smartcard_mode_early_nack_enable(void)
{
    USART5_FCS |= USART5_FCS_ELNACK;
}

/*!
    \brief      USART5 disable early NACK in smartcard mode (API_ID(0x004AU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_smartcard_mode_early_nack_disable(void)
{
    USART5_FCS &= ~USART5_FCS_ELNACK;
}

/*!
    \brief      USART5 enable RS485 driver (API_ID(0x004BU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_rs485_driver_enable(void)
{
    /* disable USART5 */
    USART5_CTL0 &= ~USART5_CTL0_UEN;

    USART5_CTL2 |= USART5_CTL2_DEM;
}

/*!
    \brief      USART5 disable RS485 driver (API_ID(0x004CU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_rs485_driver_disable(void)
{
    /* disable USART5 */
    USART5_CTL0 &= ~USART5_CTL0_UEN;

    USART5_CTL2 &= ~USART5_CTL2_DEM;
}
/*!
    \brief      USART5 configure driver enable assertion time (API_ID(0x004DU))
    \param[in]  deatime: 0x00000000-0x0000001F
    \param[out] none
    \retval     none
*/
void usart5_driver_assertime_config(uint32_t deatime)
{
    /* disable USART5 */
    USART5_CTL0 &= ~USART5_CTL0_UEN;

    USART5_CTL0 &= ~USART5_CTL0_DEA;
    USART5_CTL0 |= USART5_CTL0_DEA & (deatime << CTL0_DEA_OFFSET);
}

/*!
    \brief      USART5 configure driver enable de-assertion time (API_ID(0x004EU))
    \param[in]  dedtime: 0x00000000-0x0000001F
    \param[out] none
    \retval     none
*/
void usart5_driver_deassertime_config(uint32_t dedtime)
{
    /* disable USART5 */
    USART5_CTL0 &= ~USART5_CTL0_UEN;

    USART5_CTL0 &= ~(USART5_CTL0_DED);
    USART5_CTL0 |= USART5_CTL0_DED & (dedtime << CTL0_DED_OFFSET);
}

/*!
    \brief      USART5 configure driver enable polarity mode (API_ID(0x004FU))
    \param[in]  dep: DE signal
                only one parameter can be selected which is shown as below:
      \arg        USART5_DEP_HIGH: DE signal is active high
      \arg        USART5_DEP_LOW: DE signal is active low
    \param[out] none
    \retval     none
*/
void usart5_depolarity_config(uint32_t dep)
{
    /* disable USART5 */
    USART5_CTL0 &= ~(USART5_CTL0_UEN);

    /* reset DEP bit */
    USART5_CTL2 &= ~USART5_CTL2_DEP;
    USART5_CTL2 |= USART5_CTL2_DEP & dep;
}

/*!
    \brief      USART5 enable DMA on reception error (API_ID(0x0050U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_reception_error_dma_enable(void)
{
    /* disable USART5 */
    USART5_CTL0 &= ~(USART5_CTL0_UEN);

    USART5_CTL2 &= ~(USART5_CTL2_DDRE);
}

/*!
    \brief      USART5 disable DMA on reception error (API_ID(0x0051U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_reception_error_dma_disable(void)
{
    /* disable USART5 */
    USART5_CTL0 &= ~(USART5_CTL0_UEN);

    USART5_CTL2 |= USART5_CTL2_DDRE;
}

/*!
    \brief      enable USART5 to wakeup the mcu from deep-sleep mode (API_ID(0x0052U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_wakeup_enable(void)
{
    USART5_CTL0 |= USART5_CTL0_UESM;
}

/*!
    \brief      disable USART5 to wakeup the mcu from deep-sleep mode (API_ID(0x0053U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_wakeup_disable(void)
{
    USART5_CTL0 &= ~USART5_CTL0_UESM;
}

/*!
    \brief      configure the USART5 wakeup mode from deep-sleep mode (API_ID(0x0054U))
    \param[in]  wum: wakeup mode
                only one parameter can be selected which is shown as below:
      \arg        USART5_WUM_ADDR: WUF active on address match
      \arg        USART5_WUM_STARTB: WUF active on start bit
      \arg        USART5_WUM_RBNE: WUF active on RBNE
    \param[out] none
    \retval     none
*/
void usart5_wakeup_mode_config(uint32_t wum)
{
    /* disable USART5 */
    USART5_CTL0 &= ~(USART5_CTL0_UEN);
    /* reset WUM bit */
    USART5_CTL2 &= ~USART5_CTL2_WUM;
    USART5_CTL2 |= wum & USART5_CTL2_WUM;
}

/*!
    \brief      USART5 enable FIFO (API_ID(0x0055U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_fifo_enable(void)
{
    /* disable USART5 */
    USART5_CTL0 &= ~USART5_CTL0_UEN;
    /* set FEN bit */
    USART5_FCS |= USART5_FCS_FEN;
}

/*!
    \brief      USART5 disable FIFO (API_ID(0x0056U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_fifo_disable(void)
{
    /* disable USART5 */
    USART5_CTL0 &= ~USART5_CTL0_UEN;
    /* reset FEN bit */
    USART5_FCS &= ~USART5_FCS_FEN;
}

/*!
    \brief      USART5 configure transmit FIFO threshold (API_ID(0x0057U))
    \param[in]  txthreshold: transmit FIFO threshold
                only one parameter can be selected which is shown as below:
      \arg        USART5_TFTCFG_THRESHOLD_1_8: transmit FIFO reaches 1/8 of its depth
      \arg        USART5_TFTCFG_THRESHOLD_1_4: transmit FIFO reaches 1/4 of its depth
      \arg        USART5_TFTCFG_THRESHOLD_1_2: transmit FIFO reaches 1/2 of its depth
      \arg        USART5_TFTCFG_THRESHOLD_3_4: transmit FIFO reaches 3/4 of its depth
      \arg        USART5_TFTCFG_THRESHOLD_7_8: transmit FIFO reaches 7/8 of its depth
      \arg        USART5_TFTCFG_THRESHOLD_EMPTY: transmit FIFO becomes empty
    \param[out] none
    \retval     none
*/
void usart5_transmit_fifo_threshold_config(uint32_t txthreshold)
{
    USART5_FCS &= ~(USART5_FCS_TFTCFG);
    USART5_FCS |= txthreshold & USART5_FCS_TFTCFG;
}

/*!
    \brief      USART5 configure receive FIFO threshold (API_ID(0x0058U))
    \param[in]  rxthreshold: receive FIFO threshold
                only one parameter can be selected which is shown as below:
      \arg        USART5_RFTCFG_THRESHOLD_1_8: receive FIFO reaches 1/8 of its depth
      \arg        USART5_RFTCFG_THRESHOLD_1_4: receive FIFO reaches 1/4 of its depth
      \arg        USART5_RFTCFG_THRESHOLD_1_2: receive FIFO reaches 1/2 of its depth
      \arg        USART5_RFTCFG_THRESHOLD_3_4: receive FIFO reaches 3/4 of its depth
      \arg        USART5_RFTCFG_THRESHOLD_7_8: receive FIFO reaches 7/8 of its depth
      \arg        USART5_RFTCFG_THRESHOLD_FULL: receive FIFO becomes full
    \param[out] none
    \retval     none
*/
void usart5_receive_fifo_threshold_config(uint32_t rxthreshold)
{
    USART5_FCS &= ~(USART5_FCS_RFTCFG);
    USART5_FCS |= rxthreshold & USART5_FCS_RFTCFG;
}

/*!
    \brief      USART5 read receive FIFO counter number (API_ID(0x0059U))
    \param[in]  none
    \param[out] none
    \retval     uint8_t: receive FIFO counter number
*/
uint8_t usart5_receive_fifo_counter_number(void)
{
    uint32_t cnt = 0U;

    cnt |= GET_BITS(USART5_FCS, 12U, 14U);
    cnt |= GET_BITS(USART5_FCS, 1U, 2U) << FCS_RFCNT_3_4_OFFSET;

    return (uint8_t)cnt;
}

/*!
    \brief      USART5 enable loopback (API_ID(0x005AU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_loopback_enable(void)
{
    /* disable USART5 */
    USART5_CTL0 &= ~(USART5_CTL0_UEN);
    /* set USART5_CTL1_LBEN bit */
    USART5_CTL1 |= USART5_CTL1_LBEN;
}

/*!
    \brief      USART5 disable loopback (API_ID(0x005BU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void usart5_loopback_disable(void)
{
    /* disable USART5 */
    USART5_CTL0 &= ~(USART5_CTL0_UEN);
    /* clear USART5_CTL1_LBEN bit */
    USART5_CTL1 &= ~(USART5_CTL1_LBEN);
}

/*!
    \brief      USART5 get flag in STAT/CHC/FCS register (API_ID(0x005CU))
    \param[in]  flag: flag type
                only one parameter can be selected which is shown as below:
      \arg        USART5_FLAG_PERR: parity error flag
      \arg        USART5_FLAG_FERR: frame error flag
      \arg        USART5_FLAG_NERR: noise error flag
      \arg        USART5_FLAG_ORERR: overrun error
      \arg        USART5_FLAG_IDLE: idle line detected flag
      \arg        USART5_FLAG_RFNE: receive FIFO not empty(when FIFO is enabled)
      \arg        USART5_FLAG_RBNE: read data buffer not empty(when FIFO is disabled)
      \arg        USART5_FLAG_TC: transmission completed
      \arg        USART5_FLAG_TFNF: transmit FIFO not full(when FIFO is enabled)
      \arg        USART5_FLAG_TBE: transmit data register empty(when FIFO is disabled)
      \arg        USART5_FLAG_LBD: LIN break detected flag
      \arg        USART5_FLAG_CTSF: CTS change flag
      \arg        USART5_FLAG_CTS: CTS level
      \arg        USART5_FLAG_RT: receiver timeout flag
      \arg        USART5_FLAG_EB: end of block flag
      \arg        USART5_FLAG_BSY: busy flag
      \arg        USART5_FLAG_AM0: address 0 match flag
      \arg        USART5_FLAG_AM1: address 1 match flag
      \arg        USART5_FLAG_SB: send break flag
      \arg        USART5_FLAG_RWU: receiver wakeup from mute mode.
      \arg        USART5_FLAG_WU: wakeup from deep-sleep mode flag
      \arg        USART5_FLAG_TEA: transmit enable acknowledge flag
      \arg        USART5_FLAG_REA: receive enable acknowledge flag
      \arg        USART5_FLAG_EPERR: early parity error flag
      \arg        USART5_FLAG_RFE: receive FIFO empty flag
      \arg        USART5_FLAG_RFF: receive FIFO full flag
      \arg        USART5_FLAG_TFT: transmit FIFO threshold flag
      \arg        USART5_FLAG_TFE: transmit FIFO empty flag
      \arg        USART5_FLAG_TFF: transmit FIFO full flag
      \arg        USART5_FLAG_RFT: receive FIFO threshold flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus usart5_flag_get(usart5_flag_enum flag)
{
    FlagStatus status;

    if(RESET != (USART_REG_VAL(USART5, flag) & BIT(USART_BIT_POS(flag)))) {
        status = SET;
    } else {
        status = RESET;
    }

    return status;
}

/*!
    \brief      USART5 clear USART status (API_ID(0x005DU))
    \param[in]  flag: flag type
                only one parameter can be selected which is shown as below:
      \arg        USART5_FLAG_PERR: parity error flag
      \arg        USART5_FLAG_FERR: frame error flag
      \arg        USART5_FLAG_NERR: noise detected flag
      \arg        USART5_FLAG_ORERR: overrun error flag
      \arg        USART5_FLAG_IDLE: idle line detected flag
      \arg        USART5_FLAG_TC: transmission complete flag
      \arg        USART5_FLAG_LBD: LIN break detected flag
      \arg        USART5_FLAG_CTSF: CTS change flag
      \arg        USART5_FLAG_RT: receiver timeout flag
      \arg        USART5_FLAG_EB: end of block flag
      \arg        USART5_FLAG_AM0: address 0 match flag
      \arg        USART5_FLAG_AM1: address 1 match flag
      \arg        USART5_FLAG_WU: wakeup from deep-sleep mode flag
      \arg        USART5_FLAG_EPERR: early parity error flag
      \arg        USART5_FLAG_TFE: transmit FIFO empty flag
    \param[out] none
    \retval     none
*/
void usart5_flag_clear(usart5_flag_enum flag)
{
    if(USART5_FLAG_AM1 == flag) {
        USART5_INTC |= USART5_INTC_AMC1;
    } else if(USART5_FLAG_EPERR == flag) {
        USART5_CHC &= (uint32_t)(~USART5_CHC_EPERR);
    } else if(USART5_FLAG_TFE == flag) {
        USART5_FCS |= USART5_FCS_TFEC;
    } else {
        USART5_INTC |= BIT(USART_BIT_POS(flag));
    }
}

/*!
    \brief      USART5 enable USART interrupt (API_ID(0x005EU))
    \param[in]  interrupt: interrupt type
                only one parameter can be selected which is shown as below:
      \arg        USART5_INT_IDLE: idle interrupt
      \arg        USART5_INT_RFNE: receive FIFO not empty interrupt and overrun error interrupt(when FIFO is enabled)
      \arg        USART5_INT_RBNE: read data buffer not empty interrupt and overrun error interrupt enable interrupt(when FIFO is disabled)
      \arg        USART5_INT_TC: transmission complete interrupt
      \arg        USART5_INT_TFNF: transmit FIFO not full interrupt(when FIFO is enabled)
      \arg        USART5_INT_TBE: transmit data register empty interrupt(when FIFO is disabled)
      \arg        USART5_INT_PERR: parity error interrupt
      \arg        USART5_INT_AM0: address 0 match interrupt
      \arg        USART5_INT_AM1: address 1 match interrupt
      \arg        USART5_INT_RT: receiver timeout interrupt
      \arg        USART5_INT_EB: end of block interrupt
      \arg        USART5_INT_LBD: LIN break detection interrupt
      \arg        USART5_INT_ERR: error interrupt enable in multi-buffer communication
      \arg        USART5_INT_CTS: CTS interrupt
      \arg        USART5_INT_WU: wakeup from deep-sleep mode interrupt
      \arg        USART5_INT_TFE: transmit FIFO empty interrupt
      \arg        USART5_INT_TFT: transmit FIFO threshold interrupt
      \arg        USART5_INT_RFT: receive FIFO threshold interrupt
      \arg        USART5_INT_RFF: receive FIFO full interrupt
    \param[out] none
    \retval     none
*/
void usart5_interrupt_enable(usart5_interrupt_enum interrupt)
{
    USART_REG_VAL(USART5, interrupt) |= BIT(USART_BIT_POS(interrupt));
}

/*!
    \brief      USART5 disable USART interrupt (API_ID(0x005FU))
    \param[in]  interrupt: interrupt type
                only one parameter can be selected which is shown as below:
      \arg        USART5_INT_IDLE: idle interrupt
      \arg        USART5_INT_RFNE: receive FIFO not empty interrupt and overrun error interrupt(when FIFO is enabled)
      \arg        USART5_INT_RBNE: read data buffer not empty interrupt and overrun error interrupt enable interrupt(when FIFO is disabled)
      \arg        USART5_INT_TC: transmission complete interrupt
      \arg        USART5_INT_TFNF: transmit FIFO not full interrupt(when FIFO is enabled)
      \arg        USART5_INT_TBE: transmit data register empty interrupt(when FIFO is disabled)
      \arg        USART5_INT_PERR: parity error interrupt
      \arg        USART5_INT_AM0: address 0 match interrupt
      \arg        USART5_INT_AM1: address 1 match interrupt
      \arg        USART5_INT_RT: receiver timeout interrupt
      \arg        USART5_INT_EB: end of block interrupt
      \arg        USART5_INT_LBD: LIN break detection interrupt
      \arg        USART5_INT_ERR: error interrupt enable in multi-buffer communication
      \arg        USART5_INT_CTS: CTS interrupt
      \arg        USART5_INT_WU: wakeup from deep-sleep mode interrupt
      \arg        USART5_INT_TFE: transmit FIFO empty interrupt
      \arg        USART5_INT_TFT: transmit FIFO threshold interrupt
      \arg        USART5_INT_RFT: receive FIFO threshold interrupt
      \arg        USART5_INT_RFF: receive FIFO full interrupt
    \param[out] none
    \retval     none
*/
void usart5_interrupt_disable(usart5_interrupt_enum interrupt)
{
    USART_REG_VAL(USART5, interrupt) &= ~BIT(USART_BIT_POS(interrupt));
}

/*!
    \brief      USART5 get USART interrupt and flag status (API_ID(0x0060U))
    \param[in]  int_flag: interrupt and flag type, refer to usart_interrupt_flag_enum
                only one parameter can be selected which is shown as below:
      \arg        USART5_INT_FLAG_EB: end of block interrupt and flag
      \arg        USART5_INT_FLAG_RT: receiver timeout interrupt and flag
      \arg        USART5_INT_FLAG_AM0: address 0 match interrupt and flag
      \arg        USART5_INT_FLAG_AM1: address 1 match interrupt and flag
      \arg        USART5_INT_FLAG_PERR: parity error interrupt and flag
      \arg        USART5_INT_FLAG_TBE: transmitter buffer empty interrupt and flag(when FIFO is disabled)
      \arg        USART5_INT_FLAG_TFNF: transmit FIFO not full interrupt and flag(when FIFO is enabled)
      \arg        USART5_INT_FLAG_TC: transmission complete interrupt and flag
      \arg        USART5_INT_FLAG_RBNE: read data buffer not empty interrupt and flag(when FIFO is disabled)
      \arg        USART5_INT_FLAG_RFNE: receive FIFO not empty interrupt and flag(when FIFO is enabled)
      \arg        USART5_INT_FLAG_RBNE_ORERR: read data buffer not empty interrupt and overrun error flag(when FIFO is disabled)
      \arg        USART5_INT_FLAG_RFNE_ORERR: receive FIFO not empty interrupt and overrun error flag(when FIFO is enabled)
      \arg        USART5_INT_FLAG_IDLE: IDLE line detected interrupt and flag
      \arg        USART5_INT_FLAG_LBD: LIN break detected interrupt and flag
      \arg        USART5_INT_FLAG_WU: wakeup from deep-sleep mode interrupt and flag
      \arg        USART5_INT_FLAG_CTS: CTS interrupt and flag
      \arg        USART5_INT_FLAG_ERR_NERR: error interrupt and noise error flag
      \arg        USART5_INT_FLAG_ERR_ORERR: error interrupt and overrun error
      \arg        USART5_INT_FLAG_ERR_FERR: error interrupt and frame error flag
      \arg        USART5_INT_FLAG_TFT: transmit FIFO threshold interrupt and flag
      \arg        USART5_INT_FLAG_TFE: transmit FIFO empty interrupt and flag
      \arg        USART5_INT_FLAG_RFT: receive FIFO threshold interrupt and flag
      \arg        USART5_INT_FLAG_RFF: receive FIFO full interrupt and flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus usart5_interrupt_flag_get(usart5_interrupt_flag_enum int_flag)
{
    uint32_t intenable = 0U, flagstatus = 0U;
    FlagStatus status;

    /* get the interrupt enable bit status */
    intenable = (USART_REG_VAL(USART5, int_flag) & BIT(USART_BIT_POS(int_flag)));
    /* get the corresponding flag bit status */
    flagstatus = (USART_REG_VAL2(USART5, int_flag) & BIT(USART_BIT_POS2(int_flag)));

    if(flagstatus && intenable) {
        status = SET;
    } else {
        status = RESET;
    }

    return status;
}

/*!
    \brief      clear USART interrupt flag (API_ID(0x0061U))
    \param[in]  int_flag: USART interrupt flag
                only one parameter can be selected which is shown as below:
      \arg        USART5_INT_FLAG_PERR: parity error flag
      \arg        USART5_INT_FLAG_ERR_FERR: frame error flag
      \arg        USART5_INT_FLAG_ERR_NERR: noise detected flag
      \arg        USART5_INT_FLAG_RBNE_ORERR: read data buffer not empty interrupt and overrun error flag
      \arg        USART5_INT_FLAG_ERR_ORERR: error interrupt and overrun error
      \arg        USART5_INT_FLAG_IDLE: idle line detected flag
      \arg        USART5_INT_FLAG_TC: transmission complete flag
      \arg        USART5_INT_FLAG_LBD: LIN break detected flag
      \arg        USART5_INT_FLAG_CTS: CTS change flag
      \arg        USART5_INT_FLAG_RT: receiver timeout flag
      \arg        USART5_INT_FLAG_EB: end of block flag
      \arg        USART5_INT_FLAG_AM0: address 0 match flag
      \arg        USART5_INT_FLAG_AM1: address 1 match flag
      \arg        USART5_INT_FLAG_WU: wakeup from deep-sleep mode flag
      \arg        USART5_INT_FLAG_RFT: receive FIFO threshold reach interrupt and flag
      \arg        USART5_INT_FLAG_RFF: receive FIFO full interrupt and flag
      \arg        USART5_INT_FLAG_TFE: transmit FIFO empty interrupt and flag
    \param[out] none
    \retval     none
*/
void usart5_interrupt_flag_clear(usart5_interrupt_flag_enum int_flag)
{
    if(USART5_INT_FLAG_TFE == int_flag) {
        USART5_FCS |= USART5_FCS_TFEC;
    } else if(USART5_INT_FLAG_RFF == int_flag) {
        USART5_FCS &= (uint32_t)(~USART5_FCS_RFFIF);
    } else if(USART5_INT_FLAG_RFT == int_flag) {
        USART5_FCS &= (uint32_t)(~USART5_FCS_RFTIF);
    } else {
        USART5_INTC |= BIT(USART_BIT_POS2(int_flag));
    }
}
