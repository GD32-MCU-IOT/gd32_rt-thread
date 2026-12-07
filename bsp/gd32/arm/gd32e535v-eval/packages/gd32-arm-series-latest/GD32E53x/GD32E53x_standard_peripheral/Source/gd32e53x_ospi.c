/*!
    \file    gd32e53x_ospi.c
    \brief   OSPI driver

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

#include "gd32e53x_ospi.h"
#include <stdio.h>

/* OSPI register bit mask */
#define OSPI_INT_MASK              ((uint32_t)0x001F0000U)               /*!< ospi interrupt mask */

/* ospi configure the registers */
static void ospi_config(ospi_parameter_struct *ospi_struct, ospi_regular_cmd_struct *cmd_struct);

/*!
    \brief      reset the OSPI peripheral (API_ID(0x0001U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_deinit(void)
{
    /* reset OSPI */
    rcu_periph_reset_enable(RCU_OSPIRST);
    rcu_periph_reset_disable(RCU_OSPIRST);
}

/*!
    \brief      initialize the parameters of OSPI struct with default values (API_ID(0x0002U))
    \param[in]  none
    \param[out] ospi_struct: the initialized struct ospi_parameter_struct pointer
    \retval     none
*/
void ospi_struct_init(ospi_parameter_struct *ospi_struct)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(ospi_struct)) {
        fw_debug_report_err(OSPI_MODULE_ID, API_ID(0x0002U), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        /* configure the structure with default value */
        ospi_struct->prescaler               = 2U;
        ospi_struct->sample_shift            = OSPI_SAMPLE_SHIFTING_NONE;
        ospi_struct->fifo_threshold          = OSPI_FIFO_THRESHOLD_4;
        ospi_struct->device_size             = OSPI_MESZ_512_MBS;
        ospi_struct->free_clock_run          = OSPI_CLOCK_FREE_RUN_DISABLE;
        ospi_struct->cs_boundary             = 0U;
        ospi_struct->cs_hightime             = OSPI_CS_HIGH_TIME_3_CYCLE;
        ospi_struct->memory_type_select_csn0 = OSPI_MICRON_MODE;
        ospi_struct->memory_type_select_csn1 = OSPI_MICRON_MODE;
        ospi_struct->delay_hold_cycle        = OSPI_DELAY_HOLD_NONE;
        ospi_struct->sample_delay            = OSPI_SAMPLE_DELAY_DISABLE;
        ospi_struct->refrate                 = 0U;
        ospi_struct->csn_select              = OSPI_CSN0_OUTPUT;
    }
}

/*!
    \brief      initialize OSPI parameter (API_ID(0x0003U))
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
      \arg        prescaler: between 0 and 255
      \arg        fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
      \arg        sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
      \arg        device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                               OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                               OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
      \arg        cs_hightime: OSPI_CS_HIGH_TIME_1_CYCLE, OSPI_CS_HIGH_TIME_2_CYCLE
                               OSPI_CS_HIGH_TIME_3_CYCLE, OSPI_CS_HIGH_TIME_4_CYCLE
                               OSPI_CS_HIGH_TIME_5_CYCLE, OSPI_CS_HIGH_TIME_6_CYCLE
                               OSPI_CS_HIGH_TIME_7_CYCLE, OSPI_CS_HIGH_TIME_8_CYCLE
      \arg        memory_type_select_csn0: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                                           OSPI_MACRONIX_RAM_MODE, OSPI_HYPERBUS_MEMORY_MODE, OSPI_HYPERBUS_REGISTER_MODE
      \arg        memory_type_select_csn1: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                                           OSPI_MACRONIX_RAM_MODE, OSPI_HYPERBUS_MEMORY_MODE, OSPI_HYPERBUS_REGISTER_MODE
                  free_clock_run: OSPI_CLOCK_FREE_RUN_DISABLE, OSPI_CLOCK_FREE_RUN_ENABLE
      \arg        delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
      \arg        sample_delay: OSPI_SAMPLE_DELAY_DISABLE, OSPI_SAMPLE_DELAY_ENABLE
      \arg        cs_boundary: between 0 and 31
      \arg        refrate: between 0 and 0xFFFFFFFF
      \arg        csn_select: OSPI_CSN0_OUTPUT, OSPI_CSN1_OUTPUT
    \param[out] none
    \retval     none
    \note       This function contains scenarios leading to an infinite loop.
                Modify according to the user's actual usage scenarios.
*/
void ospi_init(ospi_parameter_struct *ospi_struct)
{
    uint32_t reg = 0U;

#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(ospi_struct)) {
        fw_debug_report_err(OSPI_MODULE_ID, API_ID(0x0003U), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {

        /* configure memory type, device size, chip select high time, delay block bypass, free running clock, clock mode */
        reg = OSPI_DCFG0;

        reg &= ~(OSPI_DCFG0_RCKADD | OSPI_DCFG0_DTYSEL0 | OSPI_DCFG0_DTYSEL1 | OSPI_DCFG0_MESZ |
                 OSPI_DCFG0_CSHC | OSPI_DCFG0_RXSFT | OSPI_DCFG0_RSCKDEN | OSPI_DCFG0_FRCK);

        reg |= ((ospi_struct->device_size & OSPI_DCFG0_MESZ) |
                (ospi_struct->cs_hightime & OSPI_DCFG0_CSHC) |
                (OSPI_DTYSEL_CSN0(ospi_struct->memory_type_select_csn0)) |
                (OSPI_DTYSEL_CSN1(ospi_struct->memory_type_select_csn1)) |
                (ospi_struct->free_clock_run & OSPI_DCFG0_FRCK) |
                (ospi_struct->sample_delay & OSPI_DCFG0_RSCKDEN));

        OSPI_DCFG0 = reg;

        /* configure chip select boundary and maximun transfer */
        OSPI_DCFG2 = (OSPI_DCFG2 & ~OSPI_DCFG2_CSBND) | ((ospi_struct->cs_boundary << 16) & OSPI_DCFG2_CSBND);

        /* configure refresh */
        OSPI_DCFG3 = (OSPI_DCFG3 & ~OSPI_DCFG3_REFRATE) | (ospi_struct->refrate & OSPI_DCFG3_REFRATE);

        /* configure FIFO threshold */
        OSPI_CTL = (OSPI_CTL & ~OSPI_CTL_FTL) | (ospi_struct->fifo_threshold & OSPI_CTL_FTL);

        /* wait till BUSY flag reset */
        while(RESET != (OSPI_STAT & OSPI_FLAG_BUSY)) {
        }

        /* configure clock prescaler */
        OSPI_DCFG1 = (OSPI_DCFG1 & ~OSPI_DCFG1_PSC) | OSPI_PSC(ospi_struct->prescaler);

        /* configure CSN1 output */
        OSPI_CTL = (OSPI_CTL & ~(OSPI_CTL_CSN1EN)) | (ospi_struct->csn_select & OSPI_CTL_CSN1EN);

        /* configure sample shifting and delay hold quarter cycle */
        OSPI_TIMCFG0 = (OSPI_TIMCFG0 & ~(OSPI_TIMCFG0_SSAMPLE | OSPI_TIMCFG0_DEHQC)) | (ospi_struct->sample_shift |
                       ospi_struct->delay_hold_cycle);
    }
}

/*!
    \brief      enable OSPI (API_ID(0x0004U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_enable(void)
{
    OSPI_CTL |= (uint32_t)OSPI_CTL_OSPIEN;
}

/*!
    \brief      disable OSPI (API_ID(0x0005U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_disable(void)
{
    OSPI_CTL &= (uint32_t)(~OSPI_CTL_OSPIEN);
}

/*!
    \brief      select device (API_ID(0x0006U)
    \param[in]  deviceid: OSPI device select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_DEVICE0_SELECT: OSPI select flash 0
      \arg        OSPI_DEVICE1_SELECT: OSPI select flash 1
    \param[out] none
    \retval     none
*/
void ospi_device_select(uint32_t deviceid)
{
    OSPI_CTL &= (uint32_t)(~OSPI_CTL_DEVS);
    OSPI_CTL |= (uint32_t)(deviceid & OSPI_CTL_DEVS);
}

/*!
    \brief      configure device memory type(API_ID(0x0007U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  dtysel: OSPI device type select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_MICRON_MODE: micron mode
      \arg        OSPI_MACRONIX_MODE: micronix mode
      \arg        OSPI_STANDARD_MODE: standard mode
      \arg        OSPI_MACRONIX_RAM_MODE: micronix ram mode
      \arg        OSPI_HYPERBUS_MEMORY_MODE: hyperbus memory mode
      \arg        OSPI_HYPERBUS_REGISTER_MODE: hyperbus register mode
    \param[out] none
    \retval     none
*/
void ospi_device_memory_type_config(ospi_csn_enum csn, uint32_t dtysel)
{
    if(OSPI_CSN0 == csn) {
        OSPI_DCFG0 &= (uint32_t)(~OSPI_DCFG0_DTYSEL0);
        OSPI_DCFG0 |= (uint32_t)OSPI_DTYSEL_CSN0(dtysel);
    } else {
        OSPI_DCFG0 &= (uint32_t)(~OSPI_DCFG0_DTYSEL1);
        OSPI_DCFG0 |= (uint32_t)OSPI_DTYSEL_CSN1(dtysel);
    }
}

/*!
    \brief      configure device memory size (API_ID(0x0008U)
    \param[in]  mesz: device memory size
                only one parameter can be selected which is shown as below:
      \arg        OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
      \arg        OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
      \arg        OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
    \param[out] none
    \retval     none
*/
void ospi_device_memory_size_config(uint32_t mesz)
{
    OSPI_DCFG0 &= (uint32_t)(~OSPI_DCFG0_MESZ);
    OSPI_DCFG0 |= (uint32_t)(mesz & OSPI_DCFG0_MESZ);
}

/*!
    \brief      select functional mode (API_ID(0x0009U)
    \param[in]  fmod: OSPI functional mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INDIRECT_WRITE: OSPI indirect write mode
      \arg        OSPI_INDIRECT_READ: OSPI indirect read mode
      \arg        OSPI_STATUS_POLLING: OSPI status polling mode
      \arg        OSPI_MEMORY_MAPPED: OSPI memory mapped mode
    \param[out] none
    \retval     none
*/
void ospi_functional_mode_config(uint32_t fmod)
{
    OSPI_CTL &= (uint32_t)(~OSPI_CTL_FMOD);
    OSPI_CTL |= (uint32_t)(fmod & OSPI_CTL_FMOD);
}

/*!
    \brief      select which csn to output in indirect model
    \param[in]  ncs_sel: OSPI csn output select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0_OUTPUT: OSPI csn0 output
      \arg        OSPI_CSN1_OUTPUT: OSPI csn1 output
    \param[out] none
    \retval     none
*/
void ospi_csn_output_config(uint32_t csn_sel)
{
    OSPI_CTL &= (uint32_t)(~OSPI_CTL_CSN1EN);
    OSPI_CTL |= (uint32_t)(csn_sel & OSPI_CTL_CSN1EN);
}

/*!
    \brief      enable OSPI double csn mode in memmap mode
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_double_csn_enable(void)
{
    OSPI_CTL |= (uint32_t)OSPI_CTL_DCSNEN;
}

/*!
    \brief      disable OSPI double csn mode in memmap mode
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_double_csn_disable(void)
{
    OSPI_CTL &= (uint32_t)(~OSPI_CTL_DCSNEN);
}

/*!
    \brief      configure status polling mode (API_ID(0x000AU)
    \param[in]  stop: OSPI automatic stop
                only one parameter can be selected which is shown as below:
      \arg        OSPI_AUTOMATIC_STOP_ABORT: status polling mode stop in abort or disable OSPI
      \arg        OSPI_AUTOMATIC_STOP_MATCH: status polling mode stop in match
    \param[in]  mode: OSPI match mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_MATCH_MODE_AND: status polling match mode and
      \arg        OSPI_MATCH_MODE_OR: status polling match mode or
    \param[out] none
    \retval     none
*/
void ospi_status_polling_config(uint32_t stop, uint32_t mode)
{
    OSPI_CTL &= (uint32_t)(~(OSPI_CTL_SPS | OSPI_CTL_SPMOD));
    OSPI_CTL |= (uint32_t)((stop & OSPI_CTL_SPS) | (mode & OSPI_CTL_SPMOD));
}

/*!
    \brief      configure status mask (API_ID(0x000BU)
    \param[in]  mask: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_status_mask_config(uint32_t mask)
{
    OSPI_STATMK &= (uint32_t)(~OSPI_STATMK_MASK);
    OSPI_STATMK |= (uint32_t)(mask & OSPI_STATMK_MASK);
}

/*!
    \brief      configure status match (API_ID(0x000CU)
    \param[in]  match: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_status_match_config(uint32_t match)
{
    OSPI_STATMATCH &= (uint32_t)(~OSPI_STATMATCH_MATCH);
    OSPI_STATMATCH |= (uint32_t)(match & OSPI_STATMATCH_MATCH);
}

/*!
    \brief      configure interval cycle (API_ID(0x000DU)
    \param[in]  interval: between 0 and 0xFFFF
    \param[out] none
    \retval     none
*/
void ospi_interval_cycle_config(uint16_t interval)
{
    OSPI_INTERVAL &= (uint32_t)(~OSPI_INTERVAL_INTERVAL);
    OSPI_INTERVAL |= (uint32_t)(interval & OSPI_INTERVAL_INTERVAL);
}


/*!
    \brief      configure timeout period (API_ID(0x000EU)
    \param[in]  timeout: between 0 and 0xFFFF
    \param[out] none
    \retval     none
*/
void ospi_timeout_cycle_config(uint16_t timeout)
{
    OSPI_LPOUT &= (uint32_t)(~OSPI_LPOUT_TIMEOUT);
    OSPI_LPOUT |= (uint32_t)(timeout & OSPI_LPOUT_TIMEOUT);
}

/*!
    \brief      enable OSPI timeout counter (API_ID(0x000FU)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_timeout_enable(void)
{
    OSPI_CTL |= (uint32_t)OSPI_CTL_TMOUTEN;
}

/*!
    \brief      disable OSPI timeout counter (API_ID(0x0010U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_timeout_disable(void)
{
    OSPI_CTL &= (uint32_t)(~OSPI_CTL_TMOUTEN);
}

/*!
    \brief      configure OSPI FIFO threshold level (API_ID(0x0013U)
    \param[in]  ftl: FIFO threshold level
                only one parameter can be selected which is shown as below:
      \arg        OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
    \param[out] none
    \retval     none
*/
void ospi_fifo_level_config(uint32_t ftl)
{
    OSPI_CTL &= (uint32_t)(~OSPI_CTL_FTL);
    OSPI_CTL |= (uint32_t)(ftl & OSPI_CTL_FTL);
}

/*!
    \brief      enable clock free running when OSPI is free (API_ID(0x0014U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_free_clk_run_enable(void)
{
    OSPI_DCFG0 |= (uint32_t)OSPI_DCFG0_FRCK;
}

/*!
    \brief      disable clock free running when OSPI is free (API_ID(0x0015U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_free_clk_run_disable(void)
{
    OSPI_DCFG0 &= (uint32_t)(~OSPI_DCFG0_FRCK);
}

/*!
    \brief      configure chip select high cycle (API_ID(0x0016U)
    \param[in]  cshc: OSPI chip select high cycle
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CS_HIGH_TIME_x_CYCLE (x = 1, 2, ..., 63, 64)
    \param[out] none
    \retval     none
*/
void ospi_chip_select_high_cycle_config(uint32_t cshc)
{
    OSPI_DCFG0 &= (uint32_t)(~OSPI_DCFG0_CSHC);
    OSPI_DCFG0 |= (uint32_t)(cshc & OSPI_DCFG0_CSHC);
}

/*!
    \brief      configure OSPI prescaler (API_ID(0x0017U)
    \param[in]  psc: between 0 and 0xFF
    \param[out] none
    \retval     none
*/
void ospi_prescaler_config(uint32_t psc)
{
    OSPI_DCFG1 &= (uint32_t)(~OSPI_DCFG1_PSC);
    OSPI_DCFG1 |= (uint32_t)(psc & OSPI_DCFG1_PSC);
}


/*!
    \brief      configure cs boundary
    \param[in]  csbnd: CS boundary, between 0 and 31
    \param[out] none
    \retval     none
*/
void ospi_cs_boundary_config(uint32_t csbnd)
{
    OSPI_DCFG2 &= (uint32_t)(~OSPI_DCFG2_CSBND);
    OSPI_DCFG2 |= (uint32_t)((csbnd << 16) & OSPI_DCFG2_CSBND);
}

/*!
    \brief      configure refresh rate (API_ID(0x0018U)
    \param[in]  refrate: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_refresh_config(uint32_t refrate)
{
    OSPI_DCFG3 &= (uint32_t)(~OSPI_DCFG3_REFRATE);
    OSPI_DCFG3 |= (uint32_t)(refrate & OSPI_DCFG3_REFRATE);
}

/*!
    \brief      enable OSPI DQS mode (API_ID(0x0019U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[out] none
    \retval     none
*/
void ospi_dqs_mode_enable(ospi_csn_enum csn)
{
    if(OSPI_CSN0 == csn) {
        OSPI_TCFG0 |= (uint32_t)OSPI_TCFG_DQSEN;
    } else {
        OSPI_TCFG1 |= (uint32_t)OSPI_TCFG_DQSEN;
    }
}

/*!
    \brief      disable OSPI DQS mode (API_ID(0x001AU)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[out] none
    \retval     none
*/
void ospi_dqs_mode_disable(ospi_csn_enum csn)
{
    if(OSPI_CSN0 == csn) {
        OSPI_TCFG0 &= (uint32_t)(~OSPI_TCFG_DQSEN);
    } else {
        OSPI_TCFG1 &= (uint32_t)(~OSPI_TCFG_DQSEN);
    }
}

/*!
    \brief      send instruction only once mode (API_ID(0x001BU)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  sioo: OSPI sioo mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_SIOO_INST_EVERY_CMD: OSPI send instruction on every commmand sequence
      \arg        OSPI_SIOO_INST_ONLY_FIRST_CMD: OSPI send instruction only for the first sequence
    \param[out] none
    \retval     none
*/
void ospi_send_instruction_mode_config(ospi_csn_enum csn, uint32_t sioo)
{
    if(OSPI_CSN0 == csn) {
        OSPI_TCFG0 &= (uint32_t)(~OSPI_TCFG_SIOO);
        OSPI_TCFG0 |= (uint32_t)(sioo & OSPI_TCFG_SIOO);
    } else {
        OSPI_TCFG1 &= (uint32_t)(~OSPI_TCFG_SIOO);
        OSPI_TCFG1 |= (uint32_t)(sioo & OSPI_TCFG_SIOO);
    }
}

/*!
    \brief      configure dummy cycles number (API_ID(0x001CU)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  dumyc: between 0 and 0x1F
    \param[out] none
    \retval     none
*/
void ospi_dummy_cycles_config(ospi_csn_enum csn, uint32_t dumyc)
{
    if(OSPI_CSN0 == csn) {
        OSPI_TIMCFG0 &= (uint32_t)(~OSPI_TIMCFG_DUMYC);
        OSPI_TIMCFG0 |= (uint32_t)(dumyc & OSPI_TIMCFG_DUMYC);
    } else {
        OSPI_TIMCFG1 &= (uint32_t)(~OSPI_TIMCFG_DUMYC);
        OSPI_TIMCFG1 |= (uint32_t)(dumyc & OSPI_TIMCFG_DUMYC);
    }
}

/*!
    \brief      delay hold 1/4 cycle (API_ID(0x001DU)
    \param[in]  dehqc: OSPI delay hold quarter cycle
                only one parameter can be selected which is shown as below:
      \arg        OSPI_DELAY_HOLD_NONE: OSPI no delay hold cycle
      \arg        OSPI_DELAY_HOLD_QUARTER_CYCLE: OSPI delay hold 1/4 cycle
    \param[out] none
    \retval     none
*/
void ospi_delay_hold_cycle_config(uint32_t dehqc)
{
    OSPI_TIMCFG0 &= (uint32_t)(~OSPI_TIMCFG0_DEHQC);
    OSPI_TIMCFG0 |= (uint32_t)(dehqc & OSPI_TIMCFG0_DEHQC);
}

/*!
    \brief      configure sample shift (API_ID(0x001EU)
    \param[in]  ssample: OSPI sample shift
                only one parameter can be selected which is shown as below:
      \arg        OSPI_SAMPLE_SHIFTING_NONE: OSPI no sample shift
      \arg        OSPI_SAMPLE_SHIFTING_HALF_CYCLE: OSPI have 1/2 cycle sample shift
    \param[out] none
    \retval     none
*/
void ospi_sample_shift_config(uint32_t ssample)
{
    OSPI_TIMCFG0 &= (uint32_t)(~OSPI_TIMCFG0_SSAMPLE);
    OSPI_TIMCFG0 |= (uint32_t)(ssample & OSPI_TIMCFG0_SSAMPLE);
}

/*!
    \brief      configure sample shift (API_ID(0x001FU)
    \param[in]  sample_shift2: OSPI sample shift2, support use with
                only one parameter can be selected which are shown as below:
      \arg        OSPI_SHIFTING_NONE: no shift when sample data
      \arg        OSPI_SHIFTING_1_CYCLE: 1 SCK cycle shift
      \arg        OSPI_SHIFTING_2_CYCLE: 2 SCK cycle shift
      \arg        OSPI_SHIFTING_3_CYCLE: 3 SCK cycle shift
      \arg        OSPI_SHIFTING_4_CYCLE: 4 SCK cycle shift
      \arg        OSPI_SHIFTING_5_CYCLE: 5 SCK cycle shift
      \arg        OSPI_SHIFTING_6_CYCLE: 6 SCK cycle shift
      \arg        OSPI_SHIFTING_7_CYCLE: 7 SCK cycle shift
    \param[out] none
    \retval     none
*/
void ospi_sample_shift2_config(uint32_t sample_shift2)
{
    OSPI_DCFG0 &= (uint32_t)(~OSPI_DCFG0_RXSFT);
    OSPI_DCFG0 |= (uint32_t)(sample_shift2 & OSPI_DCFG0_RXSFT);
}

/*!
    \brief      enable OSPI receive delay block (API_ID(0x0020U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_receive_delay_block_enable(void)
{
    OSPI_DCFG0 |= (uint32_t)OSPI_DCFG0_RSCKDEN;
}

/*!
    \brief      disable OSPI receive delay block (API_ID(0x0021U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_receive_delay_block_disable(void)
{
    OSPI_DCFG0 &= (uint32_t)(~OSPI_DCFG0_RSCKDEN);
}

/*!
    \brief      enable OSPI CSN add 1/2 cycle mode (API_ID(0x0022U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_csn_add_enable(void)
{
    OSPI_DCFG1 |= (uint32_t)OSPI_DCFG1_CSNADD;
}

/*!
    \brief      disable OSPI CSN add 1/2 cycle mode (API_ID(0x0023U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_csn_add_disable(void)
{
    OSPI_DCFG1 &= (uint32_t)(~OSPI_DCFG1_CSNADD);
}

/*!
    \brief      enable OSPI DQS rck add 1 cycle mode (API_ID(0x0024U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_dqs_rck_add_enable(void)
{
    OSPI_DCFG0 |= (uint32_t)OSPI_DCFG0_RCKADD;
}

/*!
    \brief      disable OSPI DQS rck add 1 cycle mode (API_ID(0x0025U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_dqs_rck_add_disable(void)
{
    OSPI_DCFG0 &= (uint32_t)(~OSPI_DCFG0_RCKADD);
}

/*!
    \brief      enable OSPI DQS output mode (API_ID(0x0026U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_dqs_output_enable(void)
{
    OSPI_CTL |= (uint32_t)OSPI_CTL_DQSOEN;
}

/*!
    \brief      disable OSPI DQS output mode (API_ID(0x0027U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_dqs_output_disable(void)
{
    OSPI_CTL &= (uint32_t)(~OSPI_CTL_DQSOEN);
}

/*!
    \brief      OSPI DQS output delay chain (API_ID(0x0028U)
    \param[in]  delay: between 1 and 16
    \param[out] none
    \retval     none
*/
void ospi_dqs_output_delay_chain_config(uint32_t delay)
{
    OSPI_DCFG1 &= (uint32_t)(~OSPI_DCFG1_DQSODV);
    OSPI_DCFG1 |= (uint32_t)(((delay - 1U) << 28U) & OSPI_DCFG1_DQSODV);
}

/*!
    \brief      enable OSPI DQS output delay chain (API_ID(0x0029U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_dqs_output_delay_chain_enable(void)
{
    OSPI_DCFG1 |= (uint32_t)OSPI_DCFG1_DQSODVEN;
}

/*!
    \brief      disable OSPI DQS output delay chain (API_ID(0x002AU)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_dqs_output_delay_chain_disable(void)
{
    OSPI_DCFG1 &= (uint32_t)(~OSPI_DCFG1_DQSODVEN);
}

/*!
    \brief      OSPI transmit clock delay chain (API_ID(0x002BU)
    \param[in]  delay: between 1 and 16
    \param[out] none
    \retval     none
*/
void ospi_tck_delay_chain_config(uint32_t delay)
{
    OSPI_DCFG1 &= (uint32_t)(~OSPI_DCFG1_TCKDV);
    OSPI_DCFG1 |= (uint32_t)(((delay - 1U) << 12U) & OSPI_DCFG1_TCKDV);
}

/*!
    \brief      enable OSPI transmit clock delay chain (API_ID(0x002CU)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_tck_delay_chain_enable(void)
{
    OSPI_DCFG1 |= (uint32_t)OSPI_DCFG1_TCKDVEN;
}

/*!
    \brief      disable OSPI transmit clock delay chain (API_ID(0x002DU)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_tck_delay_chain_disable(void)
{
    OSPI_DCFG1 &= (uint32_t)(~OSPI_DCFG1_TCKDVEN);
}

/*!
    \brief      OSPI receive clock delay chain (API_ID(0x002EU)
    \param[in]  delay: between 1 and 16
    \param[out] none
    \retval     none
*/
void ospi_rck_delay_chain_config(uint32_t delay)
{
    OSPI_CTL &= (uint32_t)(~OSPI_CTL_RCKDV);
    OSPI_CTL |= (uint32_t)(((delay - 1U) << 24U) & OSPI_CTL_RCKDV);
}

/*!
    \brief      configure data length (API_ID(0x0031U)
    \param[in]  dtlen: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_data_length_config(uint32_t dtlen)
{
    OSPI_DTLEN &= (uint32_t)(~OSPI_DTLEN_DTLEN);
    OSPI_DTLEN |= (uint32_t)(dtlen & OSPI_DTLEN_DTLEN);
}

/*!
    \brief      configure instruction mode (API_ID(0x0032U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  imod: OSPI instruction mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INSTRUCTION_NONE: no instruction mode
      \arg        OSPI_INSTRUCTION_1_LINE: instruction mode on a single line
      \arg        OSPI_INSTRUCTION_2_LINES: instruction mode on two lines
      \arg        OSPI_INSTRUCTION_4_LINES: instruction mode on four lines
      \arg        OSPI_INSTRUCTION_8_LINES: instruction mode on eight lines
    \param[in]  insdtr: OSPI instruction double transfer rate
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INSDTR_MODE_DISABLE: instruction double transfer rate mode disable
      \arg        OSPI_INSDTR_MODE_ENABLE: instruction double transfer rate mode enable
    \param[in]  inssz: OSPI instruction size
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INSTRUCTION_8_BITS: instruction size on 8-bit address
      \arg        OSPI_INSTRUCTION_16_BITS: instruction size on 16-bit address
      \arg        OSPI_INSTRUCTION_24_BITS: instruction size on 24-bit address
      \arg        OSPI_INSTRUCTION_32_BITS: instruction size on 32-bit address
    \param[in]  instruction: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_instruction_config(ospi_csn_enum csn, uint32_t imod, uint32_t insdtr, uint32_t inssz, uint32_t instruction)
{
    if(OSPI_CSN0 == csn) {
        OSPI_TCFG0 &= (uint32_t)~(OSPI_TCFG_IMOD | OSPI_TCFG_INSSZ | OSPI_TCFG_INSDTR);
        OSPI_TCFG0 |= (uint32_t)((imod & OSPI_TCFG_IMOD) | (inssz & OSPI_TCFG_INSSZ) | (insdtr & OSPI_TCFG_INSDTR));
        OSPI_INS0 &= (uint32_t)(~OSPI_INS_INSTRUCTION);
        OSPI_INS0 |= (uint32_t)(instruction & OSPI_INS_INSTRUCTION);
    } else {
        OSPI_TCFG1 &= (uint32_t)~(OSPI_TCFG_IMOD | OSPI_TCFG_INSSZ | OSPI_TCFG_INSDTR);
        OSPI_TCFG1 |= (uint32_t)((imod & OSPI_TCFG_IMOD) | (inssz & OSPI_TCFG_INSSZ) | (insdtr & OSPI_TCFG_INSDTR));
        OSPI_INS1 &= (uint32_t)(~OSPI_INS_INSTRUCTION);
        OSPI_INS1 |= (uint32_t)(instruction & OSPI_INS_INSTRUCTION);
    }
}

/*!
    \brief      configure address mode (API_ID(0x0033U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  addrmod: OSPI address mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ADDRESS_NONE: no address mode
      \arg        OSPI_ADDRESS_1_LINE: address mode on a single line
      \arg        OSPI_ADDRESS_2_LINES: address mode on two lines
      \arg        OSPI_ADDRESS_4_LINES: address mode on four lines
      \arg        OSPI_ADDRESS_8_LINES: address mode on eight lines
    \param[in]  addrdtr: OSPI address double transfer rate
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ADDRDTR_MODE_DISABLE: address double transfer rate mode disable
      \arg        OSPI_ADDRDTR_MODE_ENABLE: address double transfer rate mode enable
    \param[in]  addrsz: OSPI address size
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ADDRESS_8_BITS: address size on 8-bit address
      \arg        OSPI_ADDRESS_16_BITS: address size on 16-bit address
      \arg        OSPI_ADDRESS_24_BITS: address size on 24-bit address
      \arg        OSPI_ADDRESS_32_BITS: address size on 32-bit address
    \param[in]  addr: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_address_config(ospi_csn_enum csn, uint32_t addrmod, uint32_t addrdtr, uint32_t addrsz, uint32_t addr)
{
    if(OSPI_CSN0 == csn) {
        OSPI_TCFG0 &= (uint32_t)~(OSPI_TCFG_ADDRMOD | OSPI_TCFG_ADDRSZ | OSPI_TCFG_ADDRDTR);
        OSPI_TCFG0 |= (uint32_t)((addrmod & OSPI_TCFG_ADDRMOD) | (addrsz & OSPI_TCFG_ADDRSZ) | (addrdtr & OSPI_TCFG_ADDRDTR));
    } else {
        OSPI_TCFG1 &= (uint32_t)~(OSPI_TCFG_ADDRMOD | OSPI_TCFG_ADDRSZ | OSPI_TCFG_ADDRDTR);
        OSPI_TCFG1 |= (uint32_t)((addrmod & OSPI_TCFG_ADDRMOD) | (addrsz & OSPI_TCFG_ADDRSZ) | (addrdtr & OSPI_TCFG_ADDRDTR));

    }

    OSPI_ADDR &= (uint32_t)(~OSPI_ADDR_ADDR);
    OSPI_ADDR |= (uint32_t)(addr & OSPI_ADDR_ADDR);
}

/*!
    \brief      configure alternate bytes mode (API_ID(0x0034U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  atlemod: OSPI alternate bytes mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ALTERNATE_BYTES_NONE: no alternate bytes mode
      \arg        OSPI_ALTERNATE_BYTES_1_LINE: alternate mode on a single line
      \arg        OSPI_ALTERNATE_BYTES_2_LINES: alternate bytes mode on two lines
      \arg        OSPI_ALTERNATE_BYTES_4_LINES: alternate bytes mode on four lines
      \arg        OSPI_ALTERNATE_BYTES_8_LINES: alternate bytes mode on eight lines
    \param[in]  abdtr: OSPI alternate bytes double transfer rate
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ABDTR_MODE_DISABLE: alternate bytes double transfer rate mode disable
      \arg        OSPI_ABDTR_MODE_ENABLE: alternate bytes double transfer rate mode enable
    \param[in]  altesz: OSPI alternate bytes size
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ALTERNATE_BYTES_8_BITS: alternate bytes size on 8-bit address
      \arg        OSPI_ALTERNATE_BYTES_16_BITS: alternate bytes size on 16-bit address
      \arg        OSPI_ALTERNATE_BYTES_24_BITS: alternate bytes size on 24-bit address
      \arg        OSPI_ALTERNATE_BYTES_32_BITS: alternate bytes size on 32-bit address
    \param[in]  alte: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_alternate_bytes_config(ospi_csn_enum csn, uint32_t atlemod, uint32_t abdtr, uint32_t altesz, uint32_t alte)
{
    if(OSPI_CSN0 == csn) {
        OSPI_TCFG0 &= (uint32_t)~(OSPI_TCFG_ALTEMOD | OSPI_TCFG_ALTESZ | OSPI_TCFG_ABDTR);
        OSPI_TCFG0 |= (uint32_t)((atlemod & OSPI_TCFG_ALTEMOD) | (altesz & OSPI_TCFG_ALTESZ) | (abdtr & OSPI_TCFG_ABDTR));
        OSPI_ALTE0 &= (uint32_t)(~OSPI_ALTE_ALTE);
        OSPI_ALTE0 |= (uint32_t)(alte & OSPI_ALTE_ALTE);
    } else {
        OSPI_TCFG1 &= (uint32_t)~(OSPI_TCFG_ALTEMOD | OSPI_TCFG_ALTESZ | OSPI_TCFG_ABDTR);
        OSPI_TCFG1 |= (uint32_t)((atlemod & OSPI_TCFG_ALTEMOD) | (altesz & OSPI_TCFG_ALTESZ) | (abdtr & OSPI_TCFG_ABDTR));
        OSPI_ALTE1 &= (uint32_t)(~OSPI_ALTE_ALTE);
        OSPI_ALTE1 |= (uint32_t)(alte & OSPI_ALTE_ALTE);
    }
}

/*!
    \brief      configure data mode (API_ID(0x0035U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  datamod: OSPI data mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_DATA_NONE: no data mode
      \arg        OSPI_DATA_1_LINE: data mode on a single line
      \arg        OSPI_DATA_2_LINES: data mode on two lines
      \arg        OSPI_DATA_4_LINES: data mode on four lines
      \arg        OSPI_DATA_8_LINES: data mode on eight lines
    \param[in]  dadtr: OSPI data double transfer rate
                only one parameter can be selected which is shown as below:
      \arg        OSPI_DADTR_MODE_DISABLE: data double transfer rate mode disable
      \arg        OSPI_DADTR_MODE_ENABLE: data double transfer rate mode enable
    \param[out] none
    \retval     none
*/
void ospi_data_config(ospi_csn_enum csn, uint32_t datamod, uint32_t dadtr)
{
    if(OSPI_CSN0 == csn) {
        OSPI_TCFG0 &= (uint32_t)~(OSPI_TCFG_DATAMOD | OSPI_TCFG_DADTR);
        OSPI_TCFG0 |= (uint32_t)((datamod & OSPI_TCFG_DATAMOD) | (dadtr & OSPI_TCFG_DADTR));
    } else {
        OSPI_TCFG1 &= (uint32_t)~(OSPI_TCFG_DATAMOD | OSPI_TCFG_DADTR);
        OSPI_TCFG1 |= (uint32_t)((datamod & OSPI_TCFG_DATAMOD) | (dadtr & OSPI_TCFG_DADTR));
    }
}

/*!
    \brief      OSPI transmit data (API_ID(0x0036U)
    \param[in]  data: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_data_transmit(uint32_t data)
{
    OSPI_DATA = (uint32_t)data;
}

/*!
    \brief      OSPI receive data (API_ID(0x0037U)
    \param[in]  none
    \param[out] none
    \retval     between 0 and 0xFFFFFFFF
*/
uint32_t ospi_data_receive(void)
{
    return ((uint32_t)OSPI_DATA);
}

/*!
    \brief      enable OSPI DMA (API_ID(0x0038U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_dma_enable(void)
{
    OSPI_CTL |= (uint32_t)OSPI_CTL_DMAEN;
}

/*!
    \brief      disable OSPI DMA (API_ID(0x0039U)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_dma_disable(void)
{
    OSPI_CTL &= (uint32_t)(~OSPI_CTL_DMAEN);
}

/*!
    \brief      abort the current transmission (API_ID(0x003AU)
    \param[in]  none
    \param[out] none
    \retval     none
    \note       This function contains scenarios leading to an infinite loop.
                Modify according to the user's actual usage scenarios.
*/
void ospi_transmission_abort(void)
{
    /* check if the MDMA is enabled */
    if(RESET != (OSPI_CTL & OSPI_CTL_DMAEN)) {
        /* disable the MDMA transfer on the OSPI side */
        OSPI_CTL &= ~OSPI_CTL_DMAEN;
    }

    if(RESET != (OSPI_STAT & OSPI_FLAG_BUSY)) {
        /* perform an abort of the OSPI */
        OSPI_CTL |= OSPI_CTL_ABORT;

        /* wait until the transfer complete flag is set to go back in idle state */
        while(RESET == (OSPI_STAT & OSPI_FLAG_TC)) {
        }

        /* clear transfer complete flag */
        OSPI_STATC = OSPI_STATC_TCC;

        /* wait until the busy flag is reset to go back in idle state */
        while(RESET != (OSPI_STAT & OSPI_FLAG_BUSY)) {
        }
    }
}

/*!
    \brief      abort the current transmission (API_ID(0x003BU)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_interrupt_transmission_abort(void)
{
    /* disable all interrupts */
    OSPI_CTL &= ~(OSPI_CTL_TERRIE | OSPI_CTL_TCIE | OSPI_CTL_FTIE | OSPI_CTL_SMIE | OSPI_CTL_TMOUTIE);

    /* check if the DMA is enabled */
    if(RESET != (OSPI_CTL & OSPI_CTL_DMAEN)) {
        /* disable the DMA transfer on the OctoSPI side */
        OSPI_CTL &= ~OSPI_CTL_DMAEN;
    } else {
        if(RESET != (OSPI_STAT & OSPI_FLAG_BUSY)) {
            /* clear transfer complete flag */
            OSPI_STATC = OSPI_STATC_TCC;

            /* enable the transfer complete interrupts */
            OSPI_CTL |= OSPI_CTL_TCIE;

            /* perform an abort of the OctoSPI */
            OSPI_CTL |= OSPI_CTL_ABORT;
        }
    }
}

/*!
    \brief      configure wrap instruction mode (API_ID(0x003CU)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  imod: OSPI instruction mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INSTRUCTION_NONE: no instruction mode
      \arg        OSPI_INSTRUCTION_1_LINE: instruction mode on a single line
      \arg        OSPI_INSTRUCTION_2_LINES: instruction mode on two lines
      \arg        OSPI_INSTRUCTION_4_LINES: instruction mode on four lines
      \arg        OSPI_INSTRUCTION_8_LINES: instruction mode on eight lines
    \param[in]  insdtr: OSPI instruction double transfer rate
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INSDTR_MODE_DISABLE: instruction double transfer rate mode disable
      \arg        OSPI_INSDTR_MODE_ENABLE: instruction double transfer rate mode enable
    \param[in]  inssz: OSPI instruction size
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INSTRUCTION_8_BITS: instruction size on 8-bit address
      \arg        OSPI_INSTRUCTION_16_BITS: instruction size on 16-bit address
      \arg        OSPI_INSTRUCTION_24_BITS: instruction size on 24-bit address
      \arg        OSPI_INSTRUCTION_32_BITS: instruction size on 32-bit address
    \param[in]  instruction: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_wrap_instruction_config(ospi_csn_enum csn, uint32_t imod, uint32_t insdtr, uint32_t inssz, uint32_t instruction)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WPTCFG0 &= (uint32_t)~(OSPI_WPTCFG_IMOD | OSPI_WPTCFG_INSSZ | OSPI_WPTCFG_INSDTR);
        OSPI_WPTCFG0 |= (uint32_t)((imod & OSPI_WPTCFG_IMOD) | (inssz & OSPI_WPTCFG_INSSZ) | (insdtr & OSPI_WPTCFG_INSDTR));
        OSPI_WPINS0 &= (uint32_t)(~OSPI_INS_INSTRUCTION);
        OSPI_WPINS0 |= (uint32_t)(instruction & OSPI_INS_INSTRUCTION);
    } else {
        OSPI_WPTCFG1 &= (uint32_t)~(OSPI_WPTCFG_IMOD | OSPI_WPTCFG_INSSZ | OSPI_WPTCFG_INSDTR);
        OSPI_WPTCFG1 |= (uint32_t)((imod & OSPI_WPTCFG_IMOD) | (inssz & OSPI_WPTCFG_INSSZ) | (insdtr & OSPI_WPTCFG_INSDTR));
        OSPI_WPINS1 &= (uint32_t)(~OSPI_INS_INSTRUCTION);
        OSPI_WPINS1 |= (uint32_t)(instruction & OSPI_INS_INSTRUCTION);
    }
}

/*!
    \brief      configure wrap address mode (API_ID(0x003DU)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  addrmod: OSPI address mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ADDRESS_NONE: no address mode
      \arg        OSPI_ADDRESS_1_LINE: address mode on a single line
      \arg        OSPI_ADDRESS_2_LINES: address mode on two lines
      \arg        OSPI_ADDRESS_4_LINES: address mode on four lines
      \arg        OSPI_ADDRESS_8_LINES: address mode on eight lines
    \param[in]  addrdtr: OSPI address double transfer rate
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ADDRDTR_MODE_DISABLE: address double transfer rate mode disable
      \arg        OSPI_ADDRDTR_MODE_ENABLE: address double transfer rate mode enable
    \param[in]  addrsz: OSPI address size
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ADDRESS_8_BITS: address size on 8-bit address
      \arg        OSPI_ADDRESS_16_BITS: address size on 16-bit address
      \arg        OSPI_ADDRESS_24_BITS: address size on 24-bit address
      \arg        OSPI_ADDRESS_32_BITS: address size on 32-bit address
    \param[in]  addr: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_wrap_address_config(ospi_csn_enum csn, uint32_t addrmod, uint32_t addrdtr, uint32_t addrsz, uint32_t addr)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WPTCFG0 &= (uint32_t)~(OSPI_WPTCFG_ADDRMOD | OSPI_WPTCFG_ADDRSZ | OSPI_WPTCFG_ADDRDTR);
        OSPI_WPTCFG0 |= (uint32_t)((addrmod & OSPI_WPTCFG_ADDRMOD) | (addrsz & OSPI_WPTCFG_ADDRSZ) | (addrdtr & OSPI_WPTCFG_ADDRDTR));
    } else {
        OSPI_WPTCFG1 &= (uint32_t)~(OSPI_WPTCFG_ADDRMOD | OSPI_WPTCFG_ADDRSZ | OSPI_WPTCFG_ADDRDTR);
        OSPI_WPTCFG1 |= (uint32_t)((addrmod & OSPI_WPTCFG_ADDRMOD) | (addrsz & OSPI_WPTCFG_ADDRSZ) | (addrdtr & OSPI_WPTCFG_ADDRDTR));
    }

    OSPI_ADDR &= (uint32_t)(~OSPI_ADDR_ADDR);
    OSPI_ADDR |= (uint32_t)(addr & OSPI_ADDR_ADDR);
}

/*!
    \brief      configure wrap alternate bytes mode (API_ID(0x003EU)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  atlemod: OSPI alternate bytes mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ALTERNATE_BYTES_NONE: no alternate bytes mode
      \arg        OSPI_ALTERNATE_BYTES_1_LINE: alternate mode on a single line
      \arg        OSPI_ALTERNATE_BYTES_2_LINES: alternate bytes mode on two lines
      \arg        OSPI_ALTERNATE_BYTES_4_LINES: alternate bytes mode on four lines
      \arg        OSPI_ALTERNATE_BYTES_8_LINES: alternate bytes mode on eight lines
    \param[in]  abdtr: OSPI alternate bytes double transfer rate
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ABDTR_MODE_DISABLE: alternate bytes double transfer rate mode disable
      \arg        OSPI_ABDTR_MODE_ENABLE: alternate bytes double transfer rate mode enable
    \param[in]  altesz: OSPI alternate bytes size
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ALTERNATE_BYTES_8_BITS: alternate bytes size on 8-bit address
      \arg        OSPI_ALTERNATE_BYTES_16_BITS: alternate bytes size on 16-bit address
      \arg        OSPI_ALTERNATE_BYTES_24_BITS: alternate bytes size on 24-bit address
      \arg        OSPI_ALTERNATE_BYTES_32_BITS: alternate bytes size on 32-bit address
    \param[in]  alte: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_wrap_alternate_bytes_config(ospi_csn_enum csn, uint32_t atlemod, uint32_t abdtr, uint32_t altesz, uint32_t alte)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WPTCFG0 &= (uint32_t)~(OSPI_WPTCFG_ALTEMOD | OSPI_WPTCFG_ALTESZ | OSPI_WPTCFG_ABDTR);
        OSPI_WPTCFG0 |= (uint32_t)((atlemod & OSPI_WPTCFG_ALTEMOD) | (altesz & OSPI_WPTCFG_ALTESZ) | (abdtr & OSPI_WPTCFG_ABDTR));
        OSPI_WPALTE0 &= (uint32_t)(~OSPI_ALTE_ALTE);
        OSPI_WPALTE0 |= (uint32_t)(alte & OSPI_ALTE_ALTE);
    } else {
        OSPI_WPTCFG1 &= (uint32_t)~(OSPI_WPTCFG_ALTEMOD | OSPI_WPTCFG_ALTESZ | OSPI_WPTCFG_ABDTR);
        OSPI_WPTCFG1 |= (uint32_t)((atlemod & OSPI_WPTCFG_ALTEMOD) | (altesz & OSPI_WPTCFG_ALTESZ) | (abdtr & OSPI_WPTCFG_ABDTR));
        OSPI_WPALTE1 &= (uint32_t)(~OSPI_ALTE_ALTE);
        OSPI_WPALTE1 |= (uint32_t)(alte & OSPI_ALTE_ALTE);
    }
}

/*!
    \brief      configure wrap data mode (API_ID(0x003FU)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  datamod: OSPI data mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_DATA_NONE: no data mode
      \arg        OSPI_DATA_1_LINE: data mode on a single line
      \arg        OSPI_DATA_2_LINES: data mode on two lines
      \arg        OSPI_DATA_4_LINES: data mode on four lines
      \arg        OSPI_DATA_8_LINES: data mode on eight lines
    \param[in]  dadtr: OSPI data double transfer rate
                only one parameter can be selected which is shown as below:
      \arg        OSPI_DADTR_MODE_DISABLE: data double transfer rate mode disable
      \arg        OSPI_DADTR_MODE_ENABLE: data double transfer rate mode enable
    \param[out] none
    \retval     none
*/
void ospi_wrap_data_config(ospi_csn_enum csn, uint32_t datamod, uint32_t dadtr)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WPTCFG0 &= (uint32_t)~(OSPI_WPTCFG_DATAMOD | OSPI_WPTCFG_DADTR);
        OSPI_WPTCFG0 |= (uint32_t)((datamod & OSPI_WPTCFG_DATAMOD) | (dadtr & OSPI_WPTCFG_DADTR));
    } else {
        OSPI_WPTCFG1 &= (uint32_t)~(OSPI_WPTCFG_DATAMOD | OSPI_WPTCFG_DADTR);
        OSPI_WPTCFG1 |= (uint32_t)((datamod & OSPI_WPTCFG_DATAMOD) | (dadtr & OSPI_WPTCFG_DADTR));
    }
}

/*!
    \brief      enable OSPI wrap DQS mode (API_ID(0x0040U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[out] none
    \retval     none
*/
void ospi_wrap_dqs_enable(ospi_csn_enum csn)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WPTCFG0 |= (uint32_t)OSPI_WPTCFG_DQSEN;
    } else {
        OSPI_WPTCFG1 |= (uint32_t)OSPI_WPTCFG_DQSEN;
    }
}

/*!
    \brief      disable OSPI wrap DQS mode (API_ID(0x0041U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[out] none
    \retval     none
*/
void ospi_wrap_dqs_disable(ospi_csn_enum csn)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WPTCFG0 &= (uint32_t)(~OSPI_WPTCFG_DQSEN);
    } else {
        OSPI_WPTCFG1 &= (uint32_t)(~OSPI_WPTCFG_DQSEN);
    }
}

/*!
    \brief      configure wrap dummy cycles number (API_ID(0x0042U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  dumyc: number of dummy cycles
      \arg        OSPI_DUMYC_CYCLES_x (x = 0, 1, 2, ..., 30, 31)
    \param[out] none
    \retval     none
*/
void ospi_wrap_dummy_cycles_config(ospi_csn_enum csn, uint32_t dumyc)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WPTIMCFG0 &= (uint32_t)(~OSPI_WPTIMCFG_DUMYC);
        OSPI_WPTIMCFG0 |= (uint32_t)(dumyc & OSPI_WPTIMCFG_DUMYC);
    } else {
        OSPI_WPTIMCFG1 &= (uint32_t)(~OSPI_WPTIMCFG_DUMYC);
        OSPI_WPTIMCFG1 |= (uint32_t)(dumyc & OSPI_WPTIMCFG_DUMYC);
    }
}

/*!
    \brief      configure write instruction mode (API_ID(0x0043U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  imod: OSPI instruction mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INSTRUCTION_NONE: no instruction mode
      \arg        OSPI_INSTRUCTION_1_LINE: instruction mode on a single line
      \arg        OSPI_INSTRUCTION_2_LINES: instruction mode on two lines
      \arg        OSPI_INSTRUCTION_4_LINES: instruction mode on four lines
      \arg        OSPI_INSTRUCTION_8_LINES: instruction mode on eight lines
    \param[in]  insdtr: OSPI instruction double transfer rate
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INSDTR_MODE_DISABLE: instruction double transfer rate mode disable
      \arg        OSPI_INSDTR_MODE_ENABLE: instruction double transfer rate mode enable
    \param[in]  inssz: OSPI instruction size
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INSTRUCTION_8_BITS: instruction size on 8-bit address
      \arg        OSPI_INSTRUCTION_16_BITS: instruction size on 16-bit address
      \arg        OSPI_INSTRUCTION_24_BITS: instruction size on 24-bit address
      \arg        OSPI_INSTRUCTION_32_BITS: instruction size on 32-bit address
    \param[in]  instruction: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_write_instruction_config(ospi_csn_enum csn, uint32_t imod, uint32_t insdtr, uint32_t inssz, uint32_t instruction)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WTCFG0 &= (uint32_t)~(OSPI_WTCFG_IMOD | OSPI_WTCFG_INSSZ | OSPI_WTCFG_INSDTR);
        OSPI_WTCFG0 |= (uint32_t)((imod & OSPI_WTCFG_IMOD) | (inssz & OSPI_WTCFG_INSSZ) | (insdtr & OSPI_WTCFG_INSDTR));
        OSPI_WINS0 &= (uint32_t)(~OSPI_INS_INSTRUCTION);
        OSPI_WINS0 |= (uint32_t)(instruction & OSPI_INS_INSTRUCTION);
    } else {
        OSPI_WTCFG1 &= (uint32_t)~(OSPI_WTCFG_IMOD | OSPI_WTCFG_INSSZ | OSPI_WTCFG_INSDTR);
        OSPI_WTCFG1 |= (uint32_t)((imod & OSPI_WTCFG_IMOD) | (inssz & OSPI_WTCFG_INSSZ) | (insdtr & OSPI_WTCFG_INSDTR));
        OSPI_WINS1 &= (uint32_t)(~OSPI_INS_INSTRUCTION);
        OSPI_WINS1 |= (uint32_t)(instruction & OSPI_INS_INSTRUCTION);
    }
}

/*!
    \brief      configure write address mode (API_ID(0x0044U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  addrmod: OSPI address mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ADDRESS_NONE: no address mode
      \arg        OSPI_ADDRESS_1_LINE: address mode on a single line
      \arg        OSPI_ADDRESS_2_LINES: address mode on two lines
      \arg        OSPI_ADDRESS_4_LINES: address mode on four lines
      \arg        OSPI_ADDRESS_8_LINES: address mode on eight lines
    \param[in]  addrdtr: OSPI address double transfer rate
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ADDRDTR_MODE_DISABLE: address double transfer rate mode disable
      \arg        OSPI_ADDRDTR_MODE_ENABLE: address double transfer rate mode enable
    \param[in]  addrsz: OSPI address size
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ADDRESS_8_BITS: address size on 8-bit address
      \arg        OSPI_ADDRESS_16_BITS: address size on 16-bit address
      \arg        OSPI_ADDRESS_24_BITS: address size on 24-bit address
      \arg        OSPI_ADDRESS_32_BITS: address size on 32-bit address
    \param[in]  addr: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_write_address_config(ospi_csn_enum csn, uint32_t addrmod, uint32_t addrdtr, uint32_t addrsz, uint32_t addr)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WTCFG0 &= (uint32_t)~(OSPI_WTCFG_ADDRMOD | OSPI_WTCFG_ADDRSZ | OSPI_WTCFG_ADDRDTR);
        OSPI_WTCFG0 |= (uint32_t)((addrmod & OSPI_WTCFG_ADDRMOD) | (addrsz & OSPI_WTCFG_ADDRSZ) | (addrdtr & OSPI_WTCFG_ADDRDTR));
    } else {
        OSPI_WTCFG1 &= (uint32_t)~(OSPI_WTCFG_ADDRMOD | OSPI_WTCFG_ADDRSZ | OSPI_WTCFG_ADDRDTR);
        OSPI_WTCFG1 |= (uint32_t)((addrmod & OSPI_WTCFG_ADDRMOD) | (addrsz & OSPI_WTCFG_ADDRSZ) | (addrdtr & OSPI_WTCFG_ADDRDTR));
    }

    OSPI_ADDR &= (uint32_t)(~OSPI_ADDR_ADDR);
    OSPI_ADDR |= (uint32_t)(addr & OSPI_ADDR_ADDR);
}

/*!
    \brief      configure write alternate bytes mode (API_ID(0x0045U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  atlemod: OSPI alternate bytes mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ALTERNATE_BYTES_NONE: no alternate bytes mode
      \arg        OSPI_ALTERNATE_BYTES_1_LINE: alternate mode on a single line
      \arg        OSPI_ALTERNATE_BYTES_2_LINES: alternate bytes mode on two lines
      \arg        OSPI_ALTERNATE_BYTES_4_LINES: alternate bytes mode on four lines
      \arg        OSPI_ALTERNATE_BYTES_8_LINES: alternate bytes mode on eight lines
    \param[in]  abdtr: OSPI alternate bytes double transfer rate
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ABDTR_MODE_DISABLE: alternate bytes double transfer rate mode disable
      \arg        OSPI_ABDTR_MODE_ENABLE: alternate bytes double transfer rate mode enable
    \param[in]  altesz: OSPI alternate bytes size
                only one parameter can be selected which is shown as below:
      \arg        OSPI_ALTERNATE_BYTES_8_BITS: alternate bytes size on 8-bit address
      \arg        OSPI_ALTERNATE_BYTES_16_BITS: alternate bytes size on 16-bit address
      \arg        OSPI_ALTERNATE_BYTES_24_BITS: alternate bytes size on 24-bit address
      \arg        OSPI_ALTERNATE_BYTES_32_BITS: alternate bytes size on 32-bit address
    \param[in]  alte: between 0 and 0xFFFFFFFF
    \param[out] none
    \retval     none
*/
void ospi_write_alternate_bytes_config(ospi_csn_enum csn, uint32_t atlemod, uint32_t abdtr, uint32_t altesz, uint32_t alte)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WTCFG0 &= (uint32_t)~(OSPI_WTCFG_ALTEMOD | OSPI_WTCFG_ALTESZ | OSPI_WTCFG_ABDTR);
        OSPI_WTCFG0 |= (uint32_t)((atlemod & OSPI_WTCFG_ALTEMOD) | (altesz & OSPI_WTCFG_ALTESZ) | (abdtr & OSPI_WTCFG_ABDTR));
        OSPI_WALTE0 &= (uint32_t)(~OSPI_ALTE_ALTE);
        OSPI_WALTE0 |= (uint32_t)(alte & OSPI_ALTE_ALTE);
    } else {
        OSPI_WTCFG1 &= (uint32_t)~(OSPI_WTCFG_ALTEMOD | OSPI_WTCFG_ALTESZ | OSPI_WTCFG_ABDTR);
        OSPI_WTCFG1 |= (uint32_t)((atlemod & OSPI_WTCFG_ALTEMOD) | (altesz & OSPI_WTCFG_ALTESZ) | (abdtr & OSPI_WTCFG_ABDTR));
        OSPI_WALTE1 &= (uint32_t)(~OSPI_ALTE_ALTE);
        OSPI_WALTE1 |= (uint32_t)(alte & OSPI_ALTE_ALTE);
    }
}

/*!
    \brief      configure write data mode (API_ID(0x0046U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  datamod: OSPI data mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_DATA_NONE: no data mode
      \arg        OSPI_DATA_1_LINE: data mode on a single line
      \arg        OSPI_DATA_2_LINES: data mode on two lines
      \arg        OSPI_DATA_4_LINES: data mode on four lines
      \arg        OSPI_DATA_8_LINES: data mode on eight lines
    \param[in]  dadtr: OSPI data double transfer rate
                only one parameter can be selected which is shown as below:
      \arg        OSPI_DADTR_MODE_DISABLE: data double transfer rate mode disable
      \arg        OSPI_DADTR_MODE_ENABLE: data double transfer rate mode enable
    \param[out] none
    \retval     none
*/
void ospi_write_data_config(ospi_csn_enum csn, uint32_t datamod, uint32_t dadtr)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WTCFG0 &= (uint32_t)~(OSPI_WTCFG_DATAMOD | OSPI_WTCFG_DADTR);
        OSPI_WTCFG0 |= (uint32_t)((datamod & OSPI_WTCFG_DATAMOD) | (dadtr & OSPI_WTCFG_DADTR));
    } else {
        OSPI_WTCFG1 &= (uint32_t)~(OSPI_WTCFG_DATAMOD | OSPI_WTCFG_DADTR);
        OSPI_WTCFG1 |= (uint32_t)((datamod & OSPI_WTCFG_DATAMOD) | (dadtr & OSPI_WTCFG_DADTR));
    }
}

/*!
    \brief      enable OSPI write DQS mode (API_ID(0x0047U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[out] none
    \retval     none
*/
void ospi_write_dqs_enable(ospi_csn_enum csn)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WTCFG0 |= (uint32_t)OSPI_WTCFG_DQSEN;
    } else {
        OSPI_WTCFG1 |= (uint32_t)OSPI_WTCFG_DQSEN;
    }
}

/*!
    \brief      disable OSPI write DQS mode (API_ID(0x0048U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[out] none
    \retval     none
*/
void ospi_write_dqs_disable(ospi_csn_enum csn)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WTCFG0 &= (uint32_t)(~OSPI_WTCFG_DQSEN);
    } else {
        OSPI_WTCFG1 &= (uint32_t)(~OSPI_WTCFG_DQSEN);
    }
}

/*!
    \brief      configure write dummy cycles number (API_ID(0x0049U)
    \param[in]  csn: OSPI csn select
                only one parameter can be selected which is shown as below:
      \arg        OSPI_CSN0: select csn0
      \arg        OSPI_CSN1: select csn1
    \param[in]  dumyc: number of dummy cycles
      \arg        OSPI_DUMYC_CYCLES_x (x = 0, 1, 2, ..., 30, 31)
    \param[out] none
    \retval     none
*/
void ospi_write_dummy_cycles_config(ospi_csn_enum csn, uint32_t dumyc)
{
    if(OSPI_CSN0 == csn) {
        OSPI_WTIMCFG0 &= (uint32_t)(~OSPI_WTIMCFG_DUMYC);
        OSPI_WTIMCFG0 |= (uint32_t)(dumyc & OSPI_WTIMCFG_DUMYC);
    } else {
        OSPI_WTIMCFG1 &= (uint32_t)(~OSPI_WTIMCFG_DUMYC);
        OSPI_WTIMCFG1 |= (uint32_t)(dumyc & OSPI_WTIMCFG_DUMYC);
    }
}

/*!
    \brief      hyperbus latency mode (API_ID(0x004AU)
    \param[in]  lmod: OSPI latency mode
                only one parameter can be selected which is shown as below:
      \arg        OSPI_VAR_INIT_LATENCY: variable initial latency mode
      \arg        OSPI_FIXED_LATENCY: fixed latency mode
    \param[out] none
    \retval     none
*/
void ospi_latency_mode_config(uint32_t lmod)
{
    OSPI_HBLCFG &= (uint32_t)(~OSPI_HBLCFG_LMOD);
    OSPI_HBLCFG |= (uint32_t)(lmod & OSPI_HBLCFG_LMOD);
}

/*!
    \brief      enable write zero latency (API_ID(0x004BU)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_write_zero_latency_enable(void)
{
    OSPI_HBLCFG |= (uint32_t)OSPI_HBLCFG_WZLAT;
}

/*!
    \brief      disable write zero latency (API_ID(0x004CU)
    \param[in]  none
    \param[out] none
    \retval     none
*/
void ospi_write_zero_latency_disable(void)
{
    OSPI_HBLCFG &= (uint32_t)(~OSPI_HBLCFG_WZLAT);
}

/*!
    \brief      configure OSPI regular command parameter (API_ID(0x004DU)
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
      \arg        prescaler: between 0 and 255
      \arg        fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
      \arg        sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
      \arg        device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                               OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                               OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
      \arg        cs_hightime: OSPI_CS_HIGH_TIME_1_CYCLE, OSPI_CS_HIGH_TIME_2_CYCLE
                               OSPI_CS_HIGH_TIME_3_CYCLE, OSPI_CS_HIGH_TIME_4_CYCLE
                               OSPI_CS_HIGH_TIME_5_CYCLE, OSPI_CS_HIGH_TIME_6_CYCLE
                               OSPI_CS_HIGH_TIME_7_CYCLE, OSPI_CS_HIGH_TIME_8_CYCLE
      \arg        memory_type_select_csn0: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                                           OSPI_MACRONIX_RAM_MODE, OSPI_HYPERBUS_MEMORY_MODE, OSPI_HYPERBUS_REGISTER_MODE
      \arg        memory_type_select_csn1: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                                           OSPI_MACRONIX_RAM_MODE, OSPI_HYPERBUS_MEMORY_MODE, OSPI_HYPERBUS_REGISTER_MODE
                  free_clock_run: OSPI_CLOCK_FREE_RUN_DISABLE, OSPI_CLOCK_FREE_RUN_ENABLE
      \arg        delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
      \arg        sample_delay: OSPI_SAMPLE_DELAY_DISABLE, OSPI_SAMPLE_DELAY_ENABLE
      \arg        cs_boundary: between 0 and 31
      \arg        refrate: between 0 and 0xFFFFFFFF
      \arg        csn_select: OSPI_CSN0_OUTPUT, OSPI_CSN1_OUTPUT
    \param[in]  cmd_struct: structure that contains the command configuration information
                            and the member values are shown as below:
      \arg        operation_type: OSPI_OPTYPE_COMMON_CFG, OSPI_OPTYPE_READ_CFG
                                  OSPI_OPTYPE_WRITE_CFG, OSPI_OPTYPE_WRAP_CFG
      \arg        device_id: OSPI_DEVICE0_SELECT, OSPI_DEVICE1_SELECT
      \arg        instruction: between 0 and 0xFFFFFFFF
      \arg        ins_mode: OSPI_INSTRUCTION_NONE, OSPI_INSTRUCTION_1_LINE, OSPI_INSTRUCTION_2_LINES
                            OSPI_INSTRUCTION_4_LINES, OSPI_INSTRUCTION_8_LINES
      \arg        ins_size: OSPI_INSTRUCTION_8_BITS, OSPI_INSTRUCTION_16_BITS
                            OSPI_INSTRUCTION_24_BITS, OSPI_INSTRUCTION_32_BITS
      \arg        ins_dtr_mode: OSPI_INSDTR_MODE_DISABLE, OSPI_INSDTR_MODE_ENABLE
      \arg        address: between 0 and 0xFFFFFFFF
      \arg        addr_mode: OSPI_ADDRESS_NONE, OSPI_ADDRESS_1_LINE, OSPI_ADDRESS_2_LINES
                             OSPI_ADDRESS_4_LINES, OSPI_ADDRESS_8_LINES
      \arg        addr_size: OSPI_ADDRESS_8_BITS, OSPI_ADDRESS_16_BITS
                             OSPI_ADDRESS_24_BITS, OSPI_ADDRESS_32_BITS
      \arg        addr_dtr_mode: OSPI_ADDRDTR_MODE_DISABLE, OSPI_ADDRDTR_MODE_ENABLE
      \arg        alter_bytes: between 0 and 0xFFFFFFFF
      \arg        alter_bytes_mode: OSPI_ALTERNATE_BYTES_NONE, OSPI_ALTERNATE_BYTES_1_LINE
                                    OSPI_ALTERNATE_BYTES_2_LINES, OSPI_ALTERNATE_BYTES_4_LINES
                                    OSPI_ALTERNATE_BYTES_8_LINES
      \arg        alter_bytes_size: OSPI_ALTERNATE_BYTES_8_BITS, OSPI_ALTERNATE_BYTES_16_BITS
                                    OSPI_ALTERNATE_BYTES_24_BITS, OSPI_ALTERNATE_BYTES_32_BITS
      \arg        alter_bytes_dtr_mode: OSPI_ABDTR_MODE_DISABLE, OSPI_ABDTR_MODE_ENABLE
      \arg        data_mode: OSPI_DATA_NONE, OSPI_DATA_1_LINE, OSPI_DATA_2_LINES
                             OSPI_DATA_4_LINES, OSPI_DATA_8_LINES
      \arg        nbdata: between 1 and 0xFFFFFFFF
      \arg        data_dtr_mode: OSPI_DADTR_MODE_DISABLE, OSPI_DADTR_MODE_ENABLE
      \arg        dummy_cycles: OSPI_DUMYC_CYCLES_x (x = 0, 1, 2, ..., 30, 31)
      \arg        dqs_mode: OSPI_DQSEN_DISABLE, OSPI_DQSEN_ENABLE
      \arg        sioo_mode: OSPI_SIOO_INST_EVERY_CMD, OSPI_SIOO_INST_ONLY_FIRST_CMD
    \param[out] none
    \retval     none
    \note       This function contains scenarios leading to an infinite loop.
                Modify according to the user's actual usage scenarios.
*/
void ospi_command_config(ospi_parameter_struct *ospi_struct, ospi_regular_cmd_struct *cmd_struct)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(ospi_struct)) {
        fw_debug_report_err(OSPI_MODULE_ID, API_ID(0x004DU), ERR_PARAM_POINTER);
    } else if(NOT_VALID_POINTER(cmd_struct)) {
        fw_debug_report_err(OSPI_MODULE_ID, API_ID(0x004DU), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        if((ospi_struct->memory_type_select_csn0 != OSPI_HYPERBUS_MEMORY_MODE) || (ospi_struct->memory_type_select_csn1 != OSPI_HYPERBUS_MEMORY_MODE) ||
                ((cmd_struct->operation_type == OSPI_OPTYPE_WRITE_CFG) || (cmd_struct->operation_type == OSPI_OPTYPE_WRAP_CFG)) ||
                ((cmd_struct->operation_type == OSPI_OPTYPE_READ_CFG)  || (cmd_struct->operation_type == OSPI_OPTYPE_COMMON_CFG))) {
            /* wait till busy flag is reset */
            while(RESET != (OSPI_STAT & OSPI_FLAG_BUSY)) {
            }

            /* configure the registers */
            ospi_config(ospi_struct, cmd_struct);

            if(cmd_struct->data_mode == OSPI_DATA_NONE) {
                /* when there is no data phase, the transfer start as soon as the configuration is done
                so wait until TC flag is set to go back in idle state */
                while(RESET == (OSPI_STAT & OSPI_FLAG_TC)) {
                }

                OSPI_STATC = OSPI_STATC_TCC;
            }
        }
    }
}

/*!
    \brief      configure the hyperbus parameters (API_ID(0x004EU)
    \param[in]  hyperbus_cfg_struct: structure containing the hyperbus configuration
                                     and the member values are shown as below:
      \arg        rw_recovery_time: between 0 and 255
      \arg        access_time: between 0 and 255
      \arg        write_zero_latency: OSPI_WRITE_ZERO_LATENCY_DISABLE, OSPI_WRITE_ZERO_LATENCY_ENABLE
      \arg        latency_mode: OSPI_VAR_INIT_LATENCY, OSPI_FIXED_LATENCY
    \param[out] none
    \retval     none
    \note       This function contains scenarios leading to an infinite loop.
                Modify according to the user's actual usage scenarios.
*/
void ospi_hyperbus_config(ospi_hyperbus_cfg_struct *hyperbus_cfg_struct)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(hyperbus_cfg_struct)) {
        fw_debug_report_err(OSPI_MODULE_ID, API_ID(0x004EU), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        /* wait till busy flag is reset */
        while(RESET != (OSPI_STAT & OSPI_FLAG_BUSY)) {
        }

        /* configure hyperbus configuration latency register */
        OSPI_HBLCFG &= ~(OSPI_HBLCFG_RWRTM | OSPI_HBLCFG_ACCTM | OSPI_HBLCFG_WZLAT | OSPI_HBLCFG_LMOD);
        OSPI_HBLCFG |= OSPI_RWRTM(hyperbus_cfg_struct->rw_recovery_time) | OSPI_ACCTM(hyperbus_cfg_struct->access_time) |
                       hyperbus_cfg_struct->write_zero_latency | hyperbus_cfg_struct->latency_mode;
    }
}

/*!
    \brief      set the hyperbus command configuration (API_ID(0x004FU)
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
      \arg        prescaler: between 0 and 255
      \arg        fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
      \arg        sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
      \arg        device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                               OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                               OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
      \arg        cs_hightime: OSPI_CS_HIGH_TIME_1_CYCLE, OSPI_CS_HIGH_TIME_2_CYCLE
                               OSPI_CS_HIGH_TIME_3_CYCLE, OSPI_CS_HIGH_TIME_4_CYCLE
                               OSPI_CS_HIGH_TIME_5_CYCLE, OSPI_CS_HIGH_TIME_6_CYCLE
                               OSPI_CS_HIGH_TIME_7_CYCLE, OSPI_CS_HIGH_TIME_8_CYCLE
      \arg        memory_type_select_csn0: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                                           OSPI_MACRONIX_RAM_MODE, OSPI_HYPERBUS_MEMORY_MODE, OSPI_HYPERBUS_REGISTER_MODE
      \arg        memory_type_select_csn1: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                                           OSPI_MACRONIX_RAM_MODE, OSPI_HYPERBUS_MEMORY_MODE, OSPI_HYPERBUS_REGISTER_MODE
                  free_clock_run: OSPI_CLOCK_FREE_RUN_DISABLE, OSPI_CLOCK_FREE_RUN_ENABLE
      \arg        delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
      \arg        sample_delay: OSPI_SAMPLE_DELAY_DISABLE, OSPI_SAMPLE_DELAY_ENABLE
      \arg        cs_boundary: between 0 and 31
      \arg        refrate: between 0 and 0xFFFFFFFF
      \arg        csn_select: OSPI_CSN0_OUTPUT, OSPI_CSN1_OUTPUT
    \param[in]  hyperbus_cmd_struct: structure containing the hyperbus command
                                     and the member values are shown as below:
      \arg        addr_space: OSPI_MEMORY_ADDRESS_SPACE, OSPI_REGISTER_ADDRESS_SPACE
      \arg        address: between 0 and 0xFFFFFFFF
      \arg        addr_size: OSPI_ADDRESS_8_BITS, OSPI_ADDRESS_16_BITS
      \arg                      OSPI_ADDRESS_24_BITS, OSPI_ADDRESS_32_BITS
      \arg        nbdata: between between 1 and 0xFFFFFFFF
      \arg        dqs_mode: OSPI_DQS_DISABLE, OSPI_DQS_ENABLE
    \param[out] none
    \retval     none
    \note       This function contains scenarios leading to an infinite loop.
                Modify according to the user's actual usage scenarios.
*/
void ospi_hyperbus_cmd_config(ospi_parameter_struct *ospi_struct, ospi_hyperbus_cmd_struct *hyperbus_cmd_struct)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(ospi_struct)) {
        fw_debug_report_err(OSPI_MODULE_ID, API_ID(0x004FU), ERR_PARAM_POINTER);
    } else if(NOT_VALID_POINTER(hyperbus_cmd_struct)) {
        fw_debug_report_err(OSPI_MODULE_ID, API_ID(0x004FU), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        /* Check the state of the driver */
        if(OSPI_HYPERBUS_MEMORY_MODE == ospi_struct->memory_type_select_csn0) {
            /* wait till busy flag is reset */
            while(RESET != (OSPI_STAT & OSPI_FLAG_BUSY)) {
            }

            /* re-initialize the value of the functional mode */
            OSPI_CTL = (OSPI_CTL & ~OSPI_CTL_FMOD);

            /* Configure the address space in the DCFG0 register */
            OSPI_DCFG0 = (OSPI_DCFG0 & ~OSPI_DTYSEL_CSN0(OSPI_RESERVE_MODE)) | OSPI_DTYSEL_CSN0(hyperbus_cmd_struct->addr_space);

            /* configure the TCFG and WTCFG registers with the address size and the following configuration :
            - DQS signal enabled (used as RWDS)
            - DTR mode enabled on address and data
            - address and data on 8 lines */
            OSPI_TCFG0 &= ~(OSPI_TCFG_DQSEN | OSPI_TCFG_DADTR | OSPI_TCFG_DATAMOD | OSPI_TCFG_ADDRSZ |
                            OSPI_TCFG_ADDRDTR | OSPI_TCFG_ADDRMOD);
            OSPI_TCFG0 |= hyperbus_cmd_struct->dqs_mode | OSPI_DADTR_MODE_ENABLE | OSPI_DATA_8_LINES |
                          hyperbus_cmd_struct->addr_size | OSPI_ADDRDTR_MODE_ENABLE | OSPI_ADDRESS_8_LINES;

            OSPI_WTCFG0 &= ~(OSPI_WTCFG_DQSEN | OSPI_WTCFG_DADTR | OSPI_WTCFG_DATAMOD | OSPI_WTCFG_ADDRSZ |
                             OSPI_WTCFG_ADDRDTR | OSPI_WTCFG_ADDRMOD);
            OSPI_WTCFG0 |= hyperbus_cmd_struct->dqs_mode | OSPI_DADTR_MODE_ENABLE | OSPI_DATA_8_LINES |
                           hyperbus_cmd_struct->addr_size | OSPI_ADDRDTR_MODE_ENABLE | OSPI_ADDRESS_8_LINES;

            OSPI_WPTCFG0 &= ~(OSPI_WPTCFG_DQSEN | OSPI_WPTCFG_DADTR | OSPI_WPTCFG_DATAMOD | OSPI_WPTCFG_ADDRSZ |
                              OSPI_WPTCFG_ADDRDTR | OSPI_WPTCFG_ADDRMOD);
            OSPI_WPTCFG0 |= hyperbus_cmd_struct->dqs_mode | OSPI_DADTR_MODE_ENABLE | OSPI_DATA_8_LINES |
                            hyperbus_cmd_struct->addr_size | OSPI_ADDRDTR_MODE_ENABLE | OSPI_ADDRESS_8_LINES;

            /* configure the DTLEN register with the number of data */
            OSPI_DTLEN = hyperbus_cmd_struct->nbdata - 1U;

            /* configure the ADDR register with the address value */
            OSPI_ADDR = hyperbus_cmd_struct->address;
        }

        /* Check the state of the driver */
        if(OSPI_HYPERBUS_MEMORY_MODE == ospi_struct->memory_type_select_csn1) {
            /* wait till busy flag is reset */
            while(RESET != (OSPI_STAT & OSPI_FLAG_BUSY)) {
            }

            /* re-initialize the value of the functional mode */
            OSPI_CTL = (OSPI_CTL & ~OSPI_CTL_FMOD);

            /* Configure the address space in the DCFG0 register */
            OSPI_DCFG0 = (OSPI_DCFG0 & ~OSPI_DTYSEL_CSN1(OSPI_RESERVE_MODE)) | OSPI_DTYSEL_CSN1(hyperbus_cmd_struct->addr_space);

            /* configure the TCFG and WTCFG registers with the address size and the following configuration :
            - DQS signal enabled (used as RWDS)
            - DTR mode enabled on address and data
            - address and data on 8 lines */
            OSPI_TCFG1 &= ~(OSPI_TCFG_DQSEN | OSPI_TCFG_DADTR | OSPI_TCFG_DATAMOD | OSPI_TCFG_ADDRSZ |
                            OSPI_TCFG_ADDRDTR | OSPI_TCFG_ADDRMOD);
            OSPI_TCFG1 |= hyperbus_cmd_struct->dqs_mode | OSPI_DADTR_MODE_ENABLE | OSPI_DATA_8_LINES |
                          hyperbus_cmd_struct->addr_size | OSPI_ADDRDTR_MODE_ENABLE | OSPI_ADDRESS_8_LINES;

            OSPI_WTCFG1 &= ~(OSPI_WTCFG_DQSEN | OSPI_WTCFG_DADTR | OSPI_WTCFG_DATAMOD | OSPI_WTCFG_ADDRSZ |
                             OSPI_WTCFG_ADDRDTR | OSPI_WTCFG_ADDRMOD);
            OSPI_WTCFG1 |= hyperbus_cmd_struct->dqs_mode | OSPI_DADTR_MODE_ENABLE | OSPI_DATA_8_LINES |
                           hyperbus_cmd_struct->addr_size | OSPI_ADDRDTR_MODE_ENABLE | OSPI_ADDRESS_8_LINES;

            OSPI_WPTCFG1 &= ~(OSPI_WPTCFG_DQSEN | OSPI_WPTCFG_DADTR | OSPI_WPTCFG_DATAMOD | OSPI_WPTCFG_ADDRSZ |
                              OSPI_WPTCFG_ADDRDTR | OSPI_WPTCFG_ADDRMOD);
            OSPI_WPTCFG1 |= hyperbus_cmd_struct->dqs_mode | OSPI_DADTR_MODE_ENABLE | OSPI_DATA_8_LINES |
                            hyperbus_cmd_struct->addr_size | OSPI_ADDRDTR_MODE_ENABLE | OSPI_ADDRESS_8_LINES;

            /* configure the DTLEN register with the number of data */
            OSPI_DTLEN = hyperbus_cmd_struct->nbdata - 1U;

            /* configure the ADDR register with the address value */
            OSPI_ADDR = hyperbus_cmd_struct->address;
        }
    }
}

/*!
    \brief      transmit an amount of data in blocking mode (API_ID(0x0050U)
    \param[in]  pdata: pointer to data buffer
    \param[out] none
    \note       this function is used only in indirect write mode
    \retval     none
    \note       This function contains scenarios leading to an infinite loop.
                Modify according to the user's actual usage scenarios.
*/
void ospi_transmit(uint8_t *pdata)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(pdata)) {
        fw_debug_report_err(OSPI_MODULE_ID, API_ID(0x0050U), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        uint32_t txcounter;
        uint32_t address;
        /* configure counters and size */
        txcounter = OSPI_DTLEN + 1U;
        address = (uint32_t)pdata;

        /* configure CTL register with functional mode as indirect write */
        OSPI_CTL = (OSPI_CTL & ~OSPI_CTL_FMOD) | OSPI_INDIRECT_WRITE;

        do {
            /* wait till FIFO threshold flag is set to send data */
            while(RESET == (OSPI_STAT & OSPI_FLAG_FT)) {
            }

            *((__IO uint8_t *)&OSPI_DATA) = *(uint8_t *)address;
            address++;
            txcounter--;
        } while(txcounter > 0U);

        /* wait till transfer complete flag is set to go back in idle state */
        while(RESET == (OSPI_STAT & OSPI_FLAG_TC)) {
        }

        /* clear transfer complete flag */
        OSPI_STATC = OSPI_STATC_TCC;
    }
}

/*!
    \brief      receive an amount of data in blocking mode (API_ID(0x0051U)
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
      \arg        prescaler: between 0 and 255
      \arg        fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
      \arg        sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
      \arg        device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                               OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                               OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
      \arg        cs_hightime: OSPI_CS_HIGH_TIME_1_CYCLE, OSPI_CS_HIGH_TIME_2_CYCLE
                               OSPI_CS_HIGH_TIME_3_CYCLE, OSPI_CS_HIGH_TIME_4_CYCLE
                               OSPI_CS_HIGH_TIME_5_CYCLE, OSPI_CS_HIGH_TIME_6_CYCLE
                               OSPI_CS_HIGH_TIME_7_CYCLE, OSPI_CS_HIGH_TIME_8_CYCLE
      \arg        memory_type_select_csn0: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                                           OSPI_MACRONIX_RAM_MODE, OSPI_HYPERBUS_MEMORY_MODE, OSPI_HYPERBUS_REGISTER_MODE
      \arg        memory_type_select_csn1: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                                           OSPI_MACRONIX_RAM_MODE, OSPI_HYPERBUS_MEMORY_MODE, OSPI_HYPERBUS_REGISTER_MODE
                  free_clock_run: OSPI_CLOCK_FREE_RUN_DISABLE, OSPI_CLOCK_FREE_RUN_ENABLE
      \arg        delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
      \arg        sample_delay: OSPI_SAMPLE_DELAY_DISABLE, OSPI_SAMPLE_DELAY_ENABLE
      \arg        cs_boundary: between 0 and 31
      \arg        refrate: between 0 and 0xFFFFFFFF
      \arg        csn_select: OSPI_CSN0_OUTPUT, OSPI_CSN1_OUTPUT
    \param[in]  pdata: pointer to data buffer
    \param[out] none
    \note       this function is used only in indirect read mode
    \retval     none
    \note       This function contains scenarios leading to an infinite loop.
                Modify according to the user's actual usage scenarios.
*/
void ospi_receive(ospi_parameter_struct *ospi_struct, uint8_t *pdata)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(ospi_struct)) {
        fw_debug_report_err(OSPI_MODULE_ID, API_ID(0x0051U), ERR_PARAM_POINTER);
    } else if(NOT_VALID_POINTER(pdata)) {
        fw_debug_report_err(OSPI_MODULE_ID, API_ID(0x0051U), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        uint32_t rxcounter;
        uint32_t address;
        uint32_t addr_reg = OSPI_ADDR;
        uint32_t ins_reg0 = OSPI_INS0;
        uint32_t ins_reg1 = OSPI_INS1;

        /* configure counters and size */
        rxcounter = OSPI_DTLEN + 1U;
        address = (uint32_t)pdata;

        /* configure CTL register with functional mode as indirect read */
        OSPI_CTL = (OSPI_CTL & ~OSPI_CTL_FMOD) | OSPI_INDIRECT_READ;

        /* trig the transfer by re-writing address or instruction register */
        if(OSPI_CSN0_OUTPUT == ospi_struct->csn_select) {
            /* trig the transfer by re-writing address or instruction register */
            if(OSPI_HYPERBUS_MEMORY_MODE == ospi_struct->memory_type_select_csn0) {
                OSPI_ADDR = addr_reg;
            } else {
                if((OSPI_TCFG0 & OSPI_TCFG_ADDRMOD) != OSPI_ADDRESS_NONE) {
                    OSPI_ADDR = addr_reg;
                } else {
                    OSPI_INS0 = ins_reg0;
                }
            }
        } else {
            /* trig the transfer by re-writing address or instruction register */
            if(OSPI_HYPERBUS_MEMORY_MODE == ospi_struct->memory_type_select_csn1) {
                OSPI_ADDR = addr_reg;
            } else {
                if((OSPI_TCFG1 & OSPI_TCFG_ADDRMOD) != OSPI_ADDRESS_NONE) {
                    OSPI_ADDR = addr_reg;
                } else {
                    OSPI_INS1 = ins_reg1;
                }
            }
        }

        do {
            /* wait till FIFO threshold or transfer complete flags are set to read received data */
            while(RESET == (OSPI_STAT & (OSPI_FLAG_FT | OSPI_FLAG_TC))) {
            }
            *(uint8_t *)address = *((__IO uint8_t *)&OSPI_DATA);
            address++;
            rxcounter--;
        } while(rxcounter > 0U);

        /* wait till transfer complete flag is set to go back in idle state */
        while(RESET == (OSPI_STAT & OSPI_FLAG_TC)) {
        }

        /* clear transfer complete flag */
        OSPI_STATC = OSPI_STATC_TCC;
    }
}

/*!
    \brief      configure the OSPI automatic polling mode in blocking mode (API_ID(0x0052U)
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
      \arg        prescaler: between 0 and 255
      \arg        fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
      \arg        sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
      \arg        device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                               OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                               OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
      \arg        cs_hightime: OSPI_CS_HIGH_TIME_1_CYCLE, OSPI_CS_HIGH_TIME_2_CYCLE
                               OSPI_CS_HIGH_TIME_3_CYCLE, OSPI_CS_HIGH_TIME_4_CYCLE
                               OSPI_CS_HIGH_TIME_5_CYCLE, OSPI_CS_HIGH_TIME_6_CYCLE
                               OSPI_CS_HIGH_TIME_7_CYCLE, OSPI_CS_HIGH_TIME_8_CYCLE
      \arg        memory_type_select_csn0: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                                           OSPI_MACRONIX_RAM_MODE, OSPI_HYPERBUS_MEMORY_MODE, OSPI_HYPERBUS_REGISTER_MODE
      \arg        memory_type_select_csn1: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                                           OSPI_MACRONIX_RAM_MODE, OSPI_HYPERBUS_MEMORY_MODE, OSPI_HYPERBUS_REGISTER_MODE
                  free_clock_run: OSPI_CLOCK_FREE_RUN_DISABLE, OSPI_CLOCK_FREE_RUN_ENABLE
      \arg        delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
      \arg        sample_delay: OSPI_SAMPLE_DELAY_DISABLE, OSPI_SAMPLE_DELAY_ENABLE
      \arg        cs_boundary: between 0 and 31
      \arg        refrate: between 0 and 0xFFFFFFFF
      \arg        csn_select: OSPI_CSN0_OUTPUT, OSPI_CSN1_OUTPUT
    \param[in]  autopl_cfg_struct: structure that contains the polling configuration information
                                   and the member values are shown as below:
      \arg        match: between 0 and 0xFFFFFFFF
      \arg        mask: between 0 and 0xFFFFFFFF
      \arg        interval: between 0 and 0xFFFF
      \arg        match_mode: OSPI_MATCH_MODE_AND, OSPI_MATCH_MODE_OR
      \arg        automatic_stop: OSPI_AUTOMATIC_STOP_ABORT, OSPI_AUTOMATIC_STOP_MATCH
    \param[out] none
    \note       this function is used only in automatic polling mode
    \retval     none
    \note       This function contains scenarios leading to an infinite loop.
                Modify according to the user's actual usage scenarios.
*/
void ospi_autopolling_mode(ospi_parameter_struct *ospi_struct, ospi_autopolling_struct *autopl_cfg_struct)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(ospi_struct)) {
        fw_debug_report_err(OSPI_MODULE_ID, API_ID(0x0052U), ERR_PARAM_POINTER);
    } else if(NOT_VALID_POINTER(autopl_cfg_struct)) {
        fw_debug_report_err(OSPI_MODULE_ID, API_ID(0x0052U), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        uint32_t addr_reg = OSPI_ADDR;
        uint32_t ins_reg0 = OSPI_INS0;
        uint32_t ins_reg1 = OSPI_INS1;

        if(autopl_cfg_struct->automatic_stop == OSPI_AUTOMATIC_STOP_MATCH) {
            /* wait till busy flag is reset */
            while(RESET != (OSPI_STAT & OSPI_FLAG_BUSY)) {
            }

            /* configure registers */
            OSPI_STATMATCH = autopl_cfg_struct->match;
            OSPI_STATMK = autopl_cfg_struct->mask;
            OSPI_INTERVAL = autopl_cfg_struct->interval;
            OSPI_CTL = (OSPI_CTL & ~(OSPI_CTL_SPMOD | OSPI_CTL_SPS | OSPI_CTL_FMOD)) |
                       (autopl_cfg_struct->match_mode | autopl_cfg_struct->automatic_stop | OSPI_STATUS_POLLING);

            /* trig the transfer by re-writing address or instruction register */
            if(OSPI_CSN0_OUTPUT == ospi_struct->csn_select) {
                if(OSPI_HYPERBUS_MEMORY_MODE == ospi_struct->memory_type_select_csn0) {
                    OSPI_ADDR = addr_reg;
                } else {
                    if((OSPI_TCFG0 & OSPI_TCFG_ADDRMOD) != OSPI_ADDRESS_NONE) {
                        OSPI_ADDR = addr_reg;
                    } else {
                        OSPI_INS0 = ins_reg0;
                    }
                }
            } else {
                if(OSPI_HYPERBUS_MEMORY_MODE == ospi_struct->memory_type_select_csn1) {
                    OSPI_ADDR = addr_reg;
                } else {
                    if((OSPI_TCFG1 & OSPI_TCFG_ADDRMOD) != OSPI_ADDRESS_NONE) {
                        OSPI_ADDR = addr_reg;
                    } else {
                        OSPI_INS1 = ins_reg1;
                    }
                }
            }

            /* wait till status match flag is set to go back in idle state */
            while(RESET == (OSPI_STAT & OSPI_FLAG_SM)) {
            }

            /* clear status match flag */
            OSPI_STATC = OSPI_STATC_SMC;
        }
    }
}

/*!
    \brief      configure the OSPI memory mapped mode (API_ID(0x0053U)
    \param[in]  memapped_cfg_struct: structure that contains the memory mapped configuration information
                                     and the member values are shown as below:
                  timeout_activation: OSPI_TIMEOUT_COUNT_DISABLE, OSPI_TIMEOUT_COUNT_ENABLE
                  timeout_period: between 0 and 0xFFFF
    \param[out] none
    \note       this function is used only in memory mapped mode
    \retval     none
    \note       This function contains scenarios leading to an infinite loop.
                Modify according to the user's actual usage scenarios.
*/
void ospi_memorymapped_mode(ospi_memorymapped_struct *memapped_cfg_struct)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(memapped_cfg_struct)) {
        fw_debug_report_err(OSPI_MODULE_ID, API_ID(0x0053U), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        /* wait till busy flag is reset */
        while(RESET != (OSPI_STAT & OSPI_FLAG_BUSY)) {
        }

        if(memapped_cfg_struct->timeout_activation == OSPI_TIMEOUT_COUNT_ENABLE) {
            /* configure register */
            OSPI_LPOUT = memapped_cfg_struct->timeout_period;

            /* clear flags related to interrupt */
            OSPI_STATC = OSPI_STATC_TMOUTC;

            /* enable the timeout interrupt */
            OSPI_CTL = OSPI_CTL_TMOUTIE;
        }

        /* configure CTL register with functional mode as memory-mapped */
        OSPI_CTL = (OSPI_CTL & (~(OSPI_CTL_TMOUTEN | OSPI_CTL_FMOD))) |
                   (memapped_cfg_struct->timeout_activation | OSPI_MEMORY_MAPPED);
    }
}

/*!
    \brief      configure the registers for the regular command mode (API_ID(0x0054U)
    \param[in]  ospi_struct: OSPI parameter initialization stuct members of the structure
                             and the member values are shown as below:
      \arg        prescaler: between 0 and 255
      \arg        fifo_threshold: OSPI_FIFO_THRESHOLD_x (x = 1, 2, ..., 31, 32)
      \arg        sample_shift: OSPI_SAMPLE_SHIFTING_NONE, OSPI_SAMPLE_SHIFTING_HALF_CYCLE
      \arg        device_size: OSPI_MESZ_x_BYTES (x = 2, 4, 8, ..., 512, 1024)
                               OSPI_MESZ_x_KBS (x = 2, 4, 8, ..., 512, 1024)
                               OSPI_MESZ_x_MBS (x = 2, 4, 8, ..., 2048, 4096)
      \arg        cs_hightime: OSPI_CS_HIGH_TIME_1_CYCLE, OSPI_CS_HIGH_TIME_2_CYCLE
                               OSPI_CS_HIGH_TIME_3_CYCLE, OSPI_CS_HIGH_TIME_4_CYCLE
                               OSPI_CS_HIGH_TIME_5_CYCLE, OSPI_CS_HIGH_TIME_6_CYCLE
                               OSPI_CS_HIGH_TIME_7_CYCLE, OSPI_CS_HIGH_TIME_8_CYCLE
      \arg        memory_type_select_csn0: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                                           OSPI_MACRONIX_RAM_MODE, OSPI_HYPERBUS_MEMORY_MODE, OSPI_HYPERBUS_REGISTER_MODE
      \arg        memory_type_select_csn1: OSPI_MICRON_MODE, OSPI_MACRONIX_MODE, OSPI_STANDARD_MODE
                                           OSPI_MACRONIX_RAM_MODE, OSPI_HYPERBUS_MEMORY_MODE, OSPI_HYPERBUS_REGISTER_MODE
                  free_clock_run: OSPI_CLOCK_FREE_RUN_DISABLE, OSPI_CLOCK_FREE_RUN_ENABLE
      \arg        delay_hold_cycle: OSPI_DELAY_HOLD_NONE, OSPI_DELAY_HOLD_QUARTER_CYCLE
      \arg        sample_delay: OSPI_SAMPLE_DELAY_DISABLE, OSPI_SAMPLE_DELAY_ENABLE
      \arg        cs_boundary: between 0 and 31
      \arg        refrate: between 0 and 0xFFFFFFFF
      \arg        csn_select: OSPI_CSN0_OUTPUT, OSPI_CSN1_OUTPUT
    \param[in]  cmd_struct: structure that contains the command configuration information
                            and the member values are shown as below:
      \arg        operation_type: OSPI_OPTYPE_COMMON_CFG, OSPI_OPTYPE_READ_CFG
                                  OSPI_OPTYPE_WRITE_CFG, OSPI_OPTYPE_WRAP_CFG
      \arg        device_id: OSPI_DEVICE0_SELECT, OSPI_DEVICE1_SELECT
      \arg        instruction: between 0 and 0xFFFFFFFF
      \arg        ins_mode: OSPI_INSTRUCTION_NONE, OSPI_INSTRUCTION_1_LINE, OSPI_INSTRUCTION_2_LINES
                            OSPI_INSTRUCTION_4_LINES, OSPI_INSTRUCTION_8_LINES
      \arg        ins_size: OSPI_INSTRUCTION_8_BITS, OSPI_INSTRUCTION_16_BITS
                            OSPI_INSTRUCTION_24_BITS, OSPI_INSTRUCTION_32_BITS
      \arg        ins_dtr_mode: OSPI_INSDTR_MODE_DISABLE, OSPI_INSDTR_MODE_ENABLE
      \arg        address: between 0 and 0xFFFFFFFF
      \arg        addr_mode: OSPI_ADDRESS_NONE, OSPI_ADDRESS_1_LINE, OSPI_ADDRESS_2_LINES
                             OSPI_ADDRESS_4_LINES, OSPI_ADDRESS_8_LINES
      \arg        addr_size: OSPI_ADDRESS_8_BITS, OSPI_ADDRESS_16_BITS
                             OSPI_ADDRESS_24_BITS, OSPI_ADDRESS_32_BITS
      \arg        addr_dtr_mode: OSPI_ADDRDTR_MODE_DISABLE, OSPI_ADDRDTR_MODE_ENABLE
      \arg        alter_bytes: between 0 and 0xFFFFFFFF
      \arg        alter_bytes_mode: OSPI_ALTERNATE_BYTES_NONE, OSPI_ALTERNATE_BYTES_1_LINE
                                    OSPI_ALTERNATE_BYTES_2_LINES, OSPI_ALTERNATE_BYTES_4_LINES
                                    OSPI_ALTERNATE_BYTES_8_LINES
      \arg        alter_bytes_size: OSPI_ALTERNATE_BYTES_8_BITS, OSPI_ALTERNATE_BYTES_16_BITS
                                    OSPI_ALTERNATE_BYTES_24_BITS, OSPI_ALTERNATE_BYTES_32_BITS
      \arg        alter_bytes_dtr_mode: OSPI_ABDTR_MODE_DISABLE, OSPI_ABDTR_MODE_ENABLE
      \arg        data_mode: OSPI_DATA_NONE, OSPI_DATA_1_LINE, OSPI_DATA_2_LINES
                             OSPI_DATA_4_LINES, OSPI_DATA_8_LINES
      \arg        nbdata: between 1 and 0xFFFFFFFF
      \arg        data_dtr_mode: OSPI_DADTR_MODE_DISABLE, OSPI_DADTR_MODE_ENABLE
      \arg        dummy_cycles: OSPI_DUMYC_CYCLES_x (x = 0, 1, 2, ..., 30, 31)
      \arg        dqs_mode: OSPI_DQSEN_DISABLE, OSPI_DQSEN_ENABLE
      \arg        sioo_mode: OSPI_SIOO_INST_EVERY_CMD, OSPI_SIOO_INST_ONLY_FIRST_CMD
    \param[out] none
    \retval     none
*/
static void ospi_config(ospi_parameter_struct *ospi_struct, ospi_regular_cmd_struct *cmd_struct)
{
    __IO uint32_t *tcfg_reg, *timcfg_reg, *ins_reg, *alte_reg;

    /* re-initialize the value of the functional mode */
    OSPI_CTL &= ~OSPI_CTL_FMOD;

    /* configure the flash ID */
    OSPI_CTL = (OSPI_CTL & ~OSPI_DEVICE1_SELECT) | cmd_struct->device_id;

    if(ospi_struct->csn_select != OSPI_CSN1_OUTPUT) {
        if(cmd_struct->operation_type == OSPI_OPTYPE_WRITE_CFG) {
            tcfg_reg = &(OSPI_WTCFG0);
            timcfg_reg = &(OSPI_WTIMCFG0);
            ins_reg  = &(OSPI_WINS0);
            alte_reg = &(OSPI_WALTE0);
        } else if(cmd_struct->operation_type == OSPI_OPTYPE_WRAP_CFG) {
            tcfg_reg = &(OSPI_WPTCFG0);
            timcfg_reg = &(OSPI_WPTIMCFG0);
            ins_reg  = &(OSPI_WPINS0);
            alte_reg = &(OSPI_WPALTE0);
        } else {
            tcfg_reg = &(OSPI_TCFG0);
            timcfg_reg = &(OSPI_TIMCFG0);
            ins_reg  = &(OSPI_INS0);
            alte_reg = &(OSPI_ALTE0);
        }
    } else {
        if(cmd_struct->operation_type == OSPI_OPTYPE_WRITE_CFG) {
            tcfg_reg = &(OSPI_WTCFG1);
            timcfg_reg = &(OSPI_WTIMCFG1);
            ins_reg  = &(OSPI_WINS1);
            alte_reg = &(OSPI_WALTE1);
        } else if(cmd_struct->operation_type == OSPI_OPTYPE_WRAP_CFG) {
            tcfg_reg = &(OSPI_WPTCFG1);
            timcfg_reg = &(OSPI_WPTIMCFG1);
            ins_reg  = &(OSPI_WPINS1);
            alte_reg = &(OSPI_WPALTE1);
        } else {
            tcfg_reg = &(OSPI_TCFG1);
            timcfg_reg = &(OSPI_TIMCFG1);
            ins_reg  = &(OSPI_INS1);
            alte_reg = &(OSPI_ALTE1);
        }
    }

    if(cmd_struct->alter_bytes_mode != OSPI_ALTERNATE_BYTES_NONE) {
        /* configure the ALTE register with alternate bytes value */
        *alte_reg = cmd_struct->alter_bytes;

        /* configure the TCFG register with alternate bytes communication parameters */
        *tcfg_reg = (*tcfg_reg & ~(OSPI_TCFG_ALTEMOD | OSPI_TCFG_ABDTR | OSPI_TCFG_ALTESZ)) |
                    (cmd_struct->alter_bytes_mode | cmd_struct->alter_bytes_dtr_mode | cmd_struct->alter_bytes_size);
    } else {
        *tcfg_reg = (*tcfg_reg & ~(OSPI_TCFG_ALTEMOD | OSPI_TCFG_ABDTR | OSPI_TCFG_ALTESZ));
    }

    /* configure the TIMCFG register with the number of dummy cycles */
    *timcfg_reg = (*timcfg_reg & ~OSPI_TIMCFG_DUMYC) | cmd_struct->dummy_cycles;

    if(cmd_struct->data_mode != OSPI_DATA_NONE) {
        if(cmd_struct->operation_type == OSPI_OPTYPE_COMMON_CFG) {
            /* configure the DTLEN register with the number of data */
            OSPI_DTLEN = (cmd_struct->nbdata - 1U);
        }
    }

    if(cmd_struct->ins_mode != OSPI_INSTRUCTION_NONE) {
        if(cmd_struct->addr_mode != OSPI_ADDRESS_NONE) {
            if(cmd_struct->data_mode != OSPI_DATA_NONE) {
                /* command with instruction, address and data */
                /* configure the TCFG register with all communication parameters */
                *tcfg_reg &= ~(OSPI_TCFG_IMOD | OSPI_TCFG_INSDTR | OSPI_TCFG_INSSZ |
                               OSPI_TCFG_ADDRMOD | OSPI_TCFG_ADDRDTR | OSPI_TCFG_ADDRSZ |
                               OSPI_TCFG_DATAMOD | OSPI_TCFG_DADTR);

                *tcfg_reg |= cmd_struct->ins_mode | cmd_struct->ins_dtr_mode | cmd_struct->ins_size |
                             cmd_struct->addr_mode | cmd_struct->addr_dtr_mode | cmd_struct->addr_size |
                             cmd_struct->data_mode | cmd_struct->data_dtr_mode;
            } else {
                /* command with instruction and address */
                /* configure the TCFG register with all communication parameters */
                *tcfg_reg &= ~(OSPI_TCFG_IMOD | OSPI_TCFG_INSDTR | OSPI_TCFG_INSSZ |
                               OSPI_TCFG_ADDRMOD | OSPI_TCFG_ADDRDTR | OSPI_TCFG_ADDRSZ |
                               OSPI_TCFG_DATAMOD | OSPI_TCFG_DADTR);

                *tcfg_reg |= cmd_struct->ins_mode | cmd_struct->ins_dtr_mode | cmd_struct->ins_size |
                             cmd_struct->addr_mode | cmd_struct->addr_dtr_mode | cmd_struct->addr_size;

                /* the DHQC bit is linked with DDTR bit which should be activated */
                if((ospi_struct->delay_hold_cycle == OSPI_DELAY_HOLD_QUARTER_CYCLE) &&
                        (cmd_struct->ins_dtr_mode == OSPI_INSDTR_MODE_ENABLE)) {
                    *tcfg_reg = (*tcfg_reg & ~OSPI_DADTR_MODE_ENABLE) | OSPI_DADTR_MODE_ENABLE;
                }
            }
            /* configure the TCFG register with DQS and SIOO modes */
            *tcfg_reg &= ~(OSPI_TCFG_DQSEN | OSPI_TCFG_SIOO);
            *tcfg_reg |= (cmd_struct->dqs_mode | cmd_struct->sioo_mode);
            /* configure the INS register with the instruction value */
            *ins_reg = cmd_struct->instruction;

            /* configure the ADDR register with the address value */
            OSPI_ADDR = cmd_struct->address;
        } else {
            if(cmd_struct->data_mode != OSPI_DATA_NONE) {
                /* command with instruction and data */
                /* configure the TCFG register with all communication parameters */
                *tcfg_reg &= ~(OSPI_TCFG_IMOD | OSPI_TCFG_INSDTR | OSPI_TCFG_INSSZ |
                               OSPI_TCFG_DATAMOD | OSPI_TCFG_DADTR);

                *tcfg_reg = cmd_struct->ins_mode | cmd_struct->ins_dtr_mode | cmd_struct->ins_size |
                            cmd_struct->data_mode | cmd_struct->data_dtr_mode;
            } else {
                /* command with only instruction */
                /* configure the TCFG register with all communication parameters */
                *tcfg_reg &= ~(OSPI_TCFG_IMOD | OSPI_TCFG_INSDTR | OSPI_TCFG_INSSZ);

                *tcfg_reg = cmd_struct->ins_mode | cmd_struct->ins_dtr_mode | cmd_struct->ins_size;

                /* the DEHQC bit is linked with DDTR bit which should be activated */
                if((ospi_struct->delay_hold_cycle == OSPI_DELAY_HOLD_QUARTER_CYCLE) &&
                        (cmd_struct->ins_dtr_mode == OSPI_INSDTR_MODE_ENABLE)) {
                    *tcfg_reg = (*tcfg_reg & ~OSPI_DADTR_MODE_ENABLE) | OSPI_DADTR_MODE_ENABLE;
                }
            }
            /* configure the TCFG register with DQS and SIOO modes */
            *tcfg_reg |= (cmd_struct->dqs_mode | cmd_struct->sioo_mode);
            /* configure the INS register with the instruction value */
            *ins_reg = cmd_struct->instruction;
        }
    } else {
        if(cmd_struct->addr_mode != OSPI_ADDRESS_NONE) {
            if(cmd_struct->data_mode != OSPI_DATA_NONE) {
                /* command with address and data */
                /* configure the TCFG register with all communication parameters */
                *tcfg_reg &= ~(OSPI_TCFG_ADDRMOD | OSPI_TCFG_ADDRDTR | OSPI_TCFG_ADDRSZ |
                               OSPI_TCFG_DATAMOD | OSPI_TCFG_DADTR);

                *tcfg_reg = cmd_struct->addr_mode | cmd_struct->addr_dtr_mode | cmd_struct->addr_size |
                            cmd_struct->data_mode | cmd_struct->data_dtr_mode;
            } else {
                /* command with only address */

                /* configure the TCFG register with all communication parameters */
                *tcfg_reg &= ~(OSPI_TCFG_ADDRMOD | OSPI_TCFG_ADDRDTR | OSPI_TCFG_ADDRSZ);

                *tcfg_reg = cmd_struct->addr_mode | cmd_struct->addr_dtr_mode | cmd_struct->addr_size;
            }
            /* configure the TCFG register with DQS and SIOO modes */
            *tcfg_reg |= (cmd_struct->dqs_mode | cmd_struct->sioo_mode);
            /* configure the ADDR register with the instruction value */
            OSPI_ADDR = cmd_struct->address;
        }
    }
}

/*!
    \brief      enable OSPI interrupt (API_ID(0x0055U)
    \param[in]  ospi_periph: OSPIx(x=0,1)
    \param[in]  interrupt: OSPI interrupt
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INT_TERR: transfer error interrupt
      \arg        OSPI_INT_TC: transfer complete interrupt
      \arg        OSPI_INT_FT: FIFO threshold interrupt
      \arg        OSPI_INT_SM: status match interrupt
      \arg        OSPI_INT_TMOUT: timeout interrupt
    \param[out] none
    \retval     none
*/
void ospi_interrupt_enable(uint32_t interrupt)
{
    OSPI_CTL |= (interrupt & OSPI_INT_MASK);
}

/*!
    \brief      disable OSPI interrupt (API_ID(0x0056U)
    \param[in]  interrupt: OSPI interrupt
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INT_TERR: transfer error interrupt
      \arg        OSPI_INT_TC: transfer complete interrupt
      \arg        OSPI_INT_FT: FIFO threshold interrupt
      \arg        OSPI_INT_SM: status match interrupt
      \arg        OSPI_INT_TMOUT: timeout interrupt
    \param[out] none
    \retval     none
*/
void ospi_interrupt_disable(uint32_t interrupt)
{
    OSPI_CTL &= ~(interrupt & OSPI_INT_MASK);
}

/*!
    \brief      get OSPI FIFO level (API_ID(0x0057U)
    \param[in]  none
    \param[out] none
    \retval     6-bit FIFO level
*/
uint32_t ospi_fifo_level_get(void)
{
    uint32_t fl;
    fl = (OSPI_STAT & (uint32_t)OSPI_STAT_FL) >> 8U;
    return fl;
}

/*!
    \brief      get OSPI flag status (API_ID(0x0058U)
    \param[in]  flag: OSPI flag status
                only one parameter can be selected which is shown as below:
      \arg        OSPI_FLAG_TERR: transfer error flag
      \arg        OSPI_FLAG_TC: transfer complete flag
      \arg        OSPI_FLAG_FT: FIFO threshold flag
      \arg        OSPI_FLAG_SM: status match flag
      \arg        OSPI_FLAG_TMOUT: timeout flag
      \arg        OSPI_FLAG_BUSY: busy flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus ospi_flag_get(uint32_t flag)
{
    FlagStatus status;
    if(RESET != (OSPI_STAT & flag)) {
        status = SET;
    } else {
        status = RESET;
    }
    return status;
}

/*!
    \brief      clear OSPI flag status (API_ID(0x0059U)
    \param[in]  flag: OSPI flag status
                only one parameter can be selected which is shown as below:
      \arg        OSPI_FLAG_TERR: transfer error flag
      \arg        OSPI_FLAG_TC: transfer complete flag
      \arg        OSPI_FLAG_SM: status match flag
      \arg        OSPI_FLAG_TMOUT: timeout flag
    \param[out] none
    \retval     none
*/
void ospi_flag_clear(uint32_t flag)
{
    OSPI_STATC = (uint32_t)flag;
}

/*!
    \brief      get OSPI interrupt flag status (API_ID(0x005AU)
    \param[in]  interrupt: OSPI interrupt flag status
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INT_FLAG_TERR: transmit buffer empty interrupt flag
      \arg        OSPI_INT_FLAG_TC: receive buffer not empty interrupt flag
      \arg        OSPI_INT_FLAG_FT: overrun interrupt flag
      \arg        OSPI_INT_FLAG_SM: config error interrupt flag
      \arg        OSPI_INT_FLAG_TMOUT: CRC error interrupt flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus ospi_interrupt_flag_get(uint8_t interrupt)
{
    uint32_t reg1 = OSPI_STAT;
    uint32_t reg2 = OSPI_CTL;
    FlagStatus status;

    switch(interrupt) {
    /* OSPI transfer error interrupt flag */
    case OSPI_INT_FLAG_TERR:
        reg1 = reg1 & OSPI_STAT_TERR;
        reg2 = reg2 & OSPI_CTL_TERRIE;
        break;
    /* OSPI transfer complete interrupt flag */
    case OSPI_INT_FLAG_TC:
        reg1 = reg1 & OSPI_STAT_TC;
        reg2 = reg2 & OSPI_CTL_TCIE;
        break;
    /* OSPI FIFO threshold interrupt flag */
    case OSPI_INT_FLAG_FT:
        reg1 = reg1 & OSPI_STAT_FT;
        reg2 = reg2 & OSPI_CTL_FTIE;
        break;
    /* OSPI status match interrupt flag */
    case OSPI_INT_FLAG_SM:
        reg1 = reg1 & OSPI_STAT_SM;
        reg2 = reg2 & OSPI_CTL_SMIE;
        break;
    /* OSPI timeout interrupt flag */
    case OSPI_INT_FLAG_TMOUT:
        reg1 = reg1 & OSPI_STAT_TMOUT;
        reg2 = reg2 & OSPI_CTL_TMOUTIE;
        break;
    default :
        break;
    }
    /*get OSPI interrupt flag status */
    if(reg1 && reg2) {
        status = SET;
    } else {
        status = RESET;
    }
    return status;
}

/*!
    \brief      clear OSPI interrupt flag status (API_ID(0x005BU)
    \param[in]  flag: OSPI interrupt flag status
                only one parameter can be selected which is shown as below:
      \arg        OSPI_INT_FLAG_TERR: transmit buffer empty interrupt flag
      \arg        OSPI_INT_FLAG_TC: receive buffer not empty interrupt flag
      \arg        OSPI_INT_FLAG_SM: config error interrupt flag
      \arg        OSPI_INT_FLAG_TMOUT: CRC error interrupt flag
    \param[out] none
    \retval     none
*/
void ospi_interrupt_flag_clear(uint32_t flag)
{
    uint32_t reg = OSPI_CTL;

    switch(flag) {
    /* clear OSPI transfer error interrupt flag */
    case OSPI_INT_FLAG_TERR:
        if(RESET != (reg & OSPI_CTL_TERRIE)) {
            OSPI_STATC = (uint32_t)OSPI_STATC_TERRC;
        }
        break;
    /* clear OSPI transfer complete interrupt flag */
    case OSPI_INT_FLAG_TC:
        if(RESET != (reg & OSPI_CTL_TCIE)) {
            OSPI_STATC = (uint32_t)OSPI_STATC_TCC;
        }
        break;
    /* clear OSPI status match interrupt flag */
    case OSPI_INT_FLAG_SM:
        if(RESET != (reg & OSPI_CTL_SMIE)) {
            OSPI_STATC = (uint32_t)OSPI_STATC_SMC;
        }
        break;
    /* clear OSPI timeout interrupt flag */
    case OSPI_INT_FLAG_TMOUT:
        if(RESET != (reg & OSPI_CTL_TMOUTIE)) {
            OSPI_STATC = (uint32_t)OSPI_STATC_TMOUTC;
        }
        break;
    default :
        break;
    }
}
