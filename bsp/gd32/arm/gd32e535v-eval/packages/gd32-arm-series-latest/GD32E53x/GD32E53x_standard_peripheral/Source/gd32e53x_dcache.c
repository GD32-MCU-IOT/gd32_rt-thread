/*!
    \file    gd32e53x_dcache.c
    \brief   DCACHE driver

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

#include "gd32e53x_dcache.h"

/* DCACHE interrupt enable mask */
#define DCACHE_INTEN_MASK    (DCACHE_INTEN_BUSYENDIE | DCACHE_INTEN_ERRIE | DCACHE_INTEN_MOENDIE)  /*!< dcache interrupt enable mask */
/* DCACHE flag clear mask */
#define DCACHE_FC_MASK       (DCACHE_FC_FINVLENDFC | DCACHE_FC_ERRFC | DCACHE_FC_MOENDFC)          /*!< dcache flag clear mask */

/*!
    \brief      enable DCACHE (API_ID(0x0001U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void dcache_enable(void)
{
    DCACHE_CTL |= DCACHE_CTL_DCACHEEN;
}

/*!
    \brief      disable DCACHE (API_ID(0x0002U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void dcache_disable(void)
{
    /* reset and disable monitor */
    dcache_monitor_reset(DCACHE_MONITOR_RESET_ALL);
    dcache_monitor_disable(DCACHE_MONITOR_ALL);
    /* disable dcache */
    DCACHE_CTL &= ~DCACHE_CTL_DCACHEEN;
}

/*!
    \brief      invalidate the full cache (API_ID(0x0003U))
    \param[in]  none
    \param[out] none
    \retval     none
    \note       This function contains scenarios leading to an infinite loop.
                Modify according to the user's actual usage scenarios.
*/
void dcache_invalidate(void)
{
    /* clear flags */
    dcache_interrupt_flag_clear(DCACHE_INT_FLAG_FINVLENDF | DCACHE_INT_FLAG_ERRF | DCACHE_INT_FLAG_MOENDF);
    /* set the invalidation */
    DCACHE_CTL |= DCACHE_CTL_INVALFULL;
    /* wait until the busy end */
    while(RESET != (DCACHE_STAT & DCACHE_STAT_FINVLBUSY)) {
    }
}

/*!
    \brief      enable force write-through policy (API_ID(0x0004U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void dcache_force_wt_enable(void)
{
    /* enable force write-through policy */
    DCACHE_CTL |= DCACHE_CTL_WTENFP;
}

/*!
    \brief      disable force write-through policy (API_ID(0x0005U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void dcache_force_wt_disable(void)
{
    /* disable force write-through policy */
    DCACHE_CTL &= ~DCACHE_CTL_WTENFP;
}

/*!
    \brief      enable the dcache monitor (API_ID(0x0006U))
    \param[in]  monitor_source: the monitor to be enabled
                only one parameter can be selected which is shown as below:
      \arg        DCACHE_MONITOR_READ_HIT: read hit monitor
      \arg        DCACHE_MONITOR_READ_MISS: read miss monitor
      \arg        DCACHE_MONITOR_WRITE_HIT: write hit monitor
      \arg        DCACHE_MONITOR_WRITE_MISS: write miss monitor
      \arg        DCACHE_MONITOR_ALL: all hit and miss monitor
    \param[out] none
    \retval     none
*/
void dcache_monitor_enable(uint32_t monitor_source)
{
    DCACHE_CTL |= monitor_source & DCACHE_MONITOR_ALL;
}

/*!
    \brief      disable the dcache monitor (API_ID(0x0007U))
    \param[in]  monitor_source: the monitor to be disabled
                only one parameter can be selected which is shown as below:
      \arg        DCACHE_MONITOR_READ_HIT: read hit monitor
      \arg        DCACHE_MONITOR_READ_MISS: read miss monitor
      \arg        DCACHE_MONITOR_WRITE_HIT: write hit monitor
      \arg        DCACHE_MONITOR_WRITE_MISS: write miss monitor
      \arg        DCACHE_MONITOR_ALL: all hit and miss monitor
    \param[out] none
    \retval     none
*/
void dcache_monitor_disable(uint32_t monitor_source)
{
    DCACHE_CTL &= ~(monitor_source & DCACHE_MONITOR_ALL);
}

/*!
    \brief      reset the dcache monitor (API_ID(0x0008U))
    \param[in]  reset_monitor_source: the monitor to be reset
                only one parameter can be selected which is shown as below:
      \arg        DCACHE_MONITOR_RESET_READ_HIT: read hit monitor
      \arg        DCACHE_MONITOR_RESET_READ_MISS: read miss monitor
      \arg        DCACHE_MONITOR_RESET_WRITE_HIT: write hit monitor
      \arg        DCACHE_MONITOR_RESET_WRITE_MISS: write miss monitor
      \arg        DCACHE_MONITOR_RESET_ALL: all hit and miss monitor
    \param[out] none
    \retval     none
*/
void dcache_monitor_reset(uint32_t reset_monitor_source)
{
    DCACHE_CTL |= reset_monitor_source & DCACHE_MONITOR_RESET_ALL;
    DCACHE_CTL &= ~(reset_monitor_source & DCACHE_MONITOR_RESET_ALL);
}

/*!
    \brief      configure maintenance operations mode (API_ID(0x0009U))
    \param[in]  addr: the region's start address
    \param[in]  size: the region's size to be invalidated(in bytes)
    \param[in]  cmd: command to be applied for the dcache
                only one parameter can be selected which is shown as below:
      \arg        DCACHE_MOM_CLEAN: clean range
      \arg        DCACHE_MOM_INVALID: invalidate range
      \arg        DCACHE_MOM_CLEAN_INVALID: clean and invalidate range
    \param[out] none
    \retval     none
    \note       This function contains scenarios leading to an infinite loop.
                Modify according to the user's actual usage scenarios.
*/
void dcache_maintenance_mode_config(const uint32_t addr, uint32_t size, uint32_t cmd)
{
    /* clear interrupt flags */
    dcache_interrupt_flag_clear(DCACHE_INT_FLAG_FINVLENDF | DCACHE_INT_FLAG_ERRF | DCACHE_INT_FLAG_MOENDF);
    /* set start and end address */
    DCACHE_MOSADDR = (addr & DCACHE_MOSADDR_MOSADDR);
    DCACHE_MOEADDR = ((addr + size - 1U) & DCACHE_MOEADDR_MOEADDR);

    /* set dcache command */
    DCACHE_CTL &= ~DCACHE_CTL_MOM;
    DCACHE_CTL |= cmd & DCACHE_CTL_MOM;

    /* start command */
    DCACHE_CTL |= DCACHE_CTL_STARTMO;

    /* wait for end of cache command */
    while(RESET == (DCACHE_STAT & DCACHE_STAT_MOENDF)) {
    }

    /* clear command end flag */
    dcache_flag_clear(DCACHE_FLAG_MOENDF);
}

/*!
    \brief      get read-hit monitor counter (API_ID(0x000AU))
    \param[in]  none
    \param[out] none
    \retval     read-hit monitor counter value
*/
uint32_t dcache_read_hit_monitor_counter_get(void)
{
    return DCACHE_RHMC;
}

/*!
    \brief      get read-miss monitor counter (API_ID(0x000BU))
    \param[in]  none
    \param[out] none
    \retval     read-miss monitor counter value
*/
uint32_t dcache_read_miss_monitor_counter_get(void)
{
    return DCACHE_RMMC;
}

/*!
    \brief      get write-hit monitor counter (API_ID(0x000CU))
    \param[in]  none
    \param[out] none
    \retval     write-hit monitor counter value
*/
uint32_t dcache_write_hit_monitor_counter_get(void)
{
    return DCACHE_WHMC;
}

/*!
    \brief      get write-miss monitor counter (API_ID(0x000DU))
    \param[in]  none
    \param[out] none
    \retval     write-miss monitor counter value
*/
uint32_t dcache_write_miss_monitor_counter_get(void)
{
    return DCACHE_WMMC;
}

/*!
    \brief      get DCACHE flag (API_ID(0x000EU))
    \param[in]  flag: the dcache flag to be get
                only one parameter can be selected which is shown as below:
      \arg        DCACHE_FLAG_FINVLBUSY: full invalidate operation busy flag
      \arg        DCACHE_FLAG_FINVLENDF: full invalidate operation end flag
      \arg        DCACHE_FLAG_ERRF: dcache error flag
      \arg        DCACHE_FLAG_MOBUSYF: maintenance operation busy flag
      \arg        DCACHE_FLAG_MOENDF: maintenance operation end flag
    \param[out] none
    \retval     FlagStatus: status of result(SET or RESET)
*/
FlagStatus dcache_flag_get(uint32_t flag)
{
    FlagStatus reval = RESET;
    /* check the status of flag */
    if(RESET != (DCACHE_STAT & flag)) {
        reval = SET;
    } else {
        reval = RESET;
    }
    return reval;
}

/*!
    \brief      clear DCACHE flag (API_ID(0x000FU))
    \param[in]  flag: the dcache flag to be cleared
                only one parameter can be selected which is shown as below:
      \arg        DCACHE_FLAG_FINVLENDF: full invalidate operation end flag
      \arg        DCACHE_FLAG_ERRF: dcache error flag
      \arg        DCACHE_FLAG_MOENDF: maintenance operation end flag
    \param[out] none
    \retval     none
*/
void dcache_flag_clear(uint32_t flag)
{
    /* STAT and FC share the same bit positions, write matching bits directly */
    DCACHE_FC |= flag & DCACHE_FC_MASK;
}

/*!
    \brief      enable DCACHE interrupt (API_ID(0x0010U))
    \param[in]  interrupt: the interrupt to be enabled
                only one parameter can be selected which is shown as below:
      \arg        DCACHE_INT_BUSYENDIE: busy end interrupt
      \arg        DCACHE_INT_ERRIE: error interrupt
      \arg        DCACHE_INT_MOENDIE: maintenance operation end interrupt
    \param[out] none
    \retval     none
*/
void dcache_interrupt_enable(uint32_t interrupt)
{
    DCACHE_INTEN |= interrupt & DCACHE_INTEN_MASK;
}

/*!
    \brief      disable DCACHE interrupt (API_ID(0x0011U))
    \param[in]  interrupt: the interrupt to be disabled
                only one parameter can be selected which is shown as below:
      \arg        DCACHE_INT_BUSYENDIE: busy end interrupt
      \arg        DCACHE_INT_ERRIE: error interrupt
      \arg        DCACHE_INT_MOENDIE: maintenance operation end interrupt
    \param[out] none
    \retval     none
*/
void dcache_interrupt_disable(uint32_t interrupt)
{
    DCACHE_INTEN &= ~(interrupt & DCACHE_INTEN_MASK);
}

/*!
    \brief      get DCACHE interrupt flag (API_ID(0x0012U))
    \param[in]  int_flag: the interrupt flag to be get
                only one parameter can be selected which is shown as below:
      \arg        DCACHE_INT_FLAG_FINVLENDF: full invalidate operation end interrupt flag
      \arg        DCACHE_INT_FLAG_ERRF: cache error interrupt flag
      \arg        DCACHE_INT_FLAG_MOENDF: maintenance operation end interrupt flag
    \param[out] none
    \retval     FlagStatus: status of result(SET or RESET)
*/
FlagStatus dcache_interrupt_flag_get(uint32_t int_flag)
{
    FlagStatus reval = RESET;
    uint32_t stat_val = DCACHE_STAT & int_flag;
    uint32_t inten_val = DCACHE_INTEN & int_flag;
    if((RESET != stat_val) && (RESET != inten_val)) {
        reval = SET;
    } else {
        reval = RESET;
    }
    return reval;
}

/*!
    \brief      clear DCACHE interrupt flag (API_ID(0x0013U))
    \param[in]  int_flag: the interrupt flag to be cleared
                only one parameter can be selected which is shown as below:
      \arg        DCACHE_INT_FLAG_FINVLENDF: full invalidate operation end interrupt flag
      \arg        DCACHE_INT_FLAG_ERRF: cache error interrupt flag
      \arg        DCACHE_INT_FLAG_MOENDF: maintenance operation end interrupt flag
    \param[out] none
    \retval     none
*/
void dcache_interrupt_flag_clear(uint32_t int_flag)
{
    /* STAT and FC share the same bit positions, write matching bits directly */
    DCACHE_FC |= int_flag & DCACHE_FC_MASK;
}

