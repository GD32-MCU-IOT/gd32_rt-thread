/*!
    \file    gd32e53x_icache.c
    \brief   ICACHE driver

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

#include "gd32e53x_icache.h"

/*!
    \brief      enable icache (API_ID(0x0001U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void icache_enable(void)
{
    ICACHE_CTL |= ICACHE_CTL_EN;
}

/*!
    \brief      disable icache (API_ID(0x0002U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void icache_disable(void)
{
    /* disable icache */
    ICACHE_CTL &= ICACHE_CTL_DEFAULT;
    /* disable memory remap */
    icache_remap_disable(ICACHE_REMAP_REGION_0);
    icache_remap_disable(ICACHE_REMAP_REGION_1);
    icache_remap_disable(ICACHE_REMAP_REGION_2);
    icache_remap_disable(ICACHE_REMAP_REGION_3);
    /* reset and disable monitor */
    icache_monitor_reset(ICACHE_MONITOR_RESET_HIT_MISS);
    icache_monitor_disable(ICACHE_MONITOR_HIT_MISS);
}

/*!
    \brief      enable the icache monitor (API_ID(0x0003U))
    \param[in]  monitor_source: the monitor to be enabled
                only one parameter can be selected which is shown as below:
      \arg        ICACHE_MONITOR_HIT: hit monitor
      \arg        ICACHE_MONITOR_MISS: miss monitor
      \arg        ICACHE_MONITOR_HIT_MISS: hit and miss monitor
    \param[out] none
    \retval     none
*/
void icache_monitor_enable(uint32_t monitor_source)
{
    ICACHE_CTL |= (monitor_source & (ICACHE_CTL_HMEN | ICACHE_CTL_MMEN));
}

/*!
    \brief      disable the icache monitor (API_ID(0x0004U))
    \param[in]  monitor_source: the monitor to be disabled
                only one parameter can be selected which is shown as below:
      \arg        ICACHE_MONITOR_HIT: hit monitor
      \arg        ICACHE_MONITOR_MISS: miss monitor
      \arg        ICACHE_MONITOR_HIT_MISS: hit and miss monitor
    \param[out] none
    \retval     none
*/
void icache_monitor_disable(uint32_t monitor_source)
{
    ICACHE_CTL &= ~(monitor_source & (ICACHE_CTL_HMEN | ICACHE_CTL_MMEN));
}

/*!
    \brief      reset the icache monitor (API_ID(0x0005U))
    \param[in]  reset_monitor_source: the monitor to be reset
                only one parameter can be selected which is shown as below:
      \arg        ICACHE_MONITOR_RESET_HIT: hit monitor
      \arg        ICACHE_MONITOR_RESET_MISS: miss monitor
      \arg        ICACHE_MONITOR_RESET_HIT_MISS: hit and miss monitor
    \param[out] none
    \retval     none
*/
void icache_monitor_reset(uint32_t reset_monitor_source)
{
    ICACHE_CTL |= (reset_monitor_source & (ICACHE_CTL_HMRST | ICACHE_CTL_MMRST));
    ICACHE_CTL &= ~(reset_monitor_source & (ICACHE_CTL_HMRST | ICACHE_CTL_MMRST));
}

/*!
    \brief      configure icache way (associativity mode) (API_ID(0x0006U))
    \param[in]  none
    \param[out] none
    \retval     ErrStatus: status of result(SUCCESS or ERROR)
*/
ErrStatus icache_way_configure(void)
{
    ErrStatus reval = SUCCESS;
    if(ENABLE == (ICACHE_CTL & ICACHE_CTL_EN)) {
        reval = ERROR;
    } else {
        ICACHE_CTL |= ICACHE_CTL_AMSEL;
    }
    return reval;
}

/*!
    \brief      select icache burst type (API_ID(0x0007U))
    \param[in]  burst_type: output burst type
                only one parameter can be selected which is shown as below:
      \arg        ICACHE_WRAP_BURST: icache WRAP burst mode
      \arg        ICACHE_INCR_BURST: icache INCR burst mode
    \param[out] none
    \retval     ErrStatus: status of result(SUCCESS or ERROR)
*/
ErrStatus icache_burst_type_select(uint32_t burst_type)
{
    ErrStatus reval = SUCCESS;
    if(ENABLE == (ICACHE_CTL & ICACHE_CTL_EN)) {
        reval = ERROR;
    } else {
        /* select burst type */
        if(ICACHE_WRAP_BURST == burst_type) {
            ICACHE_CTL &= ~ICACHE_CTL_BSTT;
        } else {
            ICACHE_CTL |= ICACHE_CTL_BSTT;
        }
        reval = SUCCESS;
    }
    return reval;
}

/*!
    \brief      invalidate icache (API_ID(0x0008U))
    \param[in]  none
    \param[out] none
    \retval     ErrStatus: status of result(SUCCESS or ERROR)
    \note       This function contains scenarios leading to an infinite loop.
                Modify according to the user's actual usage scenarios.
*/
void icache_invalidation(void)
{
    icache_flag_clear(ICACHE_FLAG_END);
    /* set the invalidation */
    ICACHE_CTL |= ICACHE_CTL_INVAL;
    /* wait until the busy end */
    while(RESET == (ICACHE_STAT & ICACHE_STAT_END)) {
    }
}

/*!
    \brief      get the hit monitor value (API_ID(0x0009U))
    \param[in]  none
    \param[out] none
    \retval     hit value
*/
uint32_t icache_hitvalue_get(void)
{
    return ICACHE_HMC;
}

/*!
    \brief      get the miss monitor value (API_ID(0x000AU))
    \param[in]  none
    \param[out] none
    \retval     miss value
*/
uint32_t icache_missvalue_get(void)
{
    return ICACHE_MMC;
}

/*!
    \brief      enable the icache remap function (API_ID(0x000BU))
    \param[in]  icache_remap_struct : structure of icache remap parameters
    \param[out] none
    \retval     ErrStatus: status of result(SUCCESS or ERROR)
*/
ErrStatus icache_remap_enable(icache_remap_struct *icache_remap_config)
{
    uint32_t val = 0U;
    ErrStatus reval = SUCCESS;

#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(icache_remap_config)) {
        fw_debug_report_err(ICACHE_MODULE_ID, API_ID(0x000BU), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        /* the remap can not be configured when icache en is 1 */
        if(ENABLE == (ICACHE_CTL & ICACHE_CTL_EN)) {
            reval = ERROR;
        } else {
            /* select the icache region */
            uint32_t reg = (ICACHE + 0x20U + (0x04U * (icache_remap_config->region_num & 0x3U)));
            /* check if the region is already configured */
            if(0U != (REG32(reg) & ICACHE_CFGx_EN)) {
                reval = ERROR;
            } else {
                /* set the base address */
                val |= ((icache_remap_config->base_address & 0x1FFE0000U) >> 21U);
                /* set the remap address */
                val |= ((icache_remap_config->remap_address & 0xFFE00000U) >> 5U);
                /* set the remap size and burst type */
                val |= (((icache_remap_config->remap_size << 9) & ICACHE_CFGx_SIZE) |
                        ((icache_remap_config->burst_type << 31U) & ICACHE_CFGx_OBT));

                REG32(reg) = val | ICACHE_CFGx_EN;

                reval = SUCCESS;
            }
        }
    }
    return reval;
}

/*!
    \brief      disable the icache remap function (API_ID(0x000CU))
    \param[in]  region_num : the remap region to be disabled
    \param[out] none
    \retval     ErrStatus: status of result(SUCCESS or ERROR)
*/
ErrStatus icache_remap_disable(uint32_t region_num)
{
    ErrStatus reval = SUCCESS;
    if(ENABLE == (ICACHE_CTL & ICACHE_CTL_EN)) {
        reval = ERROR;
    } else {
        /* select the icache region */
        REG32(ICACHE + 0x20U + (0x04U * (region_num & 0x3U))) &= ~ICACHE_CFGx_EN;
        reval = SUCCESS;
    }
    return reval;
}

/*!
    \brief      get icache flag (API_ID(0x000DU))
    \param[in]  flag: the icache flag to be get
                only one parameter can be selected which is shown as below:
      \arg        ICACHE_FLAG_BUSY: icache busy flag
      \arg        ICACHE_FLAG_END: icache busy end flag
      \arg        ICACHE_FLAG_ERR: icache error flag
    \param[out] none
    \retval     FlagStatus: status of result(SET or RESET)
*/
FlagStatus icache_flag_get(uint32_t flag)
{
    FlagStatus reval = RESET;
    /* check the status of flag */
    if(RESET != (ICACHE_STAT & flag)) {
        reval = SET;
    } else {
        reval = RESET;
    }
    return reval;
}

/*!
    \brief      clear icache flag (API_ID(0x000EU))
    \param[in]  flag: the icache flag to be cleared
                only one parameter can be selected which is shown as below:
      \arg        ICACHE_FLAG_END: icache busy end clear flag
      \arg        ICACHE_FLAG_ERR: icache error clear flag
    \param[out] none
    \retval     none
*/
void icache_flag_clear(uint32_t flag)
{
    ICACHE_FC |= (flag & (ICACHE_FLAG_ENDC | ICACHE_FLAG_ERRC));
}

/*!
    \brief      enable icache interrupt (API_ID(0x000FU))
    \param[in]  interrupt: the interrupt to be enabled
                only one parameter can be selected which is shown as below:
      \arg        ICACHE_INT_ENDIE: icache busy end interrupt
      \arg        ICACHE_INT_ERRIE: icache error interrupt
    \param[out] none
    \retval     none
*/
void icache_interrupt_enable(uint32_t interrupt)
{
    ICACHE_INTEN |= (interrupt & (ICACHE_INTEN_ENDIE | ICACHE_INTEN_ERRIE));
}

/*!
    \brief      disable icache interrupt (API_ID(0x0010U))
    \param[in]  interrupt: the interrupt to be disabled
                only one parameter can be selected which is shown as below:
      \arg        ICACHE_INT_ENDIE: icache busy end interrupt
      \arg        ICACHE_INT_ERRIE: icache error interrupt
    \param[out] none
    \retval     none
*/
void icache_interrupt_disable(uint32_t interrupt)
{
    ICACHE_INTEN &= ~(interrupt & (ICACHE_INTEN_ENDIE | ICACHE_INTEN_ERRIE));
}

/*!
    \brief      get icache interrupt flag (API_ID(0x0011U))
    \param[in]  int_flag: the interrupt flag to be get
                only one parameter can be selected which is shown as below:
      \arg        ICACHE_INT_FLAG_END: icache busy end interrupt flag
      \arg        ICACHE_INT_FLAG_ERR: icache error interrupt flag
    \param[out] none
    \retval     FlagStatus: status of result(SET or RESET)
*/
FlagStatus icache_interrupt_flag_get(uint32_t int_flag)
{
    FlagStatus reval = RESET;
    uint32_t inten_val = ICACHE_REG_VAL(int_flag) & BIT(ICACHE_BIT_POS(int_flag));
    uint32_t stat_val = ICACHE_REG_VAL2(int_flag) & BIT(ICACHE_BIT_POS2(int_flag));
    /* check the status of interrupt source */
    if((RESET != inten_val) && (RESET != stat_val)) {
        reval = SET;
    } else {
        reval = RESET;
    }
    return reval;
}

/*!
    \brief      clear icache interrupt flag (API_ID(0x0012U))
    \param[in]  int_flag: the interrupt flag to be cleared
                only one parameter can be selected which is shown as below:
      \arg        ICACHE_INT_FLAG_END: icache busy end interrupt flag
      \arg        ICACHE_INT_FLAG_ERR: icache error interrupt flag
    \param[out] none
    \retval     none
*/
void icache_interrupt_flag_clear(uint32_t int_flag)
{
    ICACHE_FC |= BIT(ICACHE_BIT_POS2(int_flag));
}

