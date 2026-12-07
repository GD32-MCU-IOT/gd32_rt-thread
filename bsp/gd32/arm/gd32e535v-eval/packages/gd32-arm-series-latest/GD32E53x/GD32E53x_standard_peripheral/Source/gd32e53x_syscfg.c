/*!
    \file    gd32e53x_syscfg.c
    \brief   SYSCFG driver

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

#include "gd32e53x_syscfg.h"

/* SYSCFG register bit offset */
#define ECCS0_IWAY0ECCERRBITS_OFFSET      ((uint32_t)0x00000008U)              /*!< bit offset of IWAY0ECCERRBITS in SYSCFG_ECCS0 */
#define ECCS0_IWAY1ECCERRBITS_OFFSET      ((uint32_t)0x0000000EU)              /*!< bit offset of IWAY1ECCERRBITS in SYSCFG_ECCS0 */
#define ECCS0_DWAY0ECCERRBITS_OFFSET      ((uint32_t)0x00000014U)              /*!< bit offset of DWAY0ECCERRBITS in SYSCFG_ECCS0 */
#define ECCS0_DWAY1ECCERRBITS_OFFSET      ((uint32_t)0x0000001AU)              /*!< bit offset of DWAY1ECCERRBITS in SYSCFG_ECCS0 */
#define ECCCFG0_SRAM0ECCEADDR_OFFSET      ((uint32_t)0x00000012U)              /*!< bit offset of SRAM0ECCEADDR in SYSCFG_ECCCFG0 */
#define ECCCFG0_ECCSERRBITS_OFFSET        ((uint32_t)0x0000000AU)              /*!< bit offset of ECCSERRBITS in SYSCFG_ECCCFG0 */
#define ECCCFG1_BKPECCEADDR_OFFSET        ((uint32_t)0x00000013U)              /*!< bit offset of BKPECCEADDR in SYSCFG_ECCCFG1 */
#define ECCCFG1_BKPECCERRBITS_OFFSET      ((uint32_t)0x0000000AU)              /*!< bit offset of BKPECCERRBITS in SYSCFG_ECCCFG1 */
#define ECCCFG2_IWAY0ECCEADDR_OFFSET      ((uint32_t)0x00000002U)              /*!< bit offset of IWAY0ECCEADDR in SYSCFG_ECCCFG2 */
#define ECCCFG3_IWAY1ECCEADDR_OFFSET      ((uint32_t)0x00000002U)              /*!< bit offset of IWAY1ECCEADDR in SYSCFG_ECCCFG3 */
#define ECCCFG4_DWAY0ECCEADDR_OFFSET      ((uint32_t)0x00000002U)              /*!< bit offset of DWAY0ECCEADDR in SYSCFG_ECCCFG4 */
#define ECCCFG5_DWAY1ECCEADDR_OFFSET      ((uint32_t)0x00000002U)              /*!< bit offset of DWAY1ECCEADDR in SYSCFG_ECCCFG5 */

#define I2C_FMP_MASK     ((uint32_t)0x00000007U)                               /*!< I2C fast mode plus mask */
#define LOCKUP_MASK      ((uint32_t)0x0001F0C4U)                               /*!< lockup mask */
#define BUSTO_MASK       ((uint32_t)0x0000003FU)                               /*!< bus timeout mask */
#define BUSTO_FLAG_MASK  ((uint32_t)0x0000003FU)                               /*!< bus timeout flag mask */
#define FPU_INT_MASK     ((uint32_t)0x0000003FU)                               /*!< FPU interrupt mask */
#define SRAM_WP_MASK     ((uint32_t)0xFFFFFFFFU)                               /*!< SRAM write protection mask */
#define SRAM_ECC_MASK    ((uint32_t)0x00000018U)                               /*!< SRAM ECC mask */
#define ECC_FLAG_MASK    ((uint32_t)0x00000FFFU)                               /*!< ECC flag mask */

/*!
    \brief      reset the SYSCFG registers (API_ID(0x0001U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void syscfg_deinit(void)
{
    rcu_periph_reset_enable(RCU_SYSCFGRST);
    rcu_periph_reset_disable(RCU_SYSCFGRST);
}

/*!
    \brief      get boot mode (API_ID(0x0002U))
    \param[in]  none
    \param[out] none
    \retval     uint32_t: boot mode
*/
uint32_t syscfg_bootmode_get(void)
{
    return (SYSCFG_CFG0 & SYSCFG_CFG0_BOOT_MODE);
}

/*!
    \brief      enable I2C Fm+ mode (API_ID(0x0003U))
    \param[in]  i2c_fmp: I2C fast plus mode
                only one parameter can be selected which is shown as below:
      \arg        SYSCFG_I2C0_FMP: I2C0 fast plus mode
      \arg        SYSCFG_I2C1_FMP: I2C1 fast plus mode
      \arg        SYSCFG_I2C2_FMP: I2C2 fast plus mode
    \param[out] none
    \retval     none
*/
void syscfg_i2c_fast_mode_plus_enable(uint32_t i2c_fmp)
{
    SYSCFG_CFG1 |= (i2c_fmp & I2C_FMP_MASK);
}

/*!
    \brief      disable I2C Fm+ mode (API_ID(0x0004U))
    \param[in]  i2c_fmp: I2C fast plus mode
                only one parameter can be selected which is shown as below:
      \arg        SYSCFG_I2C0_FMP: I2C0 fast plus mode
      \arg        SYSCFG_I2C1_FMP: I2C1 fast plus mode
      \arg        SYSCFG_I2C2_FMP: I2C2 fast plus mode
    \param[out] none
    \retval     none
*/
void syscfg_i2c_fast_mode_plus_disable(uint32_t i2c_fmp)
{
    SYSCFG_CFG1 &= ~(i2c_fmp & I2C_FMP_MASK);
}

/*!
    \brief      enable lockup (API_ID(0x0005U))
    \param[in]  lockup: lockup source
                one or more parameters can be selected which are shown as below:
      \arg        SYSCFG_LOCKUP_PVD: programmable voltage detector lockup
      \arg        SYSCFG_LOCKUP_CPU: CPU lockup
      \arg        SYSCFG_LOCKUP_BKPSRAM_ECCMERR: BKPSRAM ECC multi-bits error lockup
      \arg        SYSCFG_LOCKUP_SRAM0_ECCMERR: SRAM0 ECC multi-bits error lockup
      \arg        SYSCFG_LOCKUP_DCACHE_WAY0_ECCMERR: DCACHE way0 ECC multi-bits error lockup
      \arg        SYSCFG_LOCKUP_ICACHE_WAY0_ECCMERR: ICACHE way0 ECC multi-bits error lockup
      \arg        SYSCFG_LOCKUP_DCACHE_WAY1_ECCMERR: DCACHE way1 ECC multi-bits error lockup
      \arg        SYSCFG_LOCKUP_ICACHE_WAY1_ECCMERR: ICACHE way1 ECC multi-bits error lockup
    \param[out] none
    \retval     none
*/
void syscfg_lockup_enable(uint32_t lockup)
{
    SYSCFG_LKCTL |= (lockup & LOCKUP_MASK);
}

/*!
    \brief      enable bus timeout (API_ID(0x0006U))
    \param[in]  bus_timeout: bus timeout source
                one or more parameters can be selected which are shown as below:
      \arg        SYSCFG_BUSTO_CPUCBUS_FAST: CPU Cbus-Fast timeout
      \arg        SYSCFG_BUSTO_CPUCBUS_SLOW: CPU Cbus-Slow timeout
      \arg        SYSCFG_BUSTO_CPUSBUS_FAST: CPU Sbus-Fast timeout
      \arg        SYSCFG_BUSTO_CPUSBUS_SLOW: CPU Sbus-Slow timeout
      \arg        SYSCFG_BUSTO_DMA0: DMA0 bus timeout
      \arg        SYSCFG_BUSTO_DMA1: DMA1 bus timeout
    \param[out] none
    \retval     none
*/
void syscfg_bus_timeout_enable(uint32_t bus_timeout)
{
    SYSCFG_BUSTO |= (bus_timeout & BUSTO_MASK);
}

/*!
    \brief      disable bus timeout (API_ID(0x0007U))
    \param[in]  bus_timeout: bus timeout source
                one or more parameters can be selected which are shown as below:
      \arg        SYSCFG_BUSTO_CPUCBUS_FAST: CPU Cbus-Fast timeout
      \arg        SYSCFG_BUSTO_CPUCBUS_SLOW: CPU Cbus-Slow timeout
      \arg        SYSCFG_BUSTO_CPUSBUS_FAST: CPU Sbus-Fast timeout
      \arg        SYSCFG_BUSTO_CPUSBUS_SLOW: CPU Sbus-Slow timeout
      \arg        SYSCFG_BUSTO_DMA0: DMA0 bus timeout
      \arg        SYSCFG_BUSTO_DMA1: DMA1 bus timeout
    \param[out] none
    \retval     none
*/
void syscfg_bus_timeout_disable(uint32_t bus_timeout)
{
    SYSCFG_BUSTO &= ~(bus_timeout & BUSTO_MASK);
}

/*!
    \brief      get cache ECC error bits (API_ID(0x0008U))
    \param[in]  cache_way: cache way selection
                only one parameter can be selected which is shown as below:
      \arg        SYSCFG_CACHE_ICACHE_WAY0: ICACHE way0
      \arg        SYSCFG_CACHE_ICACHE_WAY1: ICACHE way1
      \arg        SYSCFG_CACHE_DCACHE_WAY0: DCACHE way0
      \arg        SYSCFG_CACHE_DCACHE_WAY1: DCACHE way1
    \param[out] none
    \retval     uint32_t: cache ECC error bits
*/
uint32_t syscfg_cache_ecc_error_bits_get(uint32_t cache_way)
{
    uint32_t reval = 0U;

    switch(cache_way) {
    case SYSCFG_CACHE_ICACHE_WAY0:
        reval = (SYSCFG_ECCS0 & SYSCFG_ECCS0_IWAY0ECCERRBITS) >> ECCS0_IWAY0ECCERRBITS_OFFSET;
        break;
    case SYSCFG_CACHE_ICACHE_WAY1:
        reval = (SYSCFG_ECCS0 & SYSCFG_ECCS0_IWAY1ECCERRBITS) >> ECCS0_IWAY1ECCERRBITS_OFFSET;
        break;
    case SYSCFG_CACHE_DCACHE_WAY0:
        reval = (SYSCFG_ECCS0 & SYSCFG_ECCS0_DWAY0ECCERRBITS) >> ECCS0_DWAY0ECCERRBITS_OFFSET;
        break;
    case SYSCFG_CACHE_DCACHE_WAY1:
        reval = (SYSCFG_ECCS0 & SYSCFG_ECCS0_DWAY1ECCERRBITS) >> ECCS0_DWAY1ECCERRBITS_OFFSET;
        break;
    default:
        break;
    }

    return reval;
}

/*!
    \brief      enable FPU interrupt (API_ID(0x0009U))
    \param[in]  fpu_int: FPU interrupt source
                one or more parameters can be selected which are shown as below:
      \arg        SYSCFG_FPUINT_INVALID_OPERATION: invalid operation interrupt enable bit
      \arg        SYSCFG_FPUINT_DIV0: divide by 0 interrupt enable bit
      \arg        SYSCFG_FPUINT_UNDERFLOW: underflow interrupt enable bit
      \arg        SYSCFG_FPUINT_OVERFLOW: overflow interrupt enable bit
      \arg        SYSCFG_FPUINT_INPUT_ABNORMAL: input abnormal interrupt enable bit
      \arg        SYSCFG_FPUINT_INEXACT: inexact interrupt enable bit
    \param[out] none
    \retval     none
*/
void syscfg_fpu_interrupt_enable(uint32_t fpu_int)
{
    SYSCFG_FPUINTEN |= (fpu_int & FPU_INT_MASK);
}

/*!
    \brief      disable FPU interrupt (API_ID(0x000AU))
    \param[in]  fpu_int: FPU interrupt source
                one or more parameters can be selected which are shown as below:
      \arg        SYSCFG_FPUINT_INVALID_OPERATION: invalid operation interrupt enable bit
      \arg        SYSCFG_FPUINT_DIV0: divide by 0 interrupt enable bit
      \arg        SYSCFG_FPUINT_UNDERFLOW: underflow interrupt enable bit
      \arg        SYSCFG_FPUINT_OVERFLOW: overflow interrupt enable bit
      \arg        SYSCFG_FPUINT_INPUT_ABNORMAL: input abnormal interrupt enable bit
      \arg        SYSCFG_FPUINT_INEXACT: inexact interrupt enable bit
    \param[out] none
    \retval     none
*/
void syscfg_fpu_interrupt_disable(uint32_t fpu_int)
{
    SYSCFG_FPUINTEN &= ~(fpu_int & FPU_INT_MASK);
}

/*!
    \brief     enable SRAM page 0-31 write protection (API_ID(0x000BU))
    \param[in]  sram_page: SRAM page write protection selection
                one or more parameters can be selected which are shown as below:
      \arg        SYSCFG_SRAM_PAGE_0 ~ SYSCFG_SRAM_PAGE_31: SRAM page 0 ~ 31 write protection
    \param[out] none
    \retval     none
*/
void syscfg_sram_page0_writeprotect_enable(uint32_t sram_page)
{
    SYSCFG_SRAMWP0 |= (sram_page & SRAM_WP_MASK);
}

/*!
    \brief      enable SRAM page 32-63 write protection (API_ID(0x000CU))
    \param[in]  sram_page: SRAM page write protection selection
                one or more parameters can be selected which are shown as below:
      \arg        SYSCFG_SRAM_PAGE_32 ~ SYSCFG_SRAM_PAGE_63: SRAM page 32 ~ 63 write protection
    \param[out] none
    \retval     none
*/
void syscfg_sram_page1_writeprotect_enable(uint32_t sram_page)
{
    SYSCFG_SRAMWP1 |= (sram_page & SRAM_WP_MASK);
}

/*!
    \brief      get SRAM page write protection status (API_ID(0x000DU))
    \param[in]  register_num: SRAM write protection register selection
                only one parameter can be selected which is shown as below:
      \arg        SYSCFG_SRAM_WP_REG0: SRAMWP0 register (page 0-31)
      \arg        SYSCFG_SRAM_WP_REG1: SRAMWP1 register (page 32-63)
    \param[out] none
    \retval     uint32_t: SRAM write protection status
*/
uint32_t syscfg_sram_page_writeprotect_status_get(uint32_t register_num)
{
    uint32_t reval = 0U;
    if(SYSCFG_SRAM_WP_REG0 == register_num) {
        reval = SYSCFG_SRAMWP0;
    } else {
        reval = SYSCFG_SRAMWP1;
    }
    return reval;
}

/*!
    \brief      get SRAM0 ECC error address (API_ID(0x000EU))
    \param[in]  none
    \param[out] none
    \retval     uint32_t: SRAM0 ECC error address
*/
uint32_t syscfg_sram0_ecc_error_address_get(void)
{
    return ((SYSCFG_ECCCFG0 & SYSCFG_ECCCFG0_SRAM0ECCEADDR) >> ECCCFG0_SRAM0ECCEADDR_OFFSET);
}

/*!
    \brief      get SRAM0 ECC error bits (API_ID(0x000FU))
    \param[in]  none
    \param[out] none
    \retval     uint32_t: SRAM0 ECC error bits
*/
uint32_t syscfg_sram0_ecc_error_bits_get(void)
{
    return ((SYSCFG_ECCCFG0 & SYSCFG_ECCCFG0_ECCSERRBITS) >> ECCCFG0_ECCSERRBITS_OFFSET);
}

/*!
    \brief      get BKPSRAM ECC error address (API_ID(0x0010U))
    \param[in]  none
    \param[out] none
    \retval     uint32_t: BKPSRAM ECC error address
*/
uint32_t syscfg_bkpsram_ecc_error_address_get(void)
{
    return ((SYSCFG_ECCCFG1 & SYSCFG_ECCCFG1_BKPECCEADDR) >> ECCCFG1_BKPECCEADDR_OFFSET);
}

/*!
    \brief      get BKPSRAM ECC error bits (API_ID(0x0011U))
    \param[in]  none
    \param[out] none
    \retval     uint32_t: BKPSRAM ECC error bits
*/
uint32_t syscfg_bkpsram_ecc_error_bits_get(void)
{
    return ((SYSCFG_ECCCFG1 & SYSCFG_ECCCFG1_BKPECCERRBITS) >> ECCCFG1_BKPECCERRBITS_OFFSET);
}

/*!
    \brief      get ICACHE way0 ECC error address (API_ID(0x0012U))
    \param[in]  none
    \param[out] none
    \retval     uint32_t: ICACHE way0 ECC error address
*/
uint32_t syscfg_icache_way0_ecc_error_address_get(void)
{
    return ((SYSCFG_ECCCFG2 & SYSCFG_ECCCFG2_IWAY0ECCEADDR) >> ECCCFG2_IWAY0ECCEADDR_OFFSET);
}

/*!
    \brief      get ICACHE way1 ECC error address (API_ID(0x0013U))
    \param[in]  none
    \param[out] none
    \retval     uint32_t: ICACHE way1 ECC error address
*/
uint32_t syscfg_icache_way1_ecc_error_address_get(void)
{
    return ((SYSCFG_ECCCFG3 & SYSCFG_ECCCFG3_IWAY1ECCEADDR) >> ECCCFG3_IWAY1ECCEADDR_OFFSET);
}

/*!
    \brief      get DCACHE way0 ECC error address (API_ID(0x0014U))
    \param[in]  none
    \param[out] none
    \retval     uint32_t: DCACHE way0 ECC error address
*/
uint32_t syscfg_dcache_way0_ecc_error_address_get(void)
{
    return ((SYSCFG_ECCCFG4 & SYSCFG_ECCCFG4_DWAY0ECCEADDR) >> ECCCFG4_DWAY0ECCEADDR_OFFSET);
}

/*!
    \brief      get DCACHE way1 ECC error address (API_ID(0x0015U))
    \param[in]  none
    \param[out] none
    \retval     uint32_t: DCACHE way1 ECC error address
*/
uint32_t syscfg_dcache_way1_ecc_error_address_get(void)
{
    return ((SYSCFG_ECCCFG5 & SYSCFG_ECCCFG5_DWAY1ECCEADDR) >> ECCCFG5_DWAY1ECCEADDR_OFFSET);
}

/*!
    \brief      get SYSCFG ECC flag (API_ID(0x0016U))
    \param[in]  flag: SYSCFG ECC flag
                only one parameter can be selected which is shown as below:
      \arg        SYSCFG_FLAG_SRAM0_ECCME: SRAM0 multi-bits non-correction error flag
      \arg        SYSCFG_FLAG_SRAM0_ECCSE: SRAM0 single bit correction error flag
      \arg        SYSCFG_FLAG_BKPSRAM_ECCME: BKPSRAM multi-bits non-correction error flag
      \arg        SYSCFG_FLAG_BKPSRAM_ECCSE: BKPSRAM single-bit correction event flag
      \arg        SYSCFG_FLAG_ICACHE_WAY0_ECCME: ICACHE way0 SRAM multi-bits non-correction error flag
      \arg        SYSCFG_FLAG_ICACHE_WAY0_ECCSE: ICACHE way0 SRAM single-bit correction event flag
      \arg        SYSCFG_FLAG_DCACHE_WAY0_ECCME: DCACHE way0 SRAM multi-bits non-correction error flag
      \arg        SYSCFG_FLAG_DCACHE_WAY0_ECCSE: DCACHE way0 SRAM single-bit correction event flag
      \arg        SYSCFG_FLAG_ICACHE_WAY1_ECCME: ICACHE way1 SRAM multi-bits non-correction error flag
      \arg        SYSCFG_FLAG_ICACHE_WAY1_ECCSE: ICACHE way1 SRAM single-bit correction event flag
      \arg        SYSCFG_FLAG_DCACHE_WAY1_ECCME: DCACHE way1 SRAM multi-bits non-correction error flag
      \arg        SYSCFG_FLAG_DCACHE_WAY1_ECCSE: DCACHE way1 SRAM single-bit correction event flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus syscfg_flag_get(uint32_t flag)
{
    FlagStatus reval = RESET;

    if(RESET != (SYSCFG_ECCS1 & flag)) {
        reval = SET;
    } else {
        reval = RESET;
    }

    return reval;
}

/*!
    \brief      clear SYSCFG ECC flag (API_ID(0x0017U))
    \param[in]  flag: SYSCFG ECC flag
                one or more parameters can be selected which are shown as below:
      \arg        SYSCFG_FLAG_SRAM0_ECCME: SRAM0 multi-bits non-correction error flag
      \arg        SYSCFG_FLAG_SRAM0_ECCSE: SRAM0 single bit correction error flag
      \arg        SYSCFG_FLAG_BKPSRAM_ECCME: BKPSRAM multi-bits non-correction error flag
      \arg        SYSCFG_FLAG_BKPSRAM_ECCSE: BKPSRAM single-bit correction event flag
      \arg        SYSCFG_FLAG_ICACHE_WAY0_ECCME: ICACHE way0 SRAM multi-bits non-correction error flag
      \arg        SYSCFG_FLAG_ICACHE_WAY0_ECCSE: ICACHE way0 SRAM single-bit correction event flag
      \arg        SYSCFG_FLAG_DCACHE_WAY0_ECCME: DCACHE way0 SRAM multi-bits non-correction error flag
      \arg        SYSCFG_FLAG_DCACHE_WAY0_ECCSE: DCACHE way0 SRAM single-bit correction event flag
      \arg        SYSCFG_FLAG_ICACHE_WAY1_ECCME: ICACHE way1 SRAM multi-bits non-correction error flag
      \arg        SYSCFG_FLAG_ICACHE_WAY1_ECCSE: ICACHE way1 SRAM single-bit correction event flag
      \arg        SYSCFG_FLAG_DCACHE_WAY1_ECCME: DCACHE way1 SRAM multi-bits non-correction error flag
      \arg        SYSCFG_FLAG_DCACHE_WAY1_ECCSE: DCACHE way1 SRAM single-bit correction event flag
    \param[out] none
    \retval     none
*/
void syscfg_flag_clear(uint32_t flag)
{
    SYSCFG_ECCS1 = flag & ECC_FLAG_MASK;
}

/*!
    \brief      get SYSCFG bus timeout flag (API_ID(0x0018U))
    \param[in]  flag: SYSCFG bus timeout flag
                only one parameter can be selected which is shown as below:
      \arg        SYSCFG_FLAG_CPUCBUS_FAST_TO: CPU Cbus-Fast timeout flag
      \arg        SYSCFG_FLAG_CPUCBUS_SLOW_TO: CPU Cbus-Slow timeout flag
      \arg        SYSCFG_FLAG_CPUSBUS_FAST_TO: CPU Sbus-Fast timeout flag
      \arg        SYSCFG_FLAG_CPUSBUS_SLOW_TO: CPU Sbus-Slow timeout flag
      \arg        SYSCFG_FLAG_DMA0_BUSTO: DMA0 bus timeout flag
      \arg        SYSCFG_FLAG_DMA1_BUSTO: DMA1 bus timeout flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus syscfg_bus_timeout_flag_get(uint32_t flag)
{
    FlagStatus reval = RESET;

    if(RESET != (SYSCFG_BUSTOSTAT & flag)) {
        reval = SET;
    } else {
        reval = RESET;
    }

    return reval;
}

/*!
    \brief      clear SYSCFG bus timeout flag (API_ID(0x0019U))
    \param[in]  flag: SYSCFG bus timeout flag
                one or more parameters can be selected which are shown as below:
      \arg        SYSCFG_FLAG_CPUCBUS_FAST_TO: CPU Cbus-Fast timeout flag
      \arg        SYSCFG_FLAG_CPUCBUS_SLOW_TO: CPU Cbus-Slow timeout flag
      \arg        SYSCFG_FLAG_CPUSBUS_FAST_TO: CPU Sbus-Fast timeout flag
      \arg        SYSCFG_FLAG_CPUSBUS_SLOW_TO: CPU Sbus-Slow timeout flag
      \arg        SYSCFG_FLAG_DMA0_BUSTO: DMA0 bus timeout flag
      \arg        SYSCFG_FLAG_DMA1_BUSTO: DMA1 bus timeout flag
    \param[out] none
    \retval     none
*/
void syscfg_bus_timeout_flag_clear(uint32_t flag)
{
    SYSCFG_BUSTOSTAT = flag & BUSTO_FLAG_MASK;
}

/*!
    \brief      enable SYSCFG ECC interrupt (API_ID(0x001AU))
    \param[in]  interrupt: SYSCFG ECC interrupt source
                only one parameter can be selected which is shown as below:
      \arg        SYSCFG_INT_FLASH_ECC: flash multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_SRAM0_ECCME: SRAM0 multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_SRAM0_ECCSE: SRAM0 single bit correction error NMI interrupt
      \arg        SYSCFG_INT_BKPSRAM_ECCME: BKPSRAM multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_BKPSRAM_ECCSE: BKPSRAM single bit correction error interrupt
      \arg        SYSCFG_INT_ICACHE_WAY0_ECCME: ICACHE way0 multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_ICACHE_WAY0_ECCSE: ICACHE way0 single bit correction error interrupt
      \arg        SYSCFG_INT_ICACHE_WAY1_ECCME: ICACHE way1 multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_ICACHE_WAY1_ECCSE: ICACHE way1 single bit correction error interrupt
      \arg        SYSCFG_INT_DCACHE_WAY0_ECCME: DCACHE way0 multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_DCACHE_WAY0_ECCSE: DCACHE way0 single bit correction error interrupt
      \arg        SYSCFG_INT_DCACHE_WAY1_ECCME: DCACHE way1 multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_DCACHE_WAY1_ECCSE: DCACHE way1 single bit correction error interrupt
    \param[out] none
    \retval     none
*/
void syscfg_ecc_interrupt_enable(syscfg_interrupt_enum interrupt)
{
    SYSCFG_REG_VAL(interrupt) |= BIT(SYSCFG_BIT_POS(interrupt));
}

/*!
    \brief      disable SYSCFG ECC interrupt (API_ID(0x001BU))
    \param[in]  interrupt: SYSCFG ECC interrupt source
                only one parameter can be selected which is shown as below:
      \arg        SYSCFG_INT_FLASH_ECC: flash multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_SRAM0_ECCME: SRAM0 multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_SRAM0_ECCSE: SRAM0 single bit correction error NMI interrupt
      \arg        SYSCFG_INT_BKPSRAM_ECCME: BKPSRAM multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_BKPSRAM_ECCSE: BKPSRAM single bit correction error interrupt
      \arg        SYSCFG_INT_ICACHE_WAY0_ECCME: ICACHE way0 multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_ICACHE_WAY0_ECCSE: ICACHE way0 single bit correction error interrupt
      \arg        SYSCFG_INT_ICACHE_WAY1_ECCME: ICACHE way1 multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_ICACHE_WAY1_ECCSE: ICACHE way1 single bit correction error interrupt
      \arg        SYSCFG_INT_DCACHE_WAY0_ECCME: DCACHE way0 multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_DCACHE_WAY0_ECCSE: DCACHE way0 single bit correction error interrupt
      \arg        SYSCFG_INT_DCACHE_WAY1_ECCME: DCACHE way1 multi-bits non-correction error NMI interrupt
      \arg        SYSCFG_INT_DCACHE_WAY1_ECCSE: DCACHE way1 single bit correction error interrupt
    \param[out] none
    \retval     none
*/
void syscfg_ecc_interrupt_disable(syscfg_interrupt_enum interrupt)
{
    SYSCFG_REG_VAL(interrupt) &= ~BIT(SYSCFG_BIT_POS(interrupt));
}

/*!
    \brief      get SYSCFG interrupt flag status (API_ID(0x001CU))
    \param[in]  int_flag: SYSCFG interrupt flag
                only one parameter can be selected which is shown as below:
      \arg        SYSCFG_INT_FLAG_SRAM0_ECCME: SRAM0 multi-bits non-correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_SRAM0_ECCSE: SRAM0 single bit correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_BKPSRAM_ECCME: BKPSRAM multi-bits non-correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_BKPSRAM_ECCSE: BKPSRAM single-bit correction event interrupt flag
      \arg        SYSCFG_INT_FLAG_ICACHE_WAY0_ECCME: ICACHE way0 multi-bits non-correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_ICACHE_WAY0_ECCSE: ICACHE way0 single-bit correction event interrupt flag
      \arg        SYSCFG_INT_FLAG_DCACHE_WAY0_ECCME: DCACHE way0 multi-bits non-correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_DCACHE_WAY0_ECCSE: DCACHE way0 single-bit correction event interrupt flag
      \arg        SYSCFG_INT_FLAG_ICACHE_WAY1_ECCME: ICACHE way1 multi-bits non-correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_ICACHE_WAY1_ECCSE: ICACHE way1 single-bit correction event interrupt flag
      \arg        SYSCFG_INT_FLAG_DCACHE_WAY1_ECCME: DCACHE way1 multi-bits non-correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_DCACHE_WAY1_ECCSE: DCACHE way1 single-bit correction event interrupt flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus syscfg_interrupt_flag_get(syscfg_interrupt_flag_enum int_flag)
{
    FlagStatus status = RESET;
    uint32_t int_enable;
    uint32_t flag_status;

    /* get the status of interrupt enable bit */
    int_enable = (SYSCFG_REG_VAL(int_flag) & BIT(SYSCFG_BIT_POS(int_flag)));
    /* get the status of interrupt flag */
    flag_status = (SYSCFG_REG_VAL2(int_flag) & BIT(SYSCFG_BIT_POS2(int_flag)));

    /* check if both interrupt is enabled and flag is set */
    if((0U != int_enable) && (0U != flag_status)) {
        status = SET;
    } else {
        status = RESET;
    }

    return status;
}

/*!
    \brief      clear SYSCFG interrupt flag (API_ID(0x001DU))
    \param[in]  int_flag: SYSCFG interrupt flag
                only one parameter can be selected which is shown as below:
      \arg        SYSCFG_INT_FLAG_SRAM0_ECCME: SRAM0 multi-bits non-correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_SRAM0_ECCSE: SRAM0 single bit correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_BKPSRAM_ECCME: BKPSRAM multi-bits non-correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_BKPSRAM_ECCSE: BKPSRAM single-bit correction event interrupt flag
      \arg        SYSCFG_INT_FLAG_ICACHE_WAY0_ECCME: ICACHE way0 multi-bits non-correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_ICACHE_WAY0_ECCSE: ICACHE way0 single-bit correction event interrupt flag
      \arg        SYSCFG_INT_FLAG_DCACHE_WAY0_ECCME: DCACHE way0 multi-bits non-correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_DCACHE_WAY0_ECCSE: DCACHE way0 single-bit correction event interrupt flag
      \arg        SYSCFG_INT_FLAG_ICACHE_WAY1_ECCME: ICACHE way1 multi-bits non-correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_ICACHE_WAY1_ECCSE: ICACHE way1 single-bit correction event interrupt flag
      \arg        SYSCFG_INT_FLAG_DCACHE_WAY1_ECCME: DCACHE way1 multi-bits non-correction error interrupt flag
      \arg        SYSCFG_INT_FLAG_DCACHE_WAY1_ECCSE: DCACHE way1 single-bit correction event interrupt flag
    \param[out] none
    \retval     none
*/
void syscfg_interrupt_flag_clear(syscfg_interrupt_flag_enum int_flag)
{
    /* write 1 to the flag bit position in ECCS1 to clear */
    SYSCFG_REG_VAL2(int_flag) = BIT(SYSCFG_BIT_POS2(int_flag));
}
