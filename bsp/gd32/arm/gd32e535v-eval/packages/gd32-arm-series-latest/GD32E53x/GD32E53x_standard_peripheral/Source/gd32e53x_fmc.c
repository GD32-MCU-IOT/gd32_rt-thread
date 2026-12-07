/*!
    \file    gd32e53x_fmc.c
    \brief   FMC driver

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

#include "gd32e53x_fmc.h"

/* return the FMC state */
static fmc_state_enum fmc_state_get(void);
/* check FMC ready or not */
static fmc_state_enum fmc_ready_wait(uint32_t timeout);

/*!
    \brief      unlock the main FMC operation (API_ID(0x0001U))
                it is better to used in pairs with fmc_lock
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_unlock(void)
{
    if(RESET != (FMC_CTL & FMC_CTL_LK)) {
        /* write the FMC unlock key */
        FMC_KEY = UNLOCK_KEY0;
        FMC_KEY = UNLOCK_KEY1;
    }
}

/*!
    \brief      lock the main FMC operation (API_ID(0x0002U))
                it is better to used in pairs with fmc_unlock after an operation
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_lock(void)
{
    /* set the LK bit */
    FMC_CTL |= FMC_CTL_LK;
}

/*!
    \brief      set the wait state (API_ID(0x0003U))
    \param[in]  wscnt: wait state
                only one parameter can be selected which is shown as below:
      \arg        FMC_WAIT_STATE_0: 0 wait state added
      \arg        FMC_WAIT_STATE_1: 1 wait state added
      \arg        FMC_WAIT_STATE_2: 2 wait state added
      \arg        FMC_WAIT_STATE_3: 3 wait state added
      \arg        FMC_WAIT_STATE_4: 4 wait state added
      \arg        FMC_WAIT_STATE_5: 5 wait state added
      \arg        FMC_WAIT_STATE_6: 6 wait state added
      \arg        FMC_WAIT_STATE_7: 7 wait state added
    \param[out] none
    \retval     none
*/
void fmc_wscnt_set(uint32_t wscnt)
{
    uint32_t ws;
    ws = FMC_WS;
    /* set the wait state counter value */
    FMC_WS = (ws & ~FMC_WS_WSCNT) | (wscnt & FMC_WS_WSCNT);
}

/*!
    \brief      enable pre-fetch (API_ID(0x0004U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_prefetch_enable(void)
{
    FMC_WS |= FMC_WS_PFEN;
}

/*!
    \brief      disable pre-fetch (API_ID(0x0005U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_prefetch_disable(void)
{
    FMC_WS &= ~FMC_WS_PFEN;
}

/*!
    \brief      flash enter power down mode when MCU enter sleep mode (API_ID(0x0006U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_slp_pd_mode_enable(void)
{
    FMC_WS |= FMC_WS_FLSMOD;
}

/*!
    \brief      flash enter sleep mode when MCU enter sleep mode (API_ID(0x0007U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_slp_pd_mode_disable(void)
{
    FMC_WS &= ~FMC_WS_FLSMOD;
}

/*!
    \brief      select SRAM ECC from option byte or register (API_ID(0x0008U))
    \param[in]  select:
                only one parameter can be selected which is shown as below:
      \arg        ECC_SEL_FROM_OB: ecc enable select from option byte
      \arg        ECC_SEL_FROM_REG: ecc enable select from register
    \param[out] none
    \retval     none
*/
void fmc_sram_ecc_select(uint32_t select)
{
    uint32_t sel;
    sel = FMC_ECCCTL;
    FMC_ECCCTL = (sel & ~FMC_ECCCTL_SRAM_ECCSEL) | (select & FMC_ECCCTL_SRAM_ECCSEL);
}

/*!
    \brief      enable sram ECC (API_ID(0x0009U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_sram_ecc_enable(void)
{
    FMC_ECCCTL |= FMC_ECCCTL_SRAM_ECCEN;
}

/*!
    \brief      disable sram ECC (API_ID(0x000AU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_sram_ecc_disable(void)
{
    FMC_ECCCTL &= ~FMC_ECCCTL_SRAM_ECCEN;
}

/*!
    \brief      enable icache ECC (API_ID(0x000BU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_icache_ecc_enable(void)
{
    FMC_ECCCTL |= FMC_ECCCTL_ICACHE_ECCEN;
}

/*!
    \brief      disable icache ECC (API_ID(0x000CU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_icache_ecc_disable(void)
{
    FMC_ECCCTL &= ~FMC_ECCCTL_ICACHE_ECCEN;
}

/*!
    \brief      enable dcache ECC (API_ID(0x000DU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_dcache_ecc_enable(void)
{
    FMC_ECCCTL |= FMC_ECCCTL_DCACHE_ECCEN;
}

/*!
    \brief      disable dcache ECC (API_ID(0x000EU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_dcache_ecc_disable(void)
{
    FMC_ECCCTL &= ~FMC_ECCCTL_DCACHE_ECCEN;
}

/*!
    \brief      configure offset region (API_ID(0x000FU))
    \param[in]  of_spage: start page of offset region
    \param[in]  of_epage: end page of offset region
    \param[out] none
    \retval     none
*/
void fmc_offset_region_config(uint32_t of_spage, uint32_t of_epage)
{
    FMC_OFRG = (of_spage & FMC_OFRG_OF_SPAGE) | ((of_epage << FMC_EPAGE_OFFSET) & FMC_OFRG_OF_EPAGE);
}

/*!
    \brief      configure offset value (API_ID(0x0010U))
    \param[in]  of_value: offset value
    \param[out] none
    \retval     none
*/
void fmc_offset_value_config(uint32_t of_value)
{
    FMC_OFVR = of_value & FMC_OFVR_OFVALUE;
}

/*!
    \brief      set SCR block unreadable (API_ID(0x0011U))
    \param[in]  block: specify SCR block x
                one or more parameters can be selected which are shown as below:
        \arg    SCR_READABLE_BLOCK_x: SCR block x(x = 0,1,2...15)
        \arg    SCR_READABLE_BLOCK_ALL: all SCR blocks
    \param[out] none
    \retval     none
*/
void scr_read_disable(uint32_t block)
{
    FMC_SCRCTL &= ~(block & FMC_SCRCTL_SCRREN);
}

/*!
    \brief      FMC erase page (API_ID(0x0012U))
    \param[in]  page_address: target page address
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
*/
fmc_state_enum fmc_page_erase(uint32_t page_address)
{
    fmc_state_enum fmc_state = FMC_READY;

#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_FMC_PAGE_VALID_ADDRESS(page_address)) {
        fw_debug_report_err(FMC_MODULE_ID, API_ID(0x0012U), ERR_PARAM_OUT_OF_RANGE);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        /* wait for the FMC ready */
        fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);

        if(FMC_READY == fmc_state) {
            /* start page erase */
            FMC_CTL |= FMC_CTL_PER;
            FMC_ADDR = page_address;
            FMC_CTL |= FMC_CTL_START;
            /* wait for the FMC ready */
            fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
            /* reset the PER bit */
            FMC_CTL &= ~FMC_CTL_PER;
        }
    }
    /* return the FMC state */
    return fmc_state;
}

/*!
    \brief      FMC erase whole chip (API_ID(0x0013U))
    \param[in]  none
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
*/
fmc_state_enum fmc_mass_erase(void)
{
    fmc_state_enum fmc_state;

    /* wait for the FMC ready */
    fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);

    if(FMC_READY == fmc_state) {
        /* start chip erase */
        FMC_CTL |= FMC_CTL_MER;
        FMC_CTL |= FMC_CTL_START;
        /* wait for the FMC ready */
        fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
        /* reset the MER bit */
        FMC_CTL &= ~FMC_CTL_MER;
    }
    /* return the FMC state  */
    return fmc_state;
}

/*!
    \brief      program four word at the corresponding address in main flash (API_ID(0x0014U))
    \param[in]  address: address to program
    \param[in]  data_l: double word to program
    \param[in]  data_h: double word to program
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
*/
fmc_state_enum fmc_fourword_program(uint32_t address, uint64_t data_l, uint64_t data_h)
{
    fmc_state_enum fmc_state = FMC_READY;

#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_FMC_FLASH_VALID_ADDRESS(address)) {
        fw_debug_report_err(FMC_MODULE_ID, API_ID(0x0014U), ERR_PARAM_OUT_OF_RANGE);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        /* wait for the FMC ready */
        fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);

        if(FMC_READY == fmc_state) {
            /* set the PG bit to start program */
            FMC_CTL |= FMC_CTL_PG;
            REG32(address) = (uint32_t)(data_l & 0x00000000FFFFFFFFU);
            REG32(address + 4U) = (uint32_t)(data_l >> 32U);
            REG32(address + 8U) = (uint32_t)(data_h & 0x00000000FFFFFFFFU);
            REG32(address + 12U) = (uint32_t)(data_h >> 32U);
            /* wait for the FMC ready */
            fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
            /* reset the PG bit */
            FMC_CTL &= ~FMC_CTL_PG;
        }
    }
    /* return the FMC state */
    return fmc_state;
}

/*!
    \brief      program four word at the corresponding address in OTP user data (API_ID(0x0015U))
    \param[in]  address: address to program
    \param[in]  data_l: double word to program
    \param[in]  data_h: double word to program
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
*/
fmc_state_enum fmc_otp_fourword_program(uint32_t address, uint64_t data_l, uint64_t data_h)
{
    fmc_state_enum fmc_state = FMC_READY;

#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_FMC_OTP_VALID_ADDRESS(address)) {
        fw_debug_report_err(FMC_MODULE_ID, API_ID(0x0015U), ERR_PARAM_OUT_OF_RANGE);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        /* wait for the FMC ready */
        fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);

        if(FMC_READY == fmc_state) {
            /* set the PG bit to start program */
            FMC_CTL |= FMC_CTL_PG;
            REG32(address) = (uint32_t)(data_l & 0x00000000FFFFFFFFU);
            REG32(address + 4U) = (uint32_t)(data_l >> 32U);
            REG32(address + 8U) = (uint32_t)(data_h & 0x00000000FFFFFFFFU);
            REG32(address + 12U) = (uint32_t)(data_h >> 32U);
            /* wait for the FMC ready */
            fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
            /* reset the PG bit */
            FMC_CTL &= ~FMC_CTL_PG;
        }
    }
    /* return the FMC state */
    return fmc_state;
}

/*!
    \brief      unlock the option bytes operation (API_ID(0x0016U))
                it is better to used in pairs with ob_lock
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ob_unlock(void)
{
    if(RESET != (FMC_CTL & FMC_CTL_OBLK)) {
        /* write the FMC ob unlock key */
        FMC_OBKEY = UNLOCK_KEY0;
        FMC_OBKEY = UNLOCK_KEY1;
    }
}

/*!
    \brief      lock the option bytes operation (API_ID(0x0017U))
                it is better to used in pairs with ob_unlock after an operation
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ob_lock(void)
{
    /* set the OB lock bit */
    FMC_CTL |= FMC_CTL_OBLK;
}

/*!
    \brief      configure security protection (API_ID(0x0018U))
                programmer must ensure FMC & option bytes are both unlocked before calling this function
    \param[in]  ob_spc: specify security protection
                only one parameter can be selected which is shown as below:
      \arg        FMC_NSPC: no security protection
      \arg        FMC_LSPC: low security protection
      \arg        FMC_HSPC: high security protection
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
      \arg        FMC_OB_HSPC: high security protection
*/
fmc_state_enum ob_security_protection_config(uint8_t ob_spc)
{
    uint32_t obctl_reg;
    fmc_state_enum fmc_state = FMC_READY;
    /* check the option bytes security protection value */
    if(FMC_HSPC == (FMC_OBCTL & FMC_OBCTL_SPC)) {
        fmc_state = FMC_OB_HSPC;
    } else {
        /* wait for the FMC ready */
        fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);

        if(FMC_READY == fmc_state) {
            obctl_reg = FMC_OBCTL;

            /* reset the OBCTL_SPC, set according to ob_spc */
            FMC_OBCTL = (obctl_reg & ~FMC_OBCTL_SPC) | (uint32_t)ob_spc;
            FMC_CTL |= FMC_CTL_OBSTART;

            /* wait for the FMC ready */
            fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
        }
    }
    /* return the FMC state */
    return fmc_state;
}

/*!
    \brief      configure the option byte write protection area (API_ID(0x0019U))
    \param[in]  wp_area: write protection area
                only one parameter can be selected which is shown as below:
      \arg        WP_AREA0: the write protection area0
      \arg        WP_AREA1: the write protection area1
      \arg        WP_AREA2: the write protection area2
      \arg        WP_AREA3: the write protection area3
    \param[in]  wp_start: the first page of write protection area
    \param[in]  wp_end:  the last page of write protection area
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
      \arg        FMC_OB_HSPC: high security protection
*/
fmc_state_enum ob_write_protection_config(uint32_t wp_area, uint32_t wp_start, uint32_t wp_end)
{
    uint32_t value;
    fmc_state_enum fmc_state = FMC_READY;
    /* check the option bytes security protection value */
    if(FMC_HSPC == (FMC_OBCTL & FMC_OBCTL_SPC)) {
        fmc_state = FMC_OB_HSPC;
    } else {
        /* wait for the FMC ready */
        fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);

        if(FMC_READY == fmc_state) {
            value = (wp_start & FMC_WPx_SADDR) | ((wp_end << FMC_EPAGE_OFFSET) & FMC_WPx_EADDR);
            /* configure the write protected area */
            if(WP_AREA0 == wp_area) {
                FMC_WP0 = value;
            } else if(WP_AREA1 == wp_area) {
                FMC_WP1 = value;
            } else if(WP_AREA2 == wp_area) {
                FMC_WP2 = value;
            } else if(WP_AREA3 == wp_area) {
                FMC_WP3 = value;
            } else {
                /* illegal parameters */
            }
            /* set the OBSTART bit in FMC_CTL register */
            FMC_CTL |= FMC_CTL_OBSTART;

            /* wait for the FMC ready */
            fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
        }
    }

    /* return the FMC state */
    return fmc_state;
}

/*!
    \brief      get the value of FMC option bytes security protection level in FMC_OBCTL register (API_ID(0x001A))
    \param[in]  none
    \param[out] none
    \retval     protection level
      \arg        FMC_NSPC: no protection
      \arg        FMC_LSPC: protection level low
      \arg        FMC_HSPC: protection level high
*/
uint8_t ob_security_protection_level_get(void)
{
    return (uint8_t)(FMC_OBCTL & FMC_OBCTL_SPC);
}

/*!
    \brief      get write protection area address range and check if write protection is enabled (API_ID(0x001B))
    \param[in]  wp_area: write protection area
                only one parameter can be selected which is shown as below:
      \arg        WP_AREA0: the write protection area0
      \arg        WP_AREA1: the write protection area1
      \arg        WP_AREA2: the write protection area2
      \arg        WP_AREA3: the write protection area3
    \param[out] wp_area_start_addr: the start address of write protection area
    \param[out] wp_area_end_addr: the end address of write protection area
    \retval     write protection status
      \arg        VLD_AREA_ADDRESS: the write protection area is valid (protection enabled)
      \arg        INVLD_AREA_ADDRESS: the write protection area is invalid (no protection)
*/
uint32_t ob_write_protection_get(uint32_t wp_area, uint32_t *wp_area_start_addr, uint32_t *wp_area_end_addr)
{
    uint32_t start_page = 0U;
    uint32_t end_page = 0U;
    uint32_t result = INVLD_AREA_ADDRESS;
    uint32_t valid_area = 1U;

#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(wp_area_start_addr)) {
        fw_debug_report_err(FMC_MODULE_ID, API_ID(0x001BU), ERR_PARAM_POINTER);
    } else if(NOT_VALID_POINTER(wp_area_end_addr)) {
        fw_debug_report_err(FMC_MODULE_ID, API_ID(0x001BU), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        if(WP_AREA0 == wp_area) {
            start_page = FMC_WP0 & FMC_WPx_SADDR;
            end_page = (FMC_WP0 & FMC_WPx_EADDR) >> FMC_EPAGE_OFFSET;
        } else if(WP_AREA1 == wp_area) {
            start_page = FMC_WP1 & FMC_WPx_SADDR;
            end_page = (FMC_WP1 & FMC_WPx_EADDR) >> FMC_EPAGE_OFFSET;
        } else if(WP_AREA2 == wp_area) {
            start_page = FMC_WP2 & FMC_WPx_SADDR;
            end_page = (FMC_WP2 & FMC_WPx_EADDR) >> FMC_EPAGE_OFFSET;
        } else if(WP_AREA3 == wp_area) {
            start_page = FMC_WP3 & FMC_WPx_SADDR;
            end_page = (FMC_WP3 & FMC_WPx_EADDR) >> FMC_EPAGE_OFFSET;
        } else {
            valid_area = 0U;
        }
    }

    if(1U == valid_area) {
        /* calculate address range: base address + (page_number × page_size) */
        *wp_area_start_addr = MAIN_FLASH_BASE_ADDRESS + start_page * MAIN_FLASH_PAGE_SIZE;
        *wp_area_end_addr = MAIN_FLASH_BASE_ADDRESS + (end_page + 1U) * MAIN_FLASH_PAGE_SIZE - 1U;

        /* check if write protection is enabled */
        if(start_page <= end_page) {
            /* the write protected area is valid */
            result = VLD_AREA_ADDRESS;
        } else {
            /* the write protected area is invalid */
            result = INVLD_AREA_ADDRESS;
        }
    }

    return result;
}

/*!
    \brief      program the option bytes USER (API_ID(0x001C))
                programmer must ensure FMC & option bytes are both unlocked before calling this function
    \param[in]  ob_user: user option bytes. When write one paramter, the corresponding mask should be set.
                one or more (bitwise OR) parameters can be selected which are shown as below:
      \arg        OB_FWDGT_HW/OB_FWDGT_SW: hardware or software free watchdog timer
      \arg        OB_DEEPSLEEP_RST/OB_DEEPSLEEP_NRST: reset or not entering deep sleep mode
      \arg        OB_STDBY_RST/OB_STDBY_NRST: reset or not entering standby mode
      \arg        OB_SRAMECC_ENABLE/OB_SRAMECC_DISABLE: SRAM ECC enable or disable
      \arg        OB_BOR_ENABLE/OB_BOR_DISABLE: BOR enable or disable
      \arg        OB_BOR_TH_VALUEx(x = 0..7): BOR threshold value
      \arg        OB_NSWBOOT0_FROM_OB_BOOT0/OB_NSWBOOT0_FROM_PIN: boot by option byte value or by PB11/BOOT0 pin
      \arg        OB_NBOOT0_VALUE_0/OB_NBOOT0_VALUE_1: boot0 value 0 or value 1
      \arg        OB_NBOOT1_VALUE_0/OB_NBOOT1_VALUE_1: boot1 value 0 or value 1
      \arg        OB_STDBY_FWDGT_SUSPEND/OB_STDBY_FWDGT_RUN: free watchdog is suspended or running in standby mode
      \arg        OB_DPSLP_FWDGT_SUSPEND/OB_DPSLP_FWDGT_RUN: free watchdog is suspended or running in deep-sleep mode
      \arg        OB_BOR_EF_TH_VALUEx(x = 0..7): BOR eflash threshold value
      \arg        OB_SRAMINI_ENABLE/OB_SRAMINI_DISABLE: Initialize SRAM after power reset or not
      \arg        OB_ICACHEECC_ENABLE/OB_ICACHEECC_DISABLE: icache ECC enable or disable
      \arg        OB_DCACHEECC_ENABLE/OB_DCACHEECC_DISABLE: dcache ECC enable or disable
    \param[in]  ob_user_mask: user bits mask. They correspond to the above paramter value one by one.
                  one or more (bitwise OR) parameters can be selected which are shown as below
      \arg        FMC_OBCTL_NFWDG_HW: free watchdog configuration bit mask
      \arg        FMC_OBCTL_NRST_DPSLP: option byte deepsleep reset bit mask
      \arg        FMC_OBCTL_NRST_STDBY: option byte standby reset bit mask
      \arg        FMC_OBCTL_SRAM_ECCEN: SRAM ECC enable bit mask
      \arg        FMC_OBCTL_BOR_EN: BOR enable bit mask
      \arg        FMC_OBCTL_BOR_TH: BOR threshold status bits mask
      \arg        FMC_OBCTL_NSWBT0: software BOOT0 bit mask
      \arg        FMC_OBCTL_NBOOT1: NBOOT1 option bit mask
      \arg        FMC_OBCTL_NBOOT0: NBOOT0 option bit mask
      \arg        FMC_OBCTL_FWDGSPD_STDBY: FWDGT suspend option in standby mode configuration bit mask
      \arg        FMC_OBCTL_FWDGSPD_DPSLP: FWDGT suspend option in deepsleep mode configuration bit mask
      \arg        FMC_OBCTL_BOR_EF_TH: BOR eflash threshold status bits mask
      \arg        FMC_OBCTL_SRAM_RST: sram initialize bit mask
      \arg        FMC_OBCTL_ICACHE_ECCEN: ICACHE ECC enable bit mask
      \arg        FMC_OBCTL_DCACHE_ECCEN: DCACHE ECC enable bit mask
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
      \arg        FMC_OB_HSPC: high security protection
*/
fmc_state_enum ob_user_write(uint32_t ob_user, uint32_t ob_user_mask)
{
    uint32_t obctl_reg;
    fmc_state_enum fmc_state = FMC_READY;

    /* check the option bytes security protection value */
    if(FMC_HSPC == (FMC_OBCTL & FMC_OBCTL_SPC)) {
        fmc_state = FMC_OB_HSPC;
    } else {
        /* wait for the FMC ready */
        fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);

        if(FMC_READY == fmc_state) {
            obctl_reg = FMC_OBCTL;
            FMC_OBCTL = (obctl_reg & (~ob_user_mask)) | ob_user;
            FMC_CTL |= FMC_CTL_OBSTART;

            /* wait for the FMC ready */
            fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
        }
    }
    return fmc_state;
}

/*!
    \brief      get the value of option bytes USER (API_ID(0x001D))
    \param[in]  none
    \param[out] none
    \retval     the option bytes USER value
*/
uint32_t ob_user_get(void)
{
    /* return the FMC user option bytes value */
    return (uint32_t)(FMC_OBCTL >> OBCTL_USER_OFFSET);
}

/*!
    \brief      set SCR block unwriteable (API_ID(0x001EU))
    \param[in]  block: specify SCR block x
                one or more parameters can be selected which are shown as below:
        \arg      SCR_WRITABLE_BLOCK_x: SCR block x(x = 0,1,2...15)
        \arg      SCR_WRITABLE_BLOCK_ALL: all SCR blocks
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
      \arg        FMC_OB_HSPC: high security protection
*/
fmc_state_enum scr_write_disable(uint32_t block)
{
    fmc_state_enum fmc_state = FMC_READY;

    /* check the option bytes security protection value */
    if(FMC_HSPC == (FMC_OBCTL & FMC_OBCTL_SPC)) {
        fmc_state = FMC_OB_HSPC;
    } else {
        /* wait for the FMC ready */
        fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);

        if(FMC_READY == fmc_state) {
            FMC_SCRWLK &= ~(block & FMC_SCRWLK_SCRWLK);
            FMC_CTL |= FMC_CTL_OBSTART;

            /* wait for the FMC ready */
            fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
        }
    }
    return fmc_state;
}

/*!
    \brief      get the value of option byte SCRWLK (API_ID(0x001FU))
    \param[in]  none
    \param[out] none
    \retval     the option bytes SCRWLK value
*/
uint16_t ob_scrwlk_get(void)
{
    /* return the FMC scrwlk option bytes value */
    return (uint16_t)(FMC_SCRWLK & FMC_SCRWLK_SCRWLK);
}

/*!
    \brief      set OTPDATA1 block unwriteable (API_ID(0x0020U))
    \param[in]  block: specify OTPDATA1 block x
                one or more parameters can be selected which are shown as below:
        \arg      OTPDATA1_WRITABLE_BLOCK_x: OTPDATA1 block x(x = 0,1,2...63)
    \param[in]  reg: specify HIGH or LOW block register
                only one parameter can be selected which is shown as below:
      \arg        LOW_BLOCK: low block lock register
      \arg        HIGH_BLOCK: high block lock register
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
      \arg        FMC_OB_HSPC: high security protection
*/
fmc_state_enum otpdata1_write_disable(uint32_t block, uint32_t reg)
{
    fmc_state_enum fmc_state = FMC_READY;

    /* check the option bytes security protection value */
    if(FMC_HSPC == (FMC_OBCTL & FMC_OBCTL_SPC)) {
        fmc_state = FMC_OB_HSPC;
    } else {
        /* wait for the FMC ready */
        fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);

        if(FMC_READY == fmc_state) {
            if(HIGH_BLOCK == reg) {
                FMC_OTPDATA1_HLK &= ~block;
            } else if(LOW_BLOCK == reg) {
                FMC_OTPDATA1_LLK &= ~block;
            } else {
                /* illegal parameters */
            }
            FMC_CTL |= FMC_CTL_OBSTART;

            /* wait for the FMC ready */
            fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
        }
    }
    return fmc_state;
}

/*!
    \brief      get the value of option byte OTPDATA1_WLK[31:0] (API_ID(0x0021U))
    \param[in]  none
    \param[out] none
    \retval     the option bytes OTPDATA1_WLK[31:0] value
*/
uint32_t ob_otpdata1_low_wlk_get(void)
{
    /* return the FMC otpdata1_wlk option bytes value */
    return FMC_OTPDATA1_LLK;
}

/*!
    \brief      get the value of option byte OTPDATA1_WLK[63:32] (API_ID(0x0022U))
    \param[in]  none
    \param[out] none
    \retval     the option bytes OTPDATA1_WLK[63:32] value
*/
uint32_t ob_otpdata1_high_wlk_get(void)
{
    /* return the FMC otpdata1_wlk option bytes value */
    return FMC_OTPDATA1_HLK;
}

/*!
    \brief      set OTPDATA2 block unwriteable (API_ID(0x0023U))
    \param[in]  block: specify OTPDATA2 block x
                one or more parameters can be selected which are shown as below:
        \arg      OTPDATA2_WRITABLE_BLOCK_x: OTPDATA2 block x(x = 0,1,2...63)
    \param[in]  reg: specify HIGH or LOW block register
                only one parameter can be selected which is shown as below:
      \arg        LOW_BLOCK: low block lock register
      \arg        HIGH_BLOCK: high block lock register
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
      \arg        FMC_OB_HSPC: high security protection
*/
fmc_state_enum otpdata2_write_disable(uint32_t block, uint32_t reg)
{
    fmc_state_enum fmc_state = FMC_READY;

    /* check the option bytes security protection value */
    if(FMC_HSPC == (FMC_OBCTL & FMC_OBCTL_SPC)) {
        fmc_state = FMC_OB_HSPC;
    } else {
        /* wait for the FMC ready */
        fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);

        if(FMC_READY == fmc_state) {
            if(HIGH_BLOCK == reg) {
                FMC_OTPDATA2_HLK &= ~block;
            } else if(LOW_BLOCK == reg) {
                FMC_OTPDATA2_LLK &= ~block;
            } else {
                /* illegal parameters */
            }
            FMC_CTL |= FMC_CTL_OBSTART;

            /* wait for the FMC ready */
            fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
        }
    }
    return fmc_state;
}

/*!
    \brief      get the value of option byte OTPDATA2_WLK[31:0] (API_ID(0x0024U))
    \param[in]  none
    \param[out] none
    \retval     the option bytes OTPDATA2_WLK[31:0] value
*/
uint32_t ob_otpdata2_low_wlk_get(void)
{
    /* return the FMC otpdata2_wlk option bytes value */
    return FMC_OTPDATA2_LLK;
}

/*!
    \brief      get the value of option byte OTPDATA2_WLK[63:32] (API_ID(0x0025U))
    \param[in]  none
    \param[out] none
    \retval     the option bytes OTPDATA2_WLK[63:32] value
*/
uint32_t ob_otpdata2_high_wlk_get(void)
{
    /* return the FMC otpdata2_wlk option bytes value */
    return FMC_OTPDATA2_HLK;
}

/*!
    \brief      set OTPDATA2 block unreadable (API_ID(0x0026U))
    \param[in]  block: specify OTPDATA2 block x
                one or more parameters can be selected which are shown as below:
        \arg    OTPDATA2_READABLE_BLOCK_x: OTPDATA2 block x(x = 0,1,2...63)
    \param[in]  reg: specify HIGH or LOW block register
                only one parameter can be selected which is shown as below:
      \arg        LOW_BLOCK: low block lock register
      \arg        HIGH_BLOCK: high block lock register
    \param[out] none
    \retval     none
*/
void otpdata2_read_disable(uint32_t block, uint32_t reg)
{
    if(HIGH_BLOCK == reg) {
        FMC_OTPDATA2_HR_CTL &= ~block;
    } else if(LOW_BLOCK == reg) {
        FMC_OTPDATA2_LR_CTL &= ~block;
    } else {
        /* illegal parameters */
    }
}

/*!
    \brief      config OTP_SCR_CTL in SEC OTP area (API_ID(0x0027U))
    \param[in]  boot_lk: boot lock setting
                only one parameter can be selected which is shown as below:
      \arg        BOOT_LOCK_ENABLE: boot from main only
      \arg        BOOT_LOCK_DISABLE: boot according to boot_pin or option bytes
    \param[in]  scr_size: size of SCR area (0..16)
    \param[in]  ctl_lk: control lock setting
                only one parameter can be selected which is shown as below:
      \arg        SCR_CTL_LK_ENABLE: lock OTP_SCR_CTL
      \arg        SCR_CTL_LK_DISABLE: unlock OTP_SCR_CTL
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
*/
fmc_state_enum fmc_otp_scr_ctl_config(uint32_t boot_lk, uint32_t scr_size, uint32_t ctl_lk)
{
    fmc_state_enum fmc_state;

    /* wait for the FMC ready */
    fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
    if(FMC_READY == fmc_state) {
        /* set the PG bit to start program */
        FMC_CTL |= FMC_CTL_PG;
        REG32(OTP_SCR_CTL_ADDRESS) = (boot_lk & BIT(0)) | (OTP_SCR_CNT_MASK & (scr_size << OTP_SCR_CNT_OFFSET)) | ctl_lk;
        REG32(OTP_SCR_CTL_ADDRESS + 0x4U) = 0xFFFFFFFFU;
        REG32(OTP_SCR_CTL_ADDRESS + 0x8U) = 0xFFFFFFFFU;
        REG32(OTP_SCR_CTL_ADDRESS + 0xCU) = 0xFFFFFFFFU;
        /* wait for the FMC ready */
        fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
        /* reset the PG bit */
        FMC_CTL &= ~FMC_CTL_PG;
    }
    /* return the FMC state */
    return fmc_state;
}

/*!
    \brief      config debug password in SEC OTP area (API_ID(0x0028U))
    \param[in]  password0: double word to program
    \param[in]  password1: double word to program
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
*/
fmc_state_enum fmc_otp_debug_password_config(uint64_t password0, uint64_t password1)
{
    fmc_state_enum fmc_state;

    /* wait for the FMC ready */
    fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
    if(FMC_READY == fmc_state) {
        /* set the PG bit to start program */
        FMC_CTL |= FMC_CTL_PG;
        REG64(OTP_DEBUG_PASSWORD_ADDRESS) = password0;
        REG64(OTP_DEBUG_PASSWORD_ADDRESS + 0x8U) = password1;
        /* wait for the FMC ready */
        fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
        /* reset the PG bit */
        FMC_CTL &= ~FMC_CTL_PG;
    }
    /* return the FMC state */
    return fmc_state;
}

/*!
    \brief      config OTP_DBG_CTL in SEC OTP area (API_ID(0x0029U))
    \param[in]  interface: debug interface selection
                only one parameter can be selected which is shown as below:
      \arg        JTAG_DEBUG: only JTAG interface
      \arg        SWD_JTAG_DEBUG: select SWD or JTAG interface
    \param[in]  mode: debug mode selection
                only one parameter can be selected which is shown as below:
      \arg        NO_DEBUG: debug disable
      \arg        SECURE_DEBUG: select secure debug mode
      \arg        NORMAL_DEBUG: select normal debug mode
    \param[in]  ctl_lk: control lock setting
                only one parameter can be selected which is shown as below:
      \arg        DBG_CTL_LK_ENABLE: lock OTP_DBG_CTL
      \arg        DBG_CTL_LK_DISABLE: unlock OTP_DBG_CTL
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
*/
fmc_state_enum fmc_otp_dbg_ctl_config(uint32_t interface, uint32_t mode, uint32_t ctl_lk)
{
    fmc_state_enum fmc_state;

    /* wait for the FMC ready */
    fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
    if(FMC_READY == fmc_state) {
        /* set the PG bit to start program */
        FMC_CTL |= FMC_CTL_PG;
        REG32(OTP_DBG_CTL_ADDRESS) = (interface & BIT(0)) | mode | ctl_lk;
        REG32(OTP_DBG_CTL_ADDRESS + 0x4U) = 0xFFFFFFFFU;
        REG32(OTP_DBG_CTL_ADDRESS + 0x8U) = 0xFFFFFFFFU;
        REG32(OTP_DBG_CTL_ADDRESS + 0xCU) = 0xFFFFFFFFU;
        /* wait for the FMC ready */
        fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
        /* reset the PG bit */
        FMC_CTL &= ~FMC_CTL_PG;
    }
    /* return the FMC state */
    return fmc_state;
}

/*!
    \brief      config AES key in SEC OTP area (API_ID(0x002AU))
    \param[in]  address: address of AES key
                only one parameter can be selected which is shown as below:
      \arg        OTP_AES_KEY0_ADDRESS: address of OTP_AES_KEY0
      \arg        OTP_AES_KEY1_ADDRESS: address of OTP_AES_KEY1
      \arg        OTP_AES_KEY2_ADDRESS: address of OTP_AES_KEY2
      \arg        OTP_AES_KEY3_ADDRESS: address of OTP_AES_KEY3
    \param[in]  key: buffer to program. The size of key[] is four double-word
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: the operation has been completed
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
      \arg        FMC_TOERR: timeout error
*/
fmc_state_enum fmc_otp_aes_key_config(uint64_t address, uint64_t key[])
{
    fmc_state_enum fmc_state;
    uint32_t index;

    /* wait for the FMC ready */
    fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(key)) {
        fw_debug_report_err(FMC_MODULE_ID, API_ID(0x002AU), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        if(FMC_READY == fmc_state) {
            /* set the PG bit to start program */
            FMC_CTL |= FMC_CTL_PG;
            for(index = 0U; index < 4U; index++) {
                REG64(address + ((uint64_t)index * 0x8U)) = key[index];
                __NOP();
                __NOP();
            }
            /* wait for the FMC ready */
            fmc_state = fmc_ready_wait(FMC_TIMEOUT_COUNT);
            /* reset the PG bit */
            FMC_CTL &= ~FMC_CTL_PG;
        }
    }
    /* return the FMC state */
    return fmc_state;
}

/*!
    \brief      config the fault inject bits (API_ID(0x002BU))
    \param[in]  bits: fault inject bits
                only one parameter can be selected which is shown as below:
      \arg        FAULT_INJECTION_NONE: no inject fault
      \arg        FAULT_INJECTION_BIT0: inject fault on bit0
      \arg        FAULT_INJECTION_BIT1: inject fault on bit1
      \arg        FAULT_INJECTION_BOTH: inject fault on bit0 and bit1
    \param[out] none
    \retval     none
*/
void fmc_fault_inject_bits_config(uint32_t bits)
{
    uint32_t reg;
    reg = FMC_ECCCS;
    /* set the fault inject bits */
    FMC_ECCCS = (reg & ~FMC_ECCCS_ECCINJDATA) | (bits & FMC_ECCCS_ECCINJDATA);
}

/*!
    \brief      enable fault injection (API_ID(0x002CU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_fault_inject_enable(void)
{
    FMC_ECCCS |= FMC_ECCCS_ECCINJEN;
}

/*!
    \brief      disable fault injection (API_ID(0x002DU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void fmc_fault_inject_disable(void)
{
    FMC_ECCCS &= ~FMC_ECCCS_ECCINJEN;
}

/*!
    \brief      get the ecc error address (API_ID(0x002EU))
    \param[in]  none
    \param[out] none
    \retval     the ecc error address
*/
uint32_t fmc_ecc_address_get(void)
{
    return FMC_ECCADDR;
}

/*!
    \brief      get FMC flag status (API_ID(0x002FU))
    \param[in]  flag: FMC flag
                only one parameter can be selected which is shown as below:
      \arg        FMC_FLAG_BUSY: FMC busy flag
      \arg        FMC_FLAG_PGSERR: FMC program sequence error flag
      \arg        FMC_FLAG_PGERR: FMC program error flag
      \arg        FMC_FLAG_PGAERR: FMC program alignment error flag
      \arg        FMC_FLAG_WPERR: FMC erase/program protection error flag
      \arg        FMC_FLAG_END: FMC end of operation flag
      \arg        FMC_FLAG_OBERR: option byte read error flag
      \arg        FMC_FLAG_OFERR: FMC offset region error flag
      \arg        FMC_FLAG_ECCCOR: single bit ECC error flag
      \arg        FMC_FLAG_ECCDET: double bits ECC error flag
      \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus fmc_flag_get(fmc_flag_enum flag)
{
    FlagStatus reval = SET;
    /* get other flag */
    if(RESET != (FMC_REG_VAL(flag) & BIT(FMC_BIT_POS(flag)))) {
        reval = SET;
    } else {
        reval = RESET;
    }
    return reval;
}

/*!
    \brief      clear the FMC flag (API_ID(0x0030U))
    \param[in]  flag: FMC flag
                only one parameter can be selected which is shown as below:
      \arg        FMC_FLAG_PGSERR: FMC program sequence error flag
      \arg        FMC_FLAG_PGERR: FMC program error flag
      \arg        FMC_FLAG_PGAERR: FMC program alignment error flag
      \arg        FMC_FLAG_WPERR: FMC erase/program protection error flag
      \arg        FMC_FLAG_END: FMC end of operation flag
      \arg        FMC_FLAG_OBERR: option byte read error flag
      \arg        FMC_FLAG_OFERR: FMC offset region error flag
      \arg        FMC_FLAG_ECCCOR: single bit ECC error flag
      \arg        FMC_FLAG_ECCDET: double bits ECC error flag
    \param[out] none
    \retval     none
*/
void fmc_flag_clear(fmc_flag_enum flag)
{
    if(FMC_FLAG_ECCCOR == flag) {
        FMC_ECCCS = (FMC_ECCCS & ~(FMC_ECCCS_ECCCOR | FMC_ECCCS_ECCDET)) | FMC_ECCCS_ECCCOR;
    } else if(FMC_FLAG_ECCDET == flag) {
        FMC_ECCCS = (FMC_ECCCS & ~(FMC_ECCCS_ECCCOR | FMC_ECCCS_ECCDET)) | FMC_ECCCS_ECCDET;
    } else {
        FMC_REG_VAL(flag) = BIT(FMC_BIT_POS(flag));
    }
}

/*!
    \brief      enable FMC interrupt (API_ID(0x0031U))
    \param[in]  interrupt: the FMC interrupt
                only one parameter can be selected which is shown as below:
      \arg        FMC_INT_END: FMC end of operation interrupt
      \arg        FMC_INT_ERR: FMC error interrupt
      \arg        FMC_INT_OBERR: FMC option byte read error interrupt
      \arg        FMC_INT_OFERR: FMC offset region error interrupt
      \arg        FMC_INT_ECCCOR: FMC single bit ECC error interrupt
    \param[out] none
    \retval     none
*/
void fmc_interrupt_enable(fmc_interrupt_enum interrupt)
{
    FMC_REG_VAL(interrupt) |= BIT(FMC_BIT_POS(interrupt));
}

/*!
    \brief      disable FMC interrupt (API_ID(0x0032U))
    \param[in]  interrupt: the FMC interrupt
                only one parameter can be selected which is shown as below:
      \arg        FMC_INT_END: FMC end of operation interrupt
      \arg        FMC_INT_ERR: FMC error interrupt
      \arg        FMC_INT_OBERR: FMC option byte read error interrupt
      \arg        FMC_INT_OFERR: FMC offset region error interrupt
      \arg        FMC_INT_ECCCOR: FMC single bit ECC error interrupt
    \param[out] none
    \retval     none
*/
void fmc_interrupt_disable(fmc_interrupt_enum interrupt)
{
    FMC_REG_VAL(interrupt) &= ~BIT(FMC_BIT_POS(interrupt));
}

/*!
    \brief      get FMC interrupt flag (API_ID(0x0033U))
    \param[in]  int_flag: FMC interrupt flag
                only one parameter can be selected which is shown as below:
      \arg        FMC_INT_FLAG_PGSERR: FMC program sequence error interrupt flag
      \arg        FMC_INT_FLAG_PGERR: FMC operation error interrupt flag
      \arg        FMC_INT_FLAG_PGAERR: FMC program alignment error interrupt flag
      \arg        FMC_INT_FLAG_WPERR: FMC erase/program protection error interrupt flag
      \arg        FMC_INT_FLAG_END: FMC end of operation interrupt flag
      \arg        FMC_INT_FLAG_OBERR: FMC option byte read error interrupt flag
      \arg        FMC_INT_FLAG_OFERR: FMC offset region error interrupt flag
      \arg        FMC_INT_FLAG_ECCCOR: FMC single bit ECC error interrupt flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus fmc_interrupt_flag_get(fmc_interrupt_flag_enum int_flag)
{
    uint32_t intenable = 0U, flagstatus = 0U;
    FlagStatus reval;
    /* get the interrupt enable bit status */
    intenable = (FMC_REG_VAL(int_flag) & BIT(FMC_BIT_POS(int_flag)));
    /* get the corresponding flag bit status */
    flagstatus = (FMC_REG_VAL2(int_flag) & BIT(FMC_BIT_POS2(int_flag)));

    if(flagstatus && intenable) {
        reval = SET;
    } else {
        reval = RESET;
    }
    return reval;
}

/*!
    \brief      clear FMC interrupt flag (API_ID(0x0034U))
    \param[in]  int_flag: FMC interrupt flag
                one or more parameters can be selected which is shown as below:
      \arg        FMC_INT_FLAG_PGSERR: FMC program sequence error interrupt flag
      \arg        FMC_INT_FLAG_PGERR: FMC operation error interrupt flag
      \arg        FMC_INT_FLAG_PGAERR: FMC program alignment error interrupt flag
      \arg        FMC_INT_FLAG_WPERR: FMC erase/program protection error interrupt flag
      \arg        FMC_INT_FLAG_END: FMC end of operation interrupt flag
      \arg        FMC_INT_FLAG_OBERR: FMC option byte read error interrupt flag
      \arg        FMC_INT_FLAG_OFERR: FMC offset region error interrupt flag
      \arg        FMC_INT_FLAG_ECCCOR: FMC single bit ECC error interrupt flag
    \param[out] none
    \retval     none
*/
void fmc_interrupt_flag_clear(fmc_interrupt_flag_enum int_flag)
{
    if(FMC_INT_FLAG_ECCCOR == int_flag) {
        FMC_ECCCS = (FMC_ECCCS & ~(FMC_ECCCS_ECCCOR | FMC_ECCCS_ECCDET)) | FMC_ECCCS_ECCCOR;
    } else {
        FMC_REG_VAL2(int_flag) = BIT(FMC_BIT_POS2(int_flag));
    }
}

/*!
    \brief      get flash power busy status (API_ID(0x0035U))
    \param[in]  none
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus fmc_power_busy_get(void)
{
    FlagStatus reval = SET;
    /* get the flag */
    if(RESET != (FMC_STAT & FMC_STAT_FLSPWR)) {
        reval = SET;
    } else {
        reval = RESET;
    }
    return reval;
}

/*!
    \brief      get the FMC state
    \param[in]  none
    \param[out] none
    \retval     state of FMC
      \arg        FMC_READY: FMC operation has been completed
      \arg        FMC_BUSY: FMC operation is in progress
      \arg        FMC_PGSERR: program sequence error
      \arg        FMC_PGERR: program error
      \arg        FMC_PGAERR: program alignment error
      \arg        FMC_WPERR: erase/program protection error
      \arg        FMC_OBERR: option byte read error
      \arg        FMC_OFERR: offset region error
*/
static fmc_state_enum fmc_state_get(void)
{
    fmc_state_enum fmc_state = FMC_READY;

    if((uint32_t)0x00U != (FMC_STAT & FMC_STAT_BUSY)) {
        fmc_state = FMC_BUSY;
    } else {
        if((uint32_t)0x00U != (FMC_STAT & FMC_STAT_WPERR)) {
            fmc_state = FMC_WPERR;
        } else if((uint32_t)0x00U != (FMC_STAT & FMC_STAT_PGSERR)) {
            fmc_state = FMC_PGSERR;
        } else if((uint32_t)0x00U != (FMC_STAT & FMC_STAT_PGERR)) {
            fmc_state = FMC_PGERR;
        } else if((uint32_t)0x00U != (FMC_STAT & FMC_STAT_PGAERR)) {
            fmc_state = FMC_PGAERR;
        } else if((uint32_t)0x00U != (FMC_STAT & FMC_STAT_OBERR)) {
            fmc_state = FMC_OBERR;
        } else if((uint32_t)0x00U != (FMC_STAT & FMC_STAT_OFERR)) {
            fmc_state = FMC_OFERR;
        } else {
            /* illegal parameters */
        }
    }
    /* return the FMC state */
    return fmc_state;
}

/*!
    \brief      check whether FMC is ready or not
    \param[in]  timeout: timeout count
    \param[out] none
    \retval     state of FMC, refer to fmc_state_enum
    \note       This function includes timeout exit scenarios.
                Modify according to the user's actual usage scenarios.
*/
static fmc_state_enum fmc_ready_wait(uint32_t timeout)
{
    fmc_state_enum fmc_state = FMC_BUSY;

    /* wait for FMC ready */
    do {
        /* get FMC state */
        fmc_state = fmc_state_get();
        timeout--;
    } while((FMC_BUSY == fmc_state) && (0x00U != timeout));

    if(FMC_BUSY == fmc_state) {
        fmc_state = FMC_TOERR;
    }
    /* return the FMC state */
    return fmc_state;
}
