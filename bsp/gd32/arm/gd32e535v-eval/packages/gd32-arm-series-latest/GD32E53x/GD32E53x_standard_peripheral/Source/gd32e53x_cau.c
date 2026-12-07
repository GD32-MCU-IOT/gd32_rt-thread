/*!
    \file    gd32e53x_cau.c
    \brief   CAU driver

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

#include "gd32e53x_cau.h"
#include "gd32e53x_rcu.h"
#include <string.h>

#define AESBSY_TIMEOUT    ((uint32_t)0x00010000U)
#define FIFO_TIMEOUT      ((uint32_t)0x00010000U)
#define DMA_TIMEOUT       ((uint32_t)0x00100000U)
#define BLOCK_DATA_SIZE   16U
#define CAU_KEYNR_FLASH_NUM 4

/* configure AES key structure parameter */
static void cau_aes_key_config(uint8_t *key, uint32_t keysize, cau_key_parameter_struct *cau_key_initpara);
/* AES calculate process */
static ErrStatus cau_aes_calculate(uint8_t *input, uint32_t in_length, uint8_t *output);
/* configure AES key size */
static void cau_aes_key_size_config(uint32_t keysize);
/* CAU DMA transfer config */
static void cau_fill_data_dma(uint8_t *input_data, uint32_t input_len, dma_struct *dma_param, uint8_t *output_data);
/* AES calculate process using DMA */
static ErrStatus cau_aes_calculate_dma(uint8_t *input, uint32_t in_length, dma_struct *dma_param, uint8_t *output);
/* Initialize CAU for AES ECB mode */
static ErrStatus cau_aes_ecb_init(cau_parameter_struct *cau_parameter);

/*!
    \brief      reset the CAU peripheral (API_ID(0x0001U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void cau_deinit(void)
{
    /* enable CAU reset state */
    rcu_periph_reset_enable(RCU_CAURST);
    /* release CAU from reset state */
    rcu_periph_reset_disable(RCU_CAURST);
}

/*!
    \brief      initialize the CAU encrypt and decrypt parameter struct with the default values (API_ID(0x0002U))
    \param[in]  none
    \param[out] cau_parameter:
                  alg_dir: algorithm directory
                    CAU_ENCRYPT, CAU_DECRYPT
                  key: key
                  key_size: key size in bytes
                  input: input data
                  in_length: input data length in bytes
    \retval     none
*/
void cau_struct_para_init(cau_parameter_struct *cau_parameter)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(cau_parameter)) {
        fw_debug_report_err(CAU_MODULE_ID, API_ID(0x0002U), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        /* set the CAU encrypt and decrypt parameters struct with the default values */
        cau_parameter->alg_dir     = CAU_ENCRYPT;
        cau_parameter->key         = 0U;
        cau_parameter->key_size    = 0U;
        cau_parameter->input       = 0U;
        cau_parameter->in_length   = 0U;
    }
}

/*!
    \brief      initialize the key parameter structure with the default values (API_ID(0x0003U))
    \param[in]  none
    \param[out] key_initpara:
                  key_0_high: key 0 high
                  key_0_low:  key 0 low
                  key_1_high: key 1 high
                  key_1_low:  key 1 low
                  key_2_high: key 2 high
                  key_2_low:  key 2 low
                  key_3_high: key 3 high
                  key_3_low:  key 3 low
    \retval     none
*/
void cau_key_struct_para_init(cau_key_parameter_struct *key_initpara)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(key_initpara)) {
        fw_debug_report_err(CAU_MODULE_ID, API_ID(0x0003U), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        /* set the key parameters struct with the default values */
        key_initpara->key_0_high   = 0U;
        key_initpara->key_0_low    = 0U;
        key_initpara->key_1_high   = 0U;
        key_initpara->key_1_low    = 0U;
        key_initpara->key_2_high   = 0U;
        key_initpara->key_2_low    = 0U;
        key_initpara->key_3_high   = 0U;
        key_initpara->key_3_low    = 0U;
    }
}

/*!
    \brief      enable the CAU peripheral (API_ID(0x0004U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void cau_enable(void)
{
    /* enable the CAU processor */
    CAU_CTL |= CAU_CTL_CAUEN;
}

/*!
    \brief      disable the CAU peripheral (API_ID(0x0005U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void cau_disable(void)
{
    /* disable the CAU processor */
    CAU_CTL &= ~CAU_CTL_CAUEN;
}

/*!
    \brief      enable the CAU DMA interface (API_ID(0x0006U))
    \param[in]  dma_req: specify the CAU DMA transfer request to be enabled
                one or more parameters can be selected which are shown as below:
      \arg        CAU_DMA_INFIFO: DMA for incoming(Rx) data transfer
      \arg        CAU_DMA_OUTFIFO: DMA for outgoing(Tx) data transfer
    \param[out] none
    \retval     none
*/
void cau_dma_enable(uint32_t dma_req)
{
    /* enable the selected CAU DMA request */
    CAU_DMAEN |= dma_req;
}

/*!
    \brief      disable the CAU DMA interface (API_ID(0x0007U))
    \param[in]  dma_req: specify the CAU DMA transfer request to be disabled
                one or more parameters can be selected which are shown as below:
      \arg        CAU_DMA_INFIFO: DMA for incoming(Rx) data transfer
      \arg        CAU_DMA_OUTFIFO: DMA for outgoing(Tx) data transfer
    \param[out] none
    \retval     none
*/
void cau_dma_disable(uint32_t dma_req)
{
    /* disable the selected CAU DMA request */
    CAU_DMAEN &= ~(dma_req);
}

/*!
    \brief      initialize the CAU peripheral (API_ID(0x0008U))
    \param[in]  alg_dir: algorithm direction
                only one parameter can be selected which is shown as below:
      \arg        CAU_ENCRYPT: encrypt
      \arg        CAU_DECRYPT: decrypt
    \param[in]  algo_mode: algorithm mode selection
                only one parameter can be selected which is shown as below:
      \arg        CAU_MODE_AES_ECB: AES-ECB (AES Electronic codebook)
    \param[in]  swapping: data swapping selection
                only one parameter can be selected which is shown as below:
      \arg        CAU_SWAPPING_32BIT: no swapping
      \arg        CAU_SWAPPING_16BIT: half-word swapping
      \arg        CAU_SWAPPING_8BIT: byte swapping
      \arg        CAU_SWAPPING_1BIT: bit swapping
    \param[out] none
    \retval     none
*/
void cau_init(uint32_t alg_dir, uint32_t algo_mode, uint32_t swapping)
{
    /* select algorithm mode */
    CAU_CTL &= ~CAU_CTL_ALGM;
    CAU_CTL |= (algo_mode & CAU_CTL_ALGM);

    /* select data swapping */
    CAU_CTL &= ~CAU_CTL_DATAM;
    CAU_CTL |= (swapping & CAU_CTL_DATAM);

    /* select algorithm direction */
    CAU_CTL &= ~CAU_CTL_CAUDIR;
    CAU_CTL |= (alg_dir & CAU_CTL_CAUDIR);
}

/*!
    \brief      configure key number if use AES algorithm (API_ID(0x0009U))
    \param[in]  key_nr: key number selection when AES mode
                only one parameter can be selected which is shown as below:
      \arg        CAU_KEYNR_K0: select k0(from flash)
      \arg        CAU_KEYNR_K1: select k1(from flash)
      \arg        CAU_KEYNR_K2: select k2(from flash)
      \arg        CAU_KEYNR_K3: select k3(from flash)
      \arg        CAU_KEYNR_K4: select k4(register)
    \param[out] none
    \retval     none
*/
void cau_keynr_config(uint32_t key_nr)
{
    CAU_CTL &= ~CAU_CTL_KEYNR;
    CAU_CTL |= (key_nr & CAU_CTL_KEYNR);
}

/*!
    \brief      configure key size if use AES algorithm (API_ID(0x000AU))
    \param[in]  key_size: key length selection when aes mode
                only one parameter can be selected which is shown as below:
      \arg        CAU_KEYSIZE_128BIT: 128 bit key length
      \arg        CAU_KEYSIZE_192BIT: 192 bit key length
      \arg        CAU_KEYSIZE_256BIT: 256 bit key length
    \param[out] none
    \retval     none
*/
void cau_aes_keysize_config(uint32_t key_size)
{
    CAU_CTL &= ~CAU_CTL_KEYM;
    CAU_CTL |= (key_size & CAU_CTL_KEYM);
}

/*!
    \brief      initialize the key parameters (API_ID(0x000BU))
    \param[in]  key_initpara: key init parameter struct
                  key_0_high: key 0 high
                  key_0_low:  key 0 low
                  key_1_high: key 1 high
                  key_1_low:  key 1 low
                  key_2_high: key 2 high
                  key_2_low:  key 2 low
                  key_3_high: key 3 high
                  key_3_low:  key 3 low
    \param[out] none
    \retval     none
*/
void cau_key_init(cau_key_parameter_struct *key_initpara)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(key_initpara)) {
        fw_debug_report_err(CAU_MODULE_ID, API_ID(0x000BU), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        CAU_KEY0H = key_initpara->key_0_high;
        CAU_KEY0L = key_initpara->key_0_low;
        CAU_KEY1H = key_initpara->key_1_high;
        CAU_KEY1L = key_initpara->key_1_low;
        CAU_KEY2H = key_initpara->key_2_high;
        CAU_KEY2L = key_initpara->key_2_low;
        CAU_KEY3H = key_initpara->key_3_high;
        CAU_KEY3L = key_initpara->key_3_low;
    }
}

/*!
    \brief      flush the IN and OUT FIFOs (API_ID(0x000CU))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void cau_fifo_flush(void)
{
    /* reset the read and write pointers of the FIFOs */
    CAU_CTL |= CAU_CTL_FFLUSH;
}

/*!
    \brief      return whether CAU peripheral is enabled or disabled (API_ID(0x000DU))
    \param[in]  none
    \param[out] none
    \retval     ControlStatus: ENABLE or DISABLE
*/
ControlStatus cau_enable_state_get(void)
{
    ControlStatus ret = DISABLE;
    if(RESET != (CAU_CTL & CAU_CTL_CAUEN)) {
        ret = ENABLE;
    }
    return ret;
}

/*!
    \brief      write data to the IN FIFO (API_ID(0x000EU))
    \param[in]  data: data to write (0U - 0xFFFFFFFFU)
    \param[out] none
    \retval     none
*/
void cau_data_write(uint32_t data)
{
    CAU_DI = data;
}

/*!
    \brief      return the last data entered into the output FIFO (API_ID(0x000FU))
    \param[in]  none
    \param[out] none
    \retval     last data entered into the output FIFO
*/
uint32_t cau_data_read(void)
{
    return CAU_DO;
}

/*!
    \brief      encrypt and decrypt using AES in ECB mode (API_ID(0x0010U))
    \param[in]  cau_parameter: pointer to the input structure
                  alg_dir: algorithm directory
                    CAU_ENCRYPT, CAU_DECRYPT
                  key: key
                  key_size: key size in bits, must be either 128, 192 or 256
                  input: input data
                  in_length: input data length in byte, must be a multiple of 16 bytes
    \param[out] output: pointer to the returned buffer
    \retval     ErrStatus: SUCCESS or ERROR
*/
ErrStatus cau_aes_ecb(cau_parameter_struct *cau_parameter, uint8_t *output)
{
    ErrStatus ret = SUCCESS;
    __IO uint32_t counter = 0U;
    uint32_t busystatus = 0U;

#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(cau_parameter)) {
        fw_debug_report_err(CAU_MODULE_ID, API_ID(0x0010U), ERR_PARAM_POINTER);
    } else if(NOT_VALID_POINTER(output)) {
        fw_debug_report_err(CAU_MODULE_ID, API_ID(0x0010U), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        /* key initialization */
        cau_aes_key_load(cau_parameter->key, (uint16_t) cau_parameter->key_size, cau_parameter->key_nr);

        /* AES decryption */
        if(CAU_DECRYPT == cau_parameter->alg_dir) {
            /* flush the IN and OUT FIFOs */
            cau_fifo_flush();
            /* initialize the CAU peripheral */
            cau_init(CAU_DECRYPT, CAU_MODE_AES_KEY, CAU_SWAPPING_32BIT);

            /* enable the CAU peripheral */
            cau_enable();

            /* wait until the busy flag is RESET */
            do {
                busystatus = cau_flag_get(CAU_FLAG_BUSY);
                counter++;
            } while((AESBSY_TIMEOUT != counter) && (RESET != busystatus));

            if(RESET != busystatus) {
                ret = ERROR;
            }
        }

        if(SUCCESS == ret) {
            /* initialize the CAU peripheral */
            cau_init(cau_parameter->alg_dir, CAU_MODE_AES_ECB, cau_parameter->swap_mode);

            /* flush the IN and OUT FIFOs */
            cau_fifo_flush();

            /* enable the CAU peripheral */
            cau_enable();
            /* AES calculate process */
            ret = cau_aes_calculate(cau_parameter->input, cau_parameter->in_length, output);
            /* disable the CAU peripheral */
            cau_disable();
        }
    }

    return ret;
}

/*!
    \brief      get the CAU flag status (API_ID(0x0011U))
    \param[in]  flag: CAU flag status
                only one parameter can be selected which is shown as below:
      \arg        CAU_FLAG_INFIFO_EMPTY: input FIFO empty
      \arg        CAU_FLAG_INFIFO_NO_FULL: input FIFO is not full
      \arg        CAU_FLAG_OUTFIFO_NO_EMPTY: output FIFO not empty
      \arg        CAU_FLAG_OUTFIFO_FULL: output FIFO is full
      \arg        CAU_FLAG_BUSY: the CAU core is busy
      \arg        CAU_FLAG_INFIFO: input FIFO flag status
      \arg        CAU_FLAG_OUTFIFO: output FIFO flag status
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus cau_flag_get(uint32_t flag)
{
    uint32_t reg = 0U;
    FlagStatus ret_flag = RESET;

    /* check if the flag is in CAU_STAT1 register */
    if((uint32_t) 1 == (flag >> 31U)) {
        reg = CAU_STAT1;
    } else {
        /* the flag is in CAU_STAT0 register */
        reg = CAU_STAT0;
    }

    /* check the status of the specified CAU flag */
    if((uint32_t) 0 != (reg & flag)) {
        ret_flag = SET;
    }

    return ret_flag;
}

/*!
    \brief      enable the CAU interrupts (API_ID(0x0012U))
    \param[in]  interrupt: specify the CAU interrupt source to be enabled
                one or more parameters can be selected which are shown as below:
      \arg        CAU_INT_INFIFO: input FIFO interrupt
      \arg        CAU_INT_OUTFIFO: output FIFO interrupt
    \param[out] none
    \retval     none
*/
void cau_interrupt_enable(uint32_t interrupt)
{
    /* enable the selected CAU interrupt */
    CAU_INTEN |= interrupt;
}

/*!
    \brief      disable the CAU interrupts (API_ID(0x0013U))
    \param[in]  interrupt: specify the CAU interrupt source to be disabled
                one or more parameters can be selected which are shown as below:
      \arg        CAU_INT_INFIFO: input FIFO interrupt
      \arg        CAU_INT_OUTFIFO: output FIFO interrupt
    \param[out] none
    \retval     none
*/
void cau_interrupt_disable(uint32_t interrupt)
{
    /* disable the selected CAU interrupt */
    CAU_INTEN &= ~(interrupt);
}

/*!
    \brief      get the interrupt flag (API_ID(0x0014U))
    \param[in]  interrupt: CAU interrupt flag
                only one parameter can be selected which is shown as below:
      \arg        CAU_INT_FLAG_INFIFO: input FIFO interrupt
      \arg        CAU_INT_FLAG_OUTFIFO: output FIFO interrupt
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus cau_interrupt_flag_get(uint32_t interrupt)
{
    FlagStatus flag = RESET;

    /* check the status of the specified CAU interrupt */
    if(RESET != (CAU_INTF & interrupt)) {
        flag = SET;
    }

    return flag;
}

/*!
    \brief      get the FMC key setting error flag (API_ID(0x0015U))
    \param[in]  none
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus cau_fmc_key_error_flag_get(void)
{
    FlagStatus flag = RESET;

    /* check the status of the specified CAU interrupt */
    if(RESET != (CAU_ERROR_FLAG & BIT(0))) {
        flag = SET;
    }

    return flag;
}

/*!
    \brief      clear the FMC key setting error flag (API_ID(0x0016U))
    \param[in]  none
    \param[out] none
    \retval     none
*/
void cau_fmc_key_error_flag_clear(void)
{
    CAU_ERROR_FLAG |= BIT(0);
}

static void cau_aes_key_size_config(uint32_t keysize)
{
    switch(keysize) {
    case 128:
        cau_aes_keysize_config(CAU_KEYSIZE_128BIT);
        break;
    case 192:
        cau_aes_keysize_config(CAU_KEYSIZE_192BIT);
        break;
    case 256:
        cau_aes_keysize_config(CAU_KEYSIZE_256BIT);
        break;
    default:
        break;
    }
}

/*!
    \brief      AES mode loads keys into internal register for encryption and decryption (API_ID(0x0017U))
    \param[in]  key: key (in bytes)
    \param[in]  keysize: key size in bits, must be either 128, 192 or 256
    \param[in]  key_nr: key number
                only one parameter can be selected which is shown as below:
      \arg        CAU_KEYNR_K0: select k0(from flash) as key
      \arg        CAU_KEYNR_K1: select k1(from flash) as key
      \arg        CAU_KEYNR_K2: select k2(from flash) as key
      \arg        CAU_KEYNR_K3: select k3(from flash) as key
      \arg        CAU_KEYNR_K4: select k4(register) as key
    \param[out] none
    \retval     ErrStatus: SUCCESS or ERROR
*/
ErrStatus cau_aes_key_load(uint8_t *key, uint16_t keysize, uint32_t key_nr)
{
    cau_key_parameter_struct key_initpara;
    uint32_t key_nr_tmp;

#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(key)) {
        fw_debug_report_err(CAU_MODULE_ID, API_ID(0x0017U), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        /* AES key number config */
        cau_keynr_config(key_nr);

        key_nr_tmp = (key_nr & BITS(25, 27)) >> 25;
        if(key_nr_tmp >= (uint32_t) CAU_KEYNR_FLASH_NUM) {
            /* key structure initialization */
            cau_key_struct_para_init(&key_initpara);
            /* AES key structure parameter config */
            cau_aes_key_config(key, (uint32_t)keysize, &key_initpara);
            /* key initialization */
            cau_key_init(&key_initpara);
        } else {
            cau_aes_key_size_config((uint32_t)keysize);
        }
    }

    return SUCCESS;
}

/*!
    \brief      AES key structure parameter config
    \param[in]  key: key used for AES algorithm
    \param[in]  keysize: length of the key in bits, must be either 128, 192 or 256
    \param[out] cau_key_initpara: key init parameter struct
                  key_0_high: key 0 high
                  key_0_low:  key 0 low
                  key_1_high: key 1 high
                  key_1_low:  key 1 low
                  key_2_high: key 2 high
                  key_2_low:  key 2 low
                  key_3_high: key 3 high
                  key_3_low:  key 3 low
    \retval     none
*/
static void cau_aes_key_config(uint8_t *key, uint32_t keysize, cau_key_parameter_struct *cau_key_initpara)
{
    uint32_t keyaddr = (uint32_t)key;

    switch(keysize) {
    case 128:
        cau_aes_keysize_config(CAU_KEYSIZE_128BIT);
        cau_key_initpara->key_2_high = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_2_low  = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_3_high = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_3_low  = __REV(*(uint32_t *)(keyaddr));
        break;
    case 192:
        cau_aes_keysize_config(CAU_KEYSIZE_192BIT);
        cau_key_initpara->key_1_high = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_1_low  = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_2_high = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_2_low  = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_3_high = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_3_low  = __REV(*(uint32_t *)(keyaddr));
        break;
    case 256:
        cau_aes_keysize_config(CAU_KEYSIZE_256BIT);
        cau_key_initpara->key_0_high = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_0_low  = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_1_high = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_1_low  = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_2_high = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_2_low  = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_3_high = __REV(*(uint32_t *)(keyaddr));
        keyaddr += 4U;
        cau_key_initpara->key_3_low  = __REV(*(uint32_t *)(keyaddr));
        break;
    default:
        break;
    }
}

/*!
    \brief      AES calculate process
    \param[in]  input: pointer to the input buffer
    \param[in]  in_length: length of the input buffer in byte, must be a multiple of 16 bytes
    \param[out]  output: pointer to the returned buffer
    \retval     ErrStatus: SUCCESS or ERROR
*/
static ErrStatus cau_aes_calculate(uint8_t *input, uint32_t in_length, uint8_t *output)
{
    uint32_t inputaddr  = (uint32_t)input;
    uint32_t outputaddr = (uint32_t)output;
    uint32_t i = 0U;
    __IO uint32_t counter = 0U;
    uint32_t busystatus = 0U;
    ErrStatus ret = SUCCESS;

    /* the clock is not enabled or there is no embedded CAU peripheral */
    if(DISABLE == cau_enable_state_get()) {
        ret = ERROR;
    } else {
        for(i = 0U; (i < in_length) && (ERROR != ret); i += BLOCK_DATA_SIZE) {
            /* wait until the IEM flag is set */
            counter = 0U;
            while(RESET == cau_flag_get(CAU_FLAG_INFIFO_EMPTY)) {
                counter++;
                if(FIFO_TIMEOUT == counter) {
                    ret = ERROR;
                    break;
                }
            }

            if(ERROR != ret) {
                /* check if the last input data block */
                if(i + BLOCK_DATA_SIZE > in_length) {
                    /* the last block data number is less than 128bit */
                    uint32_t block_data_temp[4] = {0};

                    /* fill the remaining bits with zero */
                    memcpy(block_data_temp, (uint32_t *)inputaddr, in_length - i);
                    inputaddr = (uint32_t)block_data_temp;
                }

                /* write data to the IN FIFO */
                cau_data_write(*(uint32_t *)(inputaddr));
                inputaddr += 4U;
                cau_data_write(*(uint32_t *)(inputaddr));
                inputaddr += 4U;
                cau_data_write(*(uint32_t *)(inputaddr));
                inputaddr += 4U;
                cau_data_write(*(uint32_t *)(inputaddr));
                inputaddr += 4U;

                /* wait until the complete message has been processed */
                counter = 0U;
                do {
                    busystatus = cau_flag_get(CAU_FLAG_BUSY);
                    counter++;
                } while((AESBSY_TIMEOUT != counter) && (RESET != busystatus));

                if(RESET != busystatus) {
                    ret = ERROR;
                } else {
                    /* read the output block from the output FIFO */
                    *(uint32_t *)(outputaddr) = cau_data_read();
                    outputaddr += 4U;
                    *(uint32_t *)(outputaddr) = cau_data_read();
                    outputaddr += 4U;
                    *(uint32_t *)(outputaddr) = cau_data_read();
                    outputaddr += 4U;
                    *(uint32_t *)(outputaddr) = cau_data_read();
                    outputaddr += 4U;
                }
            }
        }
    }

    return ret;
}

/*!
    \brief      CAU DMA transfer config
    \param[in]  input: pointer to the input data
                in_length: the length of input data
                dma_param: pointer to input and output dma channel param
    \param[out] output: pointer to the returned buffer
    \retval     none
*/
static void cau_fill_data_dma(uint8_t *input_data, uint32_t input_len, dma_struct *dma_param, uint8_t *output_data)
{
    /* enable the CAU DMA interface */
    cau_dma_enable(CAU_DMA_INFIFO | CAU_DMA_OUTFIFO);
    /* ensure CAU_DMAEN write completes before DMA channel configuration */
    __DSB();

    dma_parameter_struct dma_initpara;
    uint32_t dma_periph_in, dma_periph_out, dma_channel_in, dma_channel_out;

    dma_periph_in   = dma_param->in_dma_id;
    dma_periph_out  = dma_param->out_dma_id;
    dma_channel_in  = dma_param->in_channel_id;
    dma_channel_out = dma_param->out_channel_id;

    /* DMA configuration */
    dma_deinit(dma_periph_in, (dma_channel_enum) dma_channel_in);
    dma_struct_para_init(&dma_initpara);
    /* DMA channel1 for CAU_IN configuration */
    dma_initpara.request          = (uint32_t)DMA_REQUEST_CAU_IN;
    dma_initpara.direction        = (uint32_t)DMA_MEMORY_TO_PERIPHERAL;
    dma_initpara.memory_addr      = (uint32_t)input_data;
    dma_initpara.memory_inc       = (uint32_t)DMA_MEMORY_ADDRESS_INCREASE;
    dma_initpara.memory_width     = (uint32_t)DMA_MEMORY_WIDTH_32BIT;
    dma_initpara.number           = (uint32_t)(input_len / BLOCK_DATA_SIZE * BLOCK_DATA_SIZE / 4U);
    dma_initpara.periph_addr      = (uint32_t)(&CAU_DI);
    dma_initpara.periph_inc       = (uint32_t)DMA_PERIPH_ADDRESS_FIXED;
    dma_initpara.periph_width     = (uint32_t)DMA_PERIPHERAL_WIDTH_32BIT;
    dma_initpara.priority         = (uint32_t)DMA_PRIORITY_HIGH;
    dma_init(dma_periph_in, (dma_channel_enum) dma_channel_in, &dma_initpara);
    /* configure DMA mode */
    dma_circulation_disable(dma_periph_in, (dma_channel_enum) dma_channel_in);
    dma_memory_to_memory_disable(dma_periph_in, (dma_channel_enum) dma_channel_in);

    /* DMA channel0 for CAU_OUT configuration */
    dma_deinit(dma_periph_out, (dma_channel_enum) dma_channel_out);
    dma_initpara.request         = (uint32_t)DMA_REQUEST_CAU_OUT;
    dma_initpara.direction       = (uint32_t)DMA_PERIPHERAL_TO_MEMORY;
    dma_initpara.memory_addr     = (uint32_t)output_data;
    dma_initpara.memory_inc      = (uint32_t)DMA_MEMORY_ADDRESS_INCREASE;
    dma_initpara.memory_width    = (uint32_t)DMA_MEMORY_WIDTH_32BIT;
    dma_initpara.number          = (uint32_t)(input_len / BLOCK_DATA_SIZE * BLOCK_DATA_SIZE / 4U);
    dma_initpara.periph_addr     = (uint32_t)(&CAU_DO);
    dma_initpara.periph_inc      = (uint32_t)DMA_PERIPH_ADDRESS_FIXED;
    dma_initpara.periph_width    = (uint32_t)DMA_PERIPHERAL_WIDTH_32BIT;
    dma_initpara.priority        = (uint32_t)DMA_PRIORITY_HIGH;
    dma_init(dma_periph_out, (dma_channel_enum) dma_channel_out, &dma_initpara);
    /* configure DMA mode */
    dma_circulation_disable(dma_periph_out, (dma_channel_enum) dma_channel_out);
    dma_memory_to_memory_disable(dma_periph_out, (dma_channel_enum) dma_channel_out);

    /* ensure DMA configuration completes before enabling channels */
    __DSB();
    
    /* enable DMA transfer: OUT channel first to avoid race on E53x high-speed CPU */
    dma_channel_enable(dma_periph_out, (dma_channel_enum) dma_channel_out);
    dma_channel_enable(dma_periph_in, (dma_channel_enum) dma_channel_in);

    /* wait until the last transfer from OUT FIFO */
    __IO uint32_t dma_timeout = 0U;
    while(!dma_flag_get(dma_periph_out, (dma_channel_enum) dma_channel_out, DMA_FLAG_FTF)) {
        dma_timeout++;
        if(DMA_TIMEOUT == dma_timeout) {
            /* DMA transfer timeout error */
            break;
        }
    }
    
    /* wait until CAU finishes processing the last block */
    __IO uint32_t busy_timeout = 0U;
    while(RESET != cau_flag_get(CAU_FLAG_BUSY)) {
        busy_timeout++;
        if(AESBSY_TIMEOUT == busy_timeout) {
            /* CAU busy timeout error */
            break;
        }
    }
    
    /* cleanup after DMA transfer */
    dma_channel_disable(dma_periph_in, (dma_channel_enum) dma_channel_in);
    dma_channel_disable(dma_periph_out, (dma_channel_enum) dma_channel_out);
    dma_flag_clear(dma_periph_in, (dma_channel_enum) dma_channel_in, DMA_FLAG_FTF);
    dma_flag_clear(dma_periph_out, (dma_channel_enum) dma_channel_out, DMA_FLAG_FTF);
    cau_dma_disable(CAU_DMA_INFIFO | CAU_DMA_OUTFIFO);
}

/*!
    \brief      The internal interface of encrypt and decrypt using AES in ECB mode by DMA
    \param[in]  input: pointer to the input data
                in_length: the length of input data
                dma_param: pointer to input and output dma channel param
    \param[out] output: pointer to the returned buffer
    \retval     ErrStatus: SUCCESS or ERROR
*/
static ErrStatus cau_aes_calculate_dma(uint8_t *input, uint32_t in_length, dma_struct *dma_param, uint8_t *output)
{
    uint32_t inputaddr  = (uint32_t)input;
    uint32_t outputaddr = (uint32_t)output;
    uint32_t i = 0U;
    __IO uint32_t counter = 0U;
    uint32_t busystatus = 0U;
    ErrStatus ret = SUCCESS;

    /* the clock is not enabled or there is no embedded CAU peripheral */
    if(DISABLE == cau_enable_state_get()) {
        ret = ERROR;
    } else {
        /* transfer data using DMA */
        cau_fill_data_dma(input, in_length, dma_param, output);

        /* move pointers to remaining data after DMA transfer and update length */
        inputaddr += (in_length / BLOCK_DATA_SIZE * BLOCK_DATA_SIZE);
        outputaddr += (in_length / BLOCK_DATA_SIZE * BLOCK_DATA_SIZE);
        in_length = in_length % BLOCK_DATA_SIZE;

        for(i = 0U; (i < in_length) && (ERROR != ret); i += BLOCK_DATA_SIZE) {
            /* wait until the IEM flag is set */
            counter = 0U;
            while(RESET == cau_flag_get(CAU_FLAG_INFIFO_EMPTY)) {
                counter++;
                if(FIFO_TIMEOUT == counter) {
                    ret = ERROR;
                    break;
                }
            }
            if(ERROR != ret) {
                /* check if the last input data block */
                if(i + BLOCK_DATA_SIZE > in_length) {
                    /* the last block data number is less than 128bit */
                    uint32_t block_data_temp[4] = {0};

                    /* fill the remaining bits with zero */
                    memcpy(block_data_temp, (uint32_t *)inputaddr, in_length - i);
                    inputaddr = (uint32_t)block_data_temp;
                }

                /* write data to the IN FIFO */
                cau_data_write(*(uint32_t *)(inputaddr));
                inputaddr += 4U;
                cau_data_write(*(uint32_t *)(inputaddr));
                inputaddr += 4U;
                cau_data_write(*(uint32_t *)(inputaddr));
                inputaddr += 4U;
                cau_data_write(*(uint32_t *)(inputaddr));
                inputaddr += 4U;

                /* wait until the complete message has been processed */
                counter = 0U;
                do {
                    busystatus = cau_flag_get(CAU_FLAG_BUSY);
                    counter++;
                } while((AESBSY_TIMEOUT != counter) && (RESET != busystatus));

                if(RESET != busystatus) {
                    ret = ERROR;
                } else {
                    /* read the output block from the output FIFO */
                    *(uint32_t *)(outputaddr) = cau_data_read();
                    outputaddr += 4U;
                    *(uint32_t *)(outputaddr) = cau_data_read();
                    outputaddr += 4U;
                    *(uint32_t *)(outputaddr) = cau_data_read();
                    outputaddr += 4U;
                    *(uint32_t *)(outputaddr) = cau_data_read();
                    outputaddr += 4U;
                }
            }
        }
    }

    return ret;
}

/*!
    \brief      Initialize the key, mode, direction, and other parameters of the CAU.
    \param[in]  cau_parameter: pointer to the input param structure
    \param[out] NA
    \retval     ErrStatus: SUCCESS or ERROR
*/
static ErrStatus cau_aes_ecb_init(cau_parameter_struct *cau_parameter)
{
    __IO uint32_t counter = 0U;
    uint32_t busystatus = 0U;
    ErrStatus ret = SUCCESS;

    /* key initialization */
    cau_aes_key_load(cau_parameter->key, (uint16_t)cau_parameter->key_size, cau_parameter->key_nr);

    /* AES decryption */
    if(CAU_DECRYPT == cau_parameter->alg_dir) {
        /* flush the IN and OUT FIFOs */
        cau_fifo_flush();
        /* ensure flush completes before proceeding */
        __DSB();
        /* initialize the CAU peripheral */
        cau_init(CAU_DECRYPT, CAU_MODE_AES_KEY, CAU_SWAPPING_32BIT);

        /* enable the CAU peripheral */
        cau_enable();

        /* wait until the busy flag is RESET */
        do {
            busystatus = cau_flag_get(CAU_FLAG_BUSY);
            counter++;
        } while((AESBSY_TIMEOUT != counter) && (RESET != busystatus));

        if(RESET != busystatus) {
            ret = ERROR;
        } else {
            /* disable CAU before reconfiguring CTL register */
            cau_disable();
            /* ensure write completes before next operation */
            __DSB();
        }
    }

    if(SUCCESS == ret) {
        /* initialize the CAU peripheral */
        cau_init(cau_parameter->alg_dir, CAU_MODE_AES_ECB, cau_parameter->swap_mode);

        /* flush the IN and OUT FIFOs after initialization */
        cau_fifo_flush();
        /* ensure flush completes before proceeding */
        __DSB();
    }

    return ret;
}

/*!
    \brief      encrypt and decrypt using AES in ECB mode by DMA (API_ID(0x0018U))
    \param[in]  cau_parameter: pointer to the input param structure
    \param[in]  dma_param: pointer to input and output dma channel param
    \param[out] output: pointer to the returned buffer
    \retval     ErrStatus: SUCCESS or ERROR
*/
ErrStatus cau_aes_ecb_dma(cau_parameter_struct *cau_parameter, dma_struct *dma_param, uint8_t *output)
{
    ErrStatus ret = ERROR;

#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(cau_parameter)) {
        fw_debug_report_err(CAU_MODULE_ID, API_ID(0x0018U), ERR_PARAM_POINTER);
    } else if(NOT_VALID_POINTER(dma_param)) {
        fw_debug_report_err(CAU_MODULE_ID, API_ID(0x0018U), ERR_PARAM_POINTER);
    } else if(NOT_VALID_POINTER(output)) {
        fw_debug_report_err(CAU_MODULE_ID, API_ID(0x0018U), ERR_PARAM_POINTER);
    } else
#endif /* FW_DEBUG_ERR_REPORT */
    {
        cau_aes_ecb_init(cau_parameter);

        /* enable the CAU peripheral */
        cau_enable();
        /* ensure CAUEN write propagates before accessing DMA interface */
        __DSB();

        /* AES calculate process */
        ret = cau_aes_calculate_dma(cau_parameter->input, cau_parameter->in_length, dma_param, output);

        /* disable the CAU peripheral */
        cau_disable();
    }

    return ret;
}
