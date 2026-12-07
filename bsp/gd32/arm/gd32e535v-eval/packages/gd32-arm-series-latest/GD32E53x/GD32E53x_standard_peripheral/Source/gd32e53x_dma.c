/*!
    \file    gd32e53x_dma.c
    \brief   DMA driver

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

#include "gd32e53x_dma.h"

/* DMAMUX register bit offset */
#define RM_CHXCFG_NBR_OFFSET       ((uint32_t)0x00000013U)               /*!< bit offset of NBR in DMAMUX_RM_CHXCFG */
#define RG_CHXCFG_NBRG_OFFSET      ((uint32_t)0x00000013U)               /*!< bit offset of NBRG in DMAMUX_RG_CHXCFG */

/*!
    \brief      deinitialize DMA a channel registers (API_ID(0x0001U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel is deinitialized
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_deinit(uint32_t dma_periph, dma_channel_enum channelx)
{
    /* disable DMA a channel */
    DMA_CHCTL0(dma_periph, channelx) &= ~DMA_CHXCTL0_CHEN;

    /* reset DMA channel registers */
    DMA_CHCTL0(dma_periph, channelx)    = DMA_CHCTL0_RESET_VALUE;
    DMA_CHCNT(dma_periph, channelx)     = DMA_CHCNT_RESET_VALUE;
    DMA_CHPADDR(dma_periph, channelx)   = DMA_CHPADDR_RESET_VALUE;
    DMA_CHMADDR(dma_periph, channelx)   = DMA_CHMADDR_RESET_VALUE;
    DMA_CHLADDR(dma_periph, channelx)   = DMA_CHLADDR_RESET_VALUE;
    DMA_CHBCNT(dma_periph, channelx)    = DMA_CHBCNT_RESET_VALUE;
    DMA_CHPABOFS(dma_periph, channelx)  = DMA_CHPABOFS_RESET_VALUE;
    DMA_CHMABOFS(dma_periph, channelx)  = DMA_CHMABOFS_RESET_VALUE;
    DMA_CHCTL1(dma_periph, channelx)    = DMA_CHCTL1_RESET_VALUE;

    if(DMA_CH0 == channelx) {
        DMA_CH0PAOFS(dma_periph) = DMA_CH0PAOFS_RESET_VALUE;
        DMA_CH0MAOFS(dma_periph) = DMA_CH0MAOFS_RESET_VALUE;
    }

    if(DMA_CH6 == channelx) {
        DMA_INTC1(dma_periph) |= DMA_FLAG_ADD(DMA_CHINTF_RESET_VALUE, channelx - DMA_CH6);
    } else {
        DMA_INTC0(dma_periph) |= DMA_FLAG_ADD(DMA_CHINTF_RESET_VALUE, channelx);
    }
}

/*!
    \brief      initialize the parameters of DMA struct with the default values (API_ID(0x0002U))
    \param[in]  init_struct: the initialization data needed to initialize DMA channel
    \param[out] none
    \retval     none
*/
void dma_struct_para_init(dma_parameter_struct *init_struct)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(init_struct)) {
        fw_debug_report_err(DMA_MODULE_ID, API_ID(0x0002U), ERR_PARAM_POINTER);
    } else
#endif
    {
        /* set the DMA struct with the default values */
        init_struct->request                  = DMA_REQUEST_M2M;
        init_struct->trans_mode               = DMA_TRANSMD_ONE_DATA;
        init_struct->periph_addr              = 0U;
        init_struct->periph_width             = 0U;
        init_struct->periph_inc               = DMA_PERIPH_ADDRESS_FIXED;
        init_struct->memory_addr              = 0U;
        init_struct->memory_width             = 0U;
        init_struct->memory_inc               = DMA_MEMORY_ADDRESS_FIXED;
        init_struct->direction                = DMA_PERIPHERAL_TO_MEMORY;
        init_struct->circular_mode            = DMA_CIRCULAR_MODE_DISABLE;
        init_struct->number                   = 0U;
        init_struct->priority                 = DMA_PRIORITY_LOW;
        init_struct->preemption               = DMA_PREEMPT_DISABLE;
        init_struct->periph_addr_offset       = 0;
        init_struct->memory_addr_offset       = 0;
        init_struct->repeat_area_sel          = DMA_NO_REPEAT_AREA;
        init_struct->periph_repeat_area       = 0U;
        init_struct->memory_repeat_area       = 0U;
        init_struct->block_num                = 0U;
        init_struct->periph_block_offset      = 0;
        init_struct->memory_block_offset      = 0;
        init_struct->auto_link                = DMA_ALINK_DISABLE;
        init_struct->link_addr                = 0U;
    }
}

/*!
    \brief      initialize DMA channel (API_ID(0x0003U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel is initialized
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  init_struct: the data needed to initialize DMA channel
                  request: DMA_REQUEST_x x is the type of request
                  trans_mode: DMA_TRANSMD_ONE_DATA, DMA_TRANSMD_ALL_DATA, DMA_TRANSMD_ONE_LINK_LIST, DMA_TRANSMD_ALL_LINK_LIST
                  periph_addr: peripheral base address
                  periph_width: DMA_PERIPHERAL_WIDTH_8BIT, DMA_PERIPHERAL_WIDTH_16BIT, DMA_PERIPHERAL_WIDTH_32BIT
                  periph_inc: DMA_PERIPH_ADDRESS_FIXED,DMA_PERIPH_ADDRESS_INCREASE,DMA_PERIPH_ADDRESS_DECREASE,DMA_PERIPH_ADDRESS_OFFSET
                  memory_addr: memory base address
                  memory_width: DMA_MEMORY_WIDTH_8BIT, DMA_MEMORY_WIDTH_16BIT, DMA_MEMORY_WIDTH_32BIT
                  memory_inc: DMA_MEMORY_ADDRESS_FIXED,DMA_MEMORY_ADDRESS_INCREASE,DMA_MEMORY_ADDRESS_DECREASE,DMA_MEMORY_ADDRESS_OFFSET
                  direction: DMA_PERIPHERAL_TO_MEMORY, DMA_MEMORY_TO_PERIPHERAL
                  circular_mode: DMA_CIRCULAR_MODE_ENABLE,DMA_CIRCULAR_MODE_DISABLE
                  number: the number of remaining data to be transferred by the DMA
                  priority: DMA_PRIORITY_LOW, DMA_PRIORITY_MEDIUM, DMA_PRIORITY_HIGH, DMA_PRIORITY_ULTRA_HIGH
                  preemption: DMA_PREEMPT_DISABLE, DMA_PREEMPT_ENABLE
                  periph_addr_offset: peripheral address offset value for channel 0
                  memory_addr_offset: memory address offset value for channel 0
                  repeat_area_sel: DMA_NO_REPEAT_AREA, DMA_PERIPH_AREA_REPEAT, DMA_MEMORY_AREA_REPEAT, DMA_PERIPH_MEMORY_AREA_REPEAT
                  periph_repeat_area: peripheral address repeat area size
                  memory_repeat_area: memory address repeat area size
                  block_num: the block number of DMA transfer
                  periph_block_offset: peripheral block offset
                  memory_block_offset: memory block offset
                  auto_link: DMA_ALINK_DISABLE, DMA_ALINK_ENABLE
                  link_addr: the descriptor address in link-list mode
    \param[out] none
    \retval     none
*/
void dma_init(uint32_t dma_periph, dma_channel_enum channelx, dma_parameter_struct *init_struct)
{
    uint32_t ctl0, ctl1;

    /* disable DMA channel first */
    DMA_CHCTL0(dma_periph, channelx) &= ~DMA_CHXCTL0_CHEN;

    /* configure peripheral base address */
    DMA_CHPADDR(dma_periph, channelx) = init_struct->periph_addr;
    /* configure memory base address */
    DMA_CHMADDR(dma_periph, channelx) = init_struct->memory_addr;

    /* configure peripheral offset address (only for channel 0) */
    if(DMA_CH0 == channelx) {
        DMA_CH0PAOFS(dma_periph) = (uint32_t)init_struct->periph_addr_offset;
        DMA_CH0MAOFS(dma_periph) = (uint32_t)init_struct->memory_addr_offset;
    }

    /* configure the number of remaining data to be transferred */
    DMA_CHCNT(dma_periph, channelx) = ((init_struct->number & DMA_CHXCNT_CNT) |
                                       (init_struct->repeat_area_sel & DMA_CHXCNT_RASEL) |
                                       (init_struct->periph_repeat_area & DMA_CHXCNT_RAPA) |
                                       (init_struct->memory_repeat_area & DMA_CHXCNT_RAMA));

    /* configure the number of blocks to be transferred */
    DMA_CHBCNT(dma_periph, channelx) = init_struct->block_num & DMA_CHXBCNT_BCNT;

    /* configure the link address */
    DMA_CHLADDR(dma_periph, channelx) = init_struct->link_addr;

    /* configure peripheral transfer width, memory transfer width, channel priority, etc. */
    ctl1 = ((init_struct->auto_link & DMA_CHXCTL1_ALINK) |
            (init_struct->trans_mode & DMA_CHXCTL1_TRANSMOD) |
            (init_struct->periph_inc & DMA_CHXCTL1_PNAGA) |
            (init_struct->memory_inc & DMA_CHXCTL1_MNAGA) |
            (init_struct->periph_width & DMA_CHXCTL1_PWIDTH) |
            (init_struct->memory_width & DMA_CHXCTL1_MWIDTH) |
            (init_struct->priority & DMA_CHXCTL1_PRIO) |
            (init_struct->preemption & DMA_CHXCTL1_PREN) |
            (init_struct->direction & DMA_CHXCTL1_DIR));
    if(DMA_REQUEST_M2M == init_struct->request) {
        ctl1 |= DMA_CHXCTL1_M2M;
    }
    DMA_CHCTL1(dma_periph, channelx) = ctl1;

    /* configure block offset enable */
    ctl0 = DMA_CHCTL0(dma_periph, channelx);
    ctl0 &= ~(DMA_CHXCTL0_BOFSPEN | DMA_CHXCTL0_BOFSMEN);
    if(0 != init_struct->periph_block_offset) {
        ctl0 |= DMA_CHXCTL0_BOFSPEN;
        DMA_CHPABOFS(dma_periph, channelx) = (uint32_t)init_struct->periph_block_offset & DMA_CHXPABOFS_PABOFS;
    }
    if(0 != init_struct->memory_block_offset) {
        ctl0 |= DMA_CHXCTL0_BOFSMEN;
        DMA_CHMABOFS(dma_periph, channelx) = (uint32_t)init_struct->memory_block_offset & DMA_CHXMABOFS_MABOFS;
    }
    ctl0 |= (init_struct->circular_mode & DMA_CHXCTL0_CMEN);
    DMA_CHCTL0(dma_periph, channelx) = ctl0;

    /* Configure DMAMUX request multiplexer */
    if(DMA0 == dma_periph) {
        DMAMUX_RM_CHXCFG(channelx) &= ~DMAMUX_RM_CHXCFG_MUXID;
        DMAMUX_RM_CHXCFG(channelx) |= init_struct->request;
    } else {
        DMAMUX_RM_CHXCFG((uint32_t)channelx + 7U) &= ~DMAMUX_RM_CHXCFG_MUXID;
        DMAMUX_RM_CHXCFG((uint32_t)channelx + 7U) |= init_struct->request;
    }
}

/*!
    \brief      enable DMA circulation mode (API_ID(0x0004U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_circulation_enable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL0(dma_periph, channelx) |= DMA_CHXCTL0_CMEN;
}

/*!
    \brief      disable DMA circulation mode (API_ID(0x0005U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_circulation_disable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL0(dma_periph, channelx) &= ~DMA_CHXCTL0_CMEN;
}

/*!
    \brief      enable memory to memory mode (API_ID(0x0006U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_memory_to_memory_enable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL1(dma_periph, channelx) |= DMA_CHXCTL1_M2M;
}

/*!
    \brief      disable memory to memory mode (API_ID(0x0007U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_memory_to_memory_disable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL1(dma_periph, channelx) &= ~DMA_CHXCTL1_M2M;
}

/*!
    \brief      enable DMA channel (API_ID(0x0008U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_channel_enable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL0(dma_periph, channelx) |= DMA_CHXCTL0_CHEN;
}

/*!
    \brief      disable DMA channel (API_ID(0x0009U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_channel_disable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL0(dma_periph, channelx) &= ~DMA_CHXCTL0_CHEN;
}

/*!
    \brief      set DMA peripheral base address (API_ID(0x000AU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to set peripheral base address
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  address: peripheral base address
    \param[out] none
    \retval     none
*/
void dma_periph_address_config(uint32_t dma_periph, dma_channel_enum channelx, uint32_t address)
{
    DMA_CHPADDR(dma_periph, channelx) = address;
}

/*!
    \brief      set DMA memory base address (API_ID(0x000BU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to set memory base address
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  address: memory base address
    \param[out] none
    \retval     none
*/
void dma_memory_address_config(uint32_t dma_periph, dma_channel_enum channelx, uint32_t address)
{
    DMA_CHMADDR(dma_periph, channelx) = address;
}

/*!
    \brief      set the number of remaining data to be transferred by the DMA (API_ID(0x000CU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to set number
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  number: the number of remaining data to be transferred by the DMA
    \param[out] none
    \retval     none
*/
void dma_transfer_number_config(uint32_t dma_periph, dma_channel_enum channelx, uint32_t number)
{
    uint32_t reg = DMA_CHCNT(dma_periph, channelx);
    reg &= ~DMA_CHXCNT_CNT;
    reg |= (number & DMA_CHXCNT_CNT);
    DMA_CHCNT(dma_periph, channelx) = reg;
}

/*!
    \brief      get the number of remaining data to be transferred by the DMA (API_ID(0x000DU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to set number
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     uint32_t: the number of remaining data to be transferred by the DMA
*/
uint32_t dma_transfer_number_get(uint32_t dma_periph, dma_channel_enum channelx)
{
    return (uint32_t)(DMA_CHCNT(dma_periph, channelx) & DMA_CHXCNT_CNT);
}

/*!
    \brief      configure priority level of DMA channel (API_ID(0x000EU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  priority: priority Level of this channel
                only one parameter can be selected which is shown as below:
      \arg        DMA_PRIORITY_LOW: low priority
      \arg        DMA_PRIORITY_MEDIUM: medium priority
      \arg        DMA_PRIORITY_HIGH: high priority
      \arg        DMA_PRIORITY_ULTRA_HIGH: ultra high priority
    \param[out] none
    \retval     none
*/
void dma_priority_config(uint32_t dma_periph, dma_channel_enum channelx, uint32_t priority)
{
    uint32_t ctl;

    /* acquire DMA_CHxCTL register */
    ctl = DMA_CHCTL1(dma_periph, channelx);
    /* assign register */
    ctl &= ~DMA_CHXCTL1_PRIO;
    ctl |= (priority & DMA_CHXCTL1_PRIO);
    DMA_CHCTL1(dma_periph, channelx) = ctl;
}

/*!
    \brief      configure transfer data size of memory (API_ID(0x000FU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  mwidth: transfer data width of memory
                only one parameter can be selected which is shown as below:
      \arg        DMA_MEMORY_WIDTH_8BIT: transfer data width of memory is 8-bit
      \arg        DMA_MEMORY_WIDTH_16BIT: transfer data width of memory is 16-bit
      \arg        DMA_MEMORY_WIDTH_32BIT: transfer data width of memory is 32-bit
    \param[out] none
    \retval     none
*/
void dma_memory_width_config(uint32_t dma_periph, dma_channel_enum channelx, uint32_t mwidth)
{
    uint32_t ctl;

    /* acquire DMA_CHxCTL register */
    ctl = DMA_CHCTL1(dma_periph, channelx);
    /* assign register */
    ctl &= ~DMA_CHXCTL1_MWIDTH;
    ctl |= (mwidth & DMA_CHXCTL1_MWIDTH);
    DMA_CHCTL1(dma_periph, channelx) = ctl;
}

/*!
    \brief      configure transfer data size of peripheral (API_ID(0x0010U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  pwidth: transfer data width of peripheral
                only one parameter can be selected which is shown as below:
      \arg        DMA_PERIPHERAL_WIDTH_8BIT: transfer data width of peripheral is 8-bit
      \arg        DMA_PERIPHERAL_WIDTH_16BIT: transfer data width of peripheral is 16-bit
      \arg        DMA_PERIPHERAL_WIDTH_32BIT: transfer data width of peripheral is 32-bit
    \param[out] none
    \retval     none
*/
void dma_periph_width_config(uint32_t dma_periph, dma_channel_enum channelx, uint32_t pwidth)
{
    uint32_t ctl;

    /* acquire DMA_CHxCTL register */
    ctl = DMA_CHCTL1(dma_periph, channelx);
    /* assign register */
    ctl &= ~DMA_CHXCTL1_PWIDTH;
    ctl |= (pwidth & DMA_CHXCTL1_PWIDTH);
    DMA_CHCTL1(dma_periph, channelx) = ctl;
}

/*!
    \brief      enable next address increment algorithm of memory (API_ID(0x0011U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_memory_increase_enable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL1(dma_periph, channelx) &= ~DMA_CHXCTL1_MNAGA;
    DMA_CHCTL1(dma_periph, channelx) |= DMA_MEMORY_ADDRESS_INCREASE;
}

/*!
    \brief      disable next address increment algorithm of memory (API_ID(0x0012U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_memory_increase_disable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL1(dma_periph, channelx) &= ~DMA_CHXCTL1_MNAGA;
    DMA_CHCTL1(dma_periph, channelx) |= DMA_MEMORY_ADDRESS_FIXED;
}

/*!
    \brief      enable next address increment algorithm of peripheral (API_ID(0x0013U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_periph_increase_enable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL1(dma_periph, channelx) &= ~DMA_CHXCTL1_PNAGA;
    DMA_CHCTL1(dma_periph, channelx) |= DMA_PERIPH_ADDRESS_INCREASE;
}

/*!
    \brief      disable next address increment algorithm of peripheral (API_ID(0x0014U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_periph_increase_disable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL1(dma_periph, channelx) &= ~DMA_CHXCTL1_PNAGA;
    DMA_CHCTL1(dma_periph, channelx) |= DMA_PERIPH_ADDRESS_FIXED;
}

/*!
    \brief      configure the direction of data transfer on the channel (API_ID(0x0015U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  direction: specify the direction of data transfer
                only one parameter can be selected which is shown as below:
      \arg        DMA_PERIPHERAL_TO_MEMORY: read from peripheral and write to memory
      \arg        DMA_MEMORY_TO_PERIPHERAL: read from memory and write to peripheral
    \param[out] none
    \retval     none
*/
void dma_transfer_direction_config(uint32_t dma_periph, dma_channel_enum channelx, uint32_t direction)
{
    if(DMA_PERIPHERAL_TO_MEMORY == direction) {
        DMA_CHCTL1(dma_periph, channelx) &= ~DMA_CHXCTL1_DIR;
    } else {
        DMA_CHCTL1(dma_periph, channelx) |= DMA_CHXCTL1_DIR;
    }
}

/*!
   \brief      enable DMA transfer preemption (API_ID(0x0016U))
   \param[in]  dma_periph: DMAx(x=0,1)
     \arg        DMAx(x=0,1)
   \param[in]  channelx: specify which DMA channel to enable transfer preemption
               only one parameter can be selected which is shown as below:
     \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
   \param[out] none
   \retval     none
*/
void dma_transfer_preemption_enable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL1(dma_periph, channelx) |= DMA_CHXCTL1_PREN;
}

/*!
    \brief      disable DMA transfer preemption (API_ID(0x0017U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to disable transfer preemption
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_transfer_preemption_disable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL1(dma_periph, channelx) &= ~DMA_CHXCTL1_PREN;
}

/*!
    \brief      configure the DMA next peripheral address generation algorithm (API_ID(0x0018U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to configure
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  generation_mode: the next peripheral address generation algorithm
                only one parameter can be selected which is shown as below:
      \arg        DMA_PERIPH_ADDRESS_FIXED: peripheral address fixed
      \arg        DMA_PERIPH_ADDRESS_INCREASE: peripheral address increase
      \arg        DMA_PERIPH_ADDRESS_DECREASE: peripheral address decrease
      \arg        DMA_PERIPH_ADDRESS_OFFSET: peripheral address offset
    \param[out] none
    \retval     none
*/
void dma_periph_address_generation_algorithm_config(uint32_t dma_periph, dma_channel_enum channelx, uint32_t generation_mode)
{
    DMA_CHCTL1(dma_periph, channelx) &= ~DMA_CHXCTL1_PNAGA;
    DMA_CHCTL1(dma_periph, channelx) |= (generation_mode & DMA_CHXCTL1_PNAGA);
}

/*!
    \brief      configure the DMA next memory address generation algorithm (API_ID(0x0019U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to configure
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  generation_mode: the next memory address generation algorithm
                only one parameter can be selected which is shown as below:
      \arg        DMA_MEMORY_ADDRESS_FIXED: memory address fixed
      \arg        DMA_MEMORY_ADDRESS_INCREASE: memory address increase
      \arg        DMA_MEMORY_ADDRESS_DECREASE: memory address decrease
      \arg        DMA_MEMORY_ADDRESS_OFFSET: memory address offset
    \param[out] none
    \retval     none
*/
void dma_memory_address_generation_algorithm_config(uint32_t dma_periph, dma_channel_enum channelx, uint32_t generation_mode)
{
    DMA_CHCTL1(dma_periph, channelx) &= ~DMA_CHXCTL1_MNAGA;
    DMA_CHCTL1(dma_periph, channelx) |= (generation_mode & DMA_CHXCTL1_MNAGA);
}

/*!
    \brief      configure the DMA transfer mode (API_ID(0x001AU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to configure
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  mode: the DMA transfer mode
                only one parameter can be selected which is shown as below:
      \arg        DMA_TRANSMD_ONE_DATA: one request triggers one data transfer
      \arg        DMA_TRANSMD_ALL_DATA: one request triggers all data transfer at DMA_CHxCNT
      \arg        DMA_TRANSMD_ONE_LINK_LIST: one request triggers one link-list descriptor transfer
      \arg        DMA_TRANSMD_ALL_LINK_LIST: one request triggers all link-list descriptors transfer
    \param[out] none
    \retval     none
*/
void dma_transfer_mode_config(uint32_t dma_periph, dma_channel_enum channelx, uint32_t mode)
{
    DMA_CHCTL1(dma_periph, channelx) &= ~DMA_CHXCTL1_TRANSMOD;
    DMA_CHCTL1(dma_periph, channelx) |= (mode & DMA_CHXCTL1_TRANSMOD);
}

/*!
    \brief      enable automatic flip to next descriptor (API_ID(0x001BU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to enable auto flip descriptor
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_auto_flip_descriptor_enable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL1(dma_periph, channelx) |= DMA_CHXCTL1_ALINK;
}

/*!
    \brief      enable DMA block offset of peripheral (API_ID(0x001CU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to enable DMA block offset of peripheral
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_periph_block_offset_enable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL0(dma_periph, channelx) |= DMA_CHXCTL0_BOFSPEN;
}

/*!
    \brief      disable DMA block offset of peripheral (API_ID(0x001DU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to disable DMA block offset of peripheral
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_periph_block_offset_disable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL0(dma_periph, channelx) &= ~DMA_CHXCTL0_BOFSPEN;
}

/*!
    \brief      enable DMA block offset of memory (API_ID(0x001EU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to enable DMA block offset of memory
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_memory_block_offset_enable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL0(dma_periph, channelx) |= DMA_CHXCTL0_BOFSMEN;
}

/*!
    \brief      disable DMA block offset of memory (API_ID(0x001FU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to disable DMA block offset of memory
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[out] none
    \retval     none
*/
void dma_memory_block_offset_disable(uint32_t dma_periph, dma_channel_enum channelx)
{
    DMA_CHCTL0(dma_periph, channelx) &= ~DMA_CHXCTL0_BOFSMEN;
}

/*!
    \brief      configure DMA channel 0 peripheral address offset value (API_ID(0x0020U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  offset: the peripheral address offset value -16MB~+16MB
    \param[out] none
    \retval     none
*/
void dma_channel_0_periph_addr_offset_config(uint32_t dma_periph, int32_t offset)
{
    /* config dma channel 0 peripheral address offset value */
    DMA_CH0PAOFS(dma_periph) = (uint32_t)offset & DMA_CHXPADDR_PADDR;
}

/*!
    \brief      configure DMA channel 0 memory address offset value (API_ID(0x0021U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  offset: the memory address offset value -16MB~+16MB
    \param[out] none
    \retval     none
*/
void dma_channel_0_memory_addr_offset_config(uint32_t dma_periph, int32_t offset)
{
    /* config dma channel 0 memory address offset value */
    DMA_CH0MAOFS(dma_periph) = (uint32_t)offset & DMA_CH0MAOFS_MAOFS;
}

/*!
    \brief      configure DMA block counter value (API_ID(0x0022U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to configure
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  block_counter: the block counter value
    \param[out] none
    \retval     none
*/
void dma_block_counter_config(uint32_t dma_periph, dma_channel_enum channelx, uint16_t block_counter)
{
    DMA_CHBCNT(dma_periph, channelx) = (uint32_t)block_counter & DMA_CHXBCNT_BCNT;
}

/*!
    \brief      configure DMA peripheral block offset value (API_ID(0x0023U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to configure
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  offset: the peripheral block offset value -16MB~+16MB
    \param[out] none
    \retval     none
*/
void dma_periph_block_offset_config(uint32_t dma_periph, dma_channel_enum channelx, int32_t offset)
{
    DMA_CHPABOFS(dma_periph, channelx) = (uint32_t)offset & DMA_CHXPABOFS_PABOFS;
}

/*!
    \brief      configure DMA memory block offset value (API_ID(0x0024U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to configure
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  offset: the memory block offset value -16MB~+16MB
    \param[out] none
    \retval     none
*/
void dma_memory_block_offset_config(uint32_t dma_periph, dma_channel_enum channelx, int32_t offset)
{
    DMA_CHMABOFS(dma_periph, channelx) = (uint32_t)offset & DMA_CHXMABOFS_MABOFS;
}

/*!
    \brief      enable DMA repeat area mode (API_ID(0x0025U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to enable repeat area mode
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  mode: the repeat area mode
                only one parameter can be selected which is shown as below:
      \arg        DMA_NO_REPEAT_AREA: no repeat area mode
      \arg        DMA_PERIPH_AREA_REPEAT: peripheral address repeat area mode
      \arg        DMA_MEMORY_AREA_REPEAT: memory address repeat area mode
      \arg        DMA_PERIPH_MEMORY_AREA_REPEAT: peripheral and memory address repeat area mode
    \param[out] none
    \retval     none
*/
void dma_repeat_area_mode_enable(uint32_t dma_periph, dma_channel_enum channelx, uint32_t mode)
{
    DMA_CHCNT(dma_periph, channelx) &= ~DMA_CHXCNT_RASEL;
    DMA_CHCNT(dma_periph, channelx) |= (mode & DMA_CHXCNT_RASEL);
}

/*!
    \brief      configure DMA peripheral address repeat area size (API_ID(0x0026U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to configure
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  size: the repeat area size(size=0~27,corresponding to 0,2,4,~128M bytes)
    \param[out] none
    \retval     none
*/
void dma_periph_repeat_area_size_config(uint32_t dma_periph, dma_channel_enum channelx, uint32_t size)
{
    DMA_CHCNT(dma_periph, channelx) &= ~DMA_CHXCNT_RAPA;
    DMA_CHCNT(dma_periph, channelx) |= (DMA_CHXCNT_RAPA & ((uint32_t)(size) << 21));
}

/*!
    \brief      configure DMA memory address repeat area size (API_ID(0x0027U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to configure
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  size: the repeat area size(size=0~27,corresponding to 0,2,4,~128M bytes)
    \param[out] none
    \retval     none
*/
void dma_memory_repeat_area_size_config(uint32_t dma_periph, dma_channel_enum channelx, uint32_t size)
{
    DMA_CHCNT(dma_periph, channelx) &= ~DMA_CHXCNT_RAMA;
    DMA_CHCNT(dma_periph, channelx) |= (DMA_CHXCNT_RAMA & ((uint32_t)(size) << 16));
}

/*!
    \brief      check DMA flag is set or not (API_ID(0x0028U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to get flag
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  flag: specify get which flag
                only one parameter can be selected which is shown as below:
      \arg        DMA_FLAG_GIF: global interrupt flag of channel
      \arg        DMA_FLAG_FTF: full transfer finish flag of channel
      \arg        DMA_FLAG_HTF: half transfer finish flag of channel
      \arg        DMA_FLAG_ERR: error flag of channel
      \arg        DMA_FLAG_BTF: block transfer finish flag of channel
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus dma_flag_get(uint32_t dma_periph, dma_channel_enum channelx, uint32_t flag)
{
    FlagStatus reval;
    if(channelx != DMA_CH6) {
        /* check global interrupt flag of channel 6 */
        if(RESET != (DMA_INTF0(dma_periph) & DMA_FLAG_ADD(flag, channelx))) {
            reval = SET;
        } else {
            reval = RESET;
        }
    } else {
        if(RESET != (DMA_INTF1(dma_periph) & DMA_FLAG_ADD(flag, channelx - DMA_CH6))) {
            reval = SET;
        } else {
            reval = RESET;
        }
    }
    return reval;
}

/*!
    \brief      clear DMA a channel flag (API_ID(0x0029U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to clear flag
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  flag: specify get which flag
                only one parameter can be selected which is shown as below:
      \arg        DMA_FLAG_GIF: global interrupt flag of channel
      \arg        DMA_FLAG_FTF: full transfer finish flag of channel
      \arg        DMA_FLAG_HTF: half transfer finish flag of channel
      \arg        DMA_FLAG_ERR: error flag of channel
      \arg        DMA_FLAG_BTF: block transfer finish flag of channel
    \param[out] none
    \retval     none
*/
void dma_flag_clear(uint32_t dma_periph, dma_channel_enum channelx, uint32_t flag)
{
    if(channelx != DMA_CH6) {
        /* clear global interrupt flag of channel 6 */
        DMA_INTC0(dma_periph) |= DMA_FLAG_ADD(flag, channelx);
    } else {
        DMA_INTC1(dma_periph) |= DMA_FLAG_ADD(flag, channelx - DMA_CH6);
    }
}

/*!
    \brief      check DMA flag and interrupt enable bit is set or not (API_ID(0x002AU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to get flag
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  flag: specify get which flag
                only one parameter can be selected which is shown as below:
      \arg        DMA_INT_FLAG_GIF: global interrupt flag of channel
      \arg        DMA_INT_FLAG_FTF: full transfer finish interrupt flag of channel
      \arg        DMA_INT_FLAG_HTF: half transfer finish interrupt flag of channel
      \arg        DMA_INT_FLAG_ERR: error interrupt flag of channel
      \arg        DMA_INT_FLAG_BTF: block transfer finish interrupt flag of channel
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus dma_interrupt_flag_get(uint32_t dma_periph, dma_channel_enum channelx, uint32_t flag)
{
    FlagStatus reval = RESET;
    uint32_t interrupt_enable = 0U;
    uint32_t interrupt_flag = 0U;

    if(channelx != DMA_CH6) {
        /* check global interrupt flag of channel 6 */
        interrupt_flag = DMA_INTF0(dma_periph) & DMA_FLAG_ADD(flag, channelx);
    } else {
        interrupt_flag = DMA_INTF1(dma_periph) & DMA_FLAG_ADD(flag, channelx - DMA_CH6);
    }
    switch(flag) {
    case DMA_INT_FLAG_FTF:
        interrupt_enable = DMA_CHCTL0(dma_periph, channelx) & DMA_CHXCTL0_FTFIE;
        break;
    case DMA_INT_FLAG_HTF:
        interrupt_enable = DMA_CHCTL0(dma_periph, channelx) & DMA_CHXCTL0_HTFIE;
        break;
    case DMA_INT_FLAG_ERR:
        interrupt_enable = DMA_CHCTL0(dma_periph, channelx) & DMA_CHXCTL0_ERRIE;
        break;
    case DMA_INT_FLAG_BTF:
        interrupt_enable = DMA_CHCTL0(dma_periph, channelx) & DMA_CHXCTL0_BTFIE;
        break;
    default:
        break;
    }

    if(interrupt_flag && interrupt_enable) {
        reval = SET;
    } else {
        reval = RESET;
    }
    return reval;
}

/*!
    \brief      clear DMA a channel interrupt flag (API_ID(0x0038U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel to clear flag
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  flag: specify which flag to clear
                only one parameter can be selected which is shown as below:
      \arg        DMA_INT_FLAG_GIF: global interrupt flag of channel
      \arg        DMA_INT_FLAG_FTF: full transfer finish interrupt flag of channel
      \arg        DMA_INT_FLAG_HTF: half transfer finish interrupt flag of channel
      \arg        DMA_INT_FLAG_ERR: error interrupt flag of channel
      \arg        DMA_INT_FLAG_BTF: block transfer finish interrupt flag of channel
    \param[out] none
    \retval     none
*/
void dma_interrupt_flag_clear(uint32_t dma_periph, dma_channel_enum channelx, uint32_t flag)
{
    if(channelx == DMA_CH6) {
        /* clear global interrupt flag of channel 6 */
        DMA_INTC1(dma_periph) |= DMA_FLAG_ADD(flag, channelx - DMA_CH6);
    } else {
        DMA_INTC0(dma_periph) |= DMA_FLAG_ADD(flag, channelx);
    }
}

/*!
    \brief      enable DMA interrupt (API_ID(0x0039U))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  source: specify which interrupt to enable
                one or more parameters can be selected which are shown as below
      \arg        DMA_INT_FTF: channel full transfer finish interrupt
      \arg        DMA_INT_HTF: channel half transfer finish interrupt
      \arg        DMA_INT_ERR: channel error interrupt
      \arg        DMA_INT_BTF: channel block transfer finish interrupt
    \param[out] none
    \retval     none
*/
void dma_interrupt_enable(uint32_t dma_periph, dma_channel_enum channelx, uint32_t source)
{
    DMA_CHCTL0(dma_periph, channelx) |= source;
}

/*!
    \brief      disable DMA interrupt (API_ID(0x003AU))
    \param[in]  dma_periph: DMAx(x=0,1)
      \arg        DMAx(x=0,1)
    \param[in]  channelx: specify which DMA channel
                only one parameter can be selected which is shown as below:
      \arg        DMA0: DMA_CHx(x=0..6), DMA1: DMA_CHx(x=0..4)
    \param[in]  source: specify which interrupt to disable
                one or more parameters can be selected which are shown as below
      \arg        DMA_INT_FTF: channel full transfer finish interrupt
      \arg        DMA_INT_HTF: channel half transfer finish interrupt
      \arg        DMA_INT_ERR: channel error interrupt
      \arg        DMA_INT_BTF: channel block transfer finish interrupt
    \param[out] none
    \retval     none
*/
void dma_interrupt_disable(uint32_t dma_periph, dma_channel_enum channelx, uint32_t source)
{
    DMA_CHCTL0(dma_periph, channelx) &= ~source;
}

/*!
    \brief      initialize the DMA link node configuration structure with the default values (API_ID(0x002BU))
    \param[in]  none
    \param[out] node: the initialization data needed to initialize link node
    \retval     none
*/
void dma_link_list_struct_para_init(dma_link_node_parameter_struct *node)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(node)) {
        fw_debug_report_err(DMA_MODULE_ID, API_ID(0x002BU), ERR_PARAM_POINTER);
    } else
#endif
    {
        /* set the link list node structure with the default values */
        node->chxctl1_reg = 0U;
        node->chxcnt_reg = 0U;
        node->chxpaddr_reg = 0U;
        node->chxmaddr_reg = 0U;
        node->chxladdr_reg = 0U;
        node->ch0paofs_reg = 0U;
        node->ch0maofs_reg = 0U;
    }
}

/*!
    \brief      create DMA link list node (API_ID(0x002CU))
    \param[out] node: link node structure to create, members of the structure are shown as below:
                  chxctl1_reg: DMA channel CHXCTL1 register
                  chxcnt_reg: DMA channel CHXCNT register
                  chxpaddr_reg: DMA channel CHXPADDR register
                  chxmaddr_reg: DMA channel CHXMADDR register
                  chxladdr_reg: DMA channel CHXLADDR register
                  ch0paofs_reg: DMA channel CH0PAOFS register
                  ch0maofs_reg: DMA channel CH0MAOFS register
    \param[in]  init_struct: the data needed to initialize DMA single data mode
                members of the structure and the member values are shown as below:
                  request: DMA_REQUEST_x x is the type of request
                  periph_addr: peripheral base address
                  periph_width: DMA_PERIPHERAL_WIDTH_8BIT, DMA_PERIPHERAL_WIDTH_16BIT, DMA_PERIPHERAL_WIDTH_32BIT
                  periph_inc: DMA_PERIPH_ADDRESS_FIXED,DMA_PERIPH_ADDRESS_INCREASE,DMA_PERIPH_ADDRESS_DECREASE,DMA_PERIPH_ADDRESS_OFFSET
                  memory_addr: memory base address
                  memory_width: DMA_MEMORY_WIDTH_8BIT, DMA_MEMORY_WIDTH_16BIT, DMA_MEMORY_WIDTH_32BIT
                  memory_inc: DMA_MEMORY_ADDRESS_FIXED,DMA_MEMORY_ADDRESS_INCREASE,DMA_MEMORY_ADDRESS_DECREASE,DMA_MEMORY_ADDRESS_OFFSET
                  direction: DMA_PERIPHERAL_TO_MEMORY, DMA_MEMORY_TO_PERIPHERAL
                  circular_mode: DMA_CIRCULAR_MODE_ENABLE,DMA_CIRCULAR_MODE_DISABLE
                  number: the number of remaining data to be transferred by the DMA
                  priority: DMA_PRIORITY_LOW, DMA_PRIORITY_MEDIUM, DMA_PRIORITY_HIGH, DMA_PRIORITY_ULTRA_HIGH
    \retval     none
*/
void dma_node_create(dma_link_node_parameter_struct *node, dma_parameter_struct *init_struct)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(node) || NOT_VALID_POINTER(init_struct)) {
        fw_debug_report_err(DMA_MODULE_ID, API_ID(0x002CU), ERR_PARAM_POINTER);
    } else
#endif
    {
        uint32_t cfg = 0x00U;

        /* configure peripheral transfer width, memory transfer width, channel priority, etc. */
        cfg = ((init_struct->auto_link & DMA_CHXCTL1_ALINK) |
               (init_struct->trans_mode & DMA_CHXCTL1_TRANSMOD) |
               (init_struct->periph_inc & DMA_CHXCTL1_PNAGA) |
               (init_struct->memory_inc & DMA_CHXCTL1_MNAGA) |
               (init_struct->periph_width & DMA_CHXCTL1_PWIDTH) |
               (init_struct->memory_width & DMA_CHXCTL1_MWIDTH) |
               (init_struct->priority & DMA_CHXCTL1_PRIO) |
               (init_struct->preemption & DMA_CHXCTL1_PREN) |
               (init_struct->direction & DMA_CHXCTL1_DIR));
        if(DMA_REQUEST_M2M == init_struct->request) {
            cfg |= DMA_CHXCTL1_M2M;
        }
        node->chxctl1_reg = cfg;

        /* configure the number of remaining data to be transferred */
        node->chxcnt_reg = ((init_struct->number & DMA_CHXCNT_CNT) |
                            (init_struct->repeat_area_sel & DMA_CHXCNT_RASEL) |
                            (init_struct->periph_repeat_area & DMA_CHXCNT_RAPA) |
                            (init_struct->memory_repeat_area & DMA_CHXCNT_RAMA));

        /* configure source address, destination address */
        node->chxpaddr_reg = init_struct->periph_addr;
        node->chxmaddr_reg = init_struct->memory_addr;

        /* configure the link address */
        node->chxladdr_reg = init_struct->link_addr;

        /* configure peripheral and memory offset address (only for channel 0 node) */
        node->ch0paofs_reg = (uint32_t)init_struct->periph_addr_offset;
        node->ch0maofs_reg = (uint32_t)init_struct->memory_addr_offset;
    }
}

/*!
    \brief      DMA add node to link list (API_ID(0x002DU))
    \param[in]  pre_node: previous structure node pointer, members of the structure and the member values are shown as below:
                  chxctl1_reg: DMA channel CHXCTL1 register
                  chxcnt_reg: DMA channel CHXCNT register
                  chxpaddr_reg: DMA channel CHXPADDR register
                  chxmaddr_reg: DMA channel CHXMADDR register
                  chxladdr_reg: DMA channel CHXLADDR register
                  ch0paofs_reg: DMA channel CH0PAOFS register
                  ch0maofs_reg: DMA channel CH0MAOFS register
    \param[in]  new_node: new node pointer, members of the structure and the member values are shown as below:
                  chxctl1_reg: DMA channel CHXCTL1 register
                  chxcnt_reg: DMA channel CHXCNT register
                  chxpaddr_reg: DMA channel CHXPADDR register
                  chxmaddr_reg: DMA channel CHXMADDR register
                  chxladdr_reg: DMA channel CHXLADDR register
                  ch0paofs_reg: DMA channel CH0PAOFS register
                  ch0maofs_reg: DMA channel CH0MAOFS register
    \param[out] none
    \retval     none
*/
void dma_node_add(dma_link_node_parameter_struct *pre_node, dma_link_node_parameter_struct *new_node)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(pre_node) || NOT_VALID_POINTER(new_node)) {
        fw_debug_report_err(DMA_MODULE_ID, API_ID(0x002DU), ERR_PARAM_POINTER);
    } else
#endif
    {
        /* add the new node to the link list */
        pre_node->chxladdr_reg = (uint32_t)new_node;
    }
}

/*!
    \brief      DMA delete node from link list (API_ID(0x002EU))
    \param[in]  pre_node: previous structure node pointer, members of the structure and the member values are shown as below:
                  chxctl1_reg: DMA channel CHXCTL1 register
                  chxcnt_reg: DMA channel CHXCNT register
                  chxpaddr_reg: DMA channel CHXPADDR register
                  chxmaddr_reg: DMA channel CHXMADDR register
                  chxladdr_reg: DMA channel CHXLADDR register
                  ch0paofs_reg: DMA channel CH0PAOFS register
                  ch0maofs_reg: DMA channel CH0MAOFS register
    \param[in]  unused_node: unused node pointer, members of the structure and the member values are shown as below:
                  chxctl1_reg: DMA channel CHXCTL1 register
                  chxcnt_reg: DMA channel CHXCNT register
                  chxpaddr_reg: DMA channel CHXPADDR register
                  chxmaddr_reg: DMA channel CHXMADDR register
                  chxladdr_reg: DMA channel CHXLADDR register
                  ch0paofs_reg: DMA channel CH0PAOFS register
                  ch0maofs_reg: DMA channel CH0MAOFS register
    \param[out] none
    \retval     ErrStatus: SUCCESS or ERROR
*/
ErrStatus dma_node_delete(dma_link_node_parameter_struct *pre_node, dma_link_node_parameter_struct *unused_node)
{
    ErrStatus reval = ERROR;
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(pre_node)) {
        fw_debug_report_err(DMA_MODULE_ID, API_ID(0x002EU), ERR_PARAM_POINTER);
    } else if(NOT_VALID_POINTER(unused_node)) {
        fw_debug_report_err(DMA_MODULE_ID, API_ID(0x002EU), ERR_PARAM_POINTER);
    } else
#endif
    {
        if(pre_node->chxladdr_reg != (uint32_t)unused_node) {
            /* link address unmatched */
            reval = ERROR;
        } else {
            /* link address matched, disconnect the unused node from link list */
            pre_node->chxladdr_reg = unused_node->chxladdr_reg;
            reval = SUCCESS;
        }
    }
    return reval;
}

/*!
    \brief      initialize the parameters of DMAMUX synchronization mode structure with the default values (API_ID(0x0031U))
    \param[in]  none
    \param[out] init_struct: the initialization data needed to initialize DMAMUX request multiplexer channel synchronization mode
    \retval     none
*/
void dmamux_sync_struct_para_init(dmamux_sync_parameter_struct *init_struct)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(init_struct)) {
        fw_debug_report_err(DMA_MODULE_ID, API_ID(0x0031U), ERR_PARAM_POINTER);
    } else
#endif
    {
        /* set the DMAMUX synchronization structure with the default values */
        init_struct->sync_id        = DMAMUX_SYNC_EVTX_OUT0;
        init_struct->sync_polarity  = DMAMUX_SYNC_RISING;
        init_struct->request_number = 1U;
    }
}

/*!
    \brief      initialize DMAMUX request multiplexer channel synchronization mode (API_ID(0x0032U))
    \param[in]  channelx: specify which DMAMUX request multiplexer channel is initialized
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_MUXCHx(x=0..11)
    \param[in]  init_struct: the data needed to initialize DMAMUX request multiplexer channel
                  sync_id: DMAMUX_SYNC_EXTI0_IT, DMAMUX_SYNC_EXTI1_IT, DMAMUX_SYNC_EXTI2_IT, DMAMUX_SYNC_EXTI3_IT,
                           DMAMUX_SYNC_EXTI4_IT, DMAMUX_SYNC_EXTI5_IT, DMAMUX_SYNC_EXTI6_IT, DMAMUX_SYNC_EXTI7_IT,
                           DMAMUX_SYNC_EXTI0_EVT, DMAMUX_SYNC_EXTI1_EVT, DMAMUX_SYNC_EXTI2_EVT, DMAMUX_SYNC_EXTI3_EVT,
                           DMAMUX_SYNC_EXTI4_EVT, DMAMUX_SYNC_EXTI5_EVT, DMAMUX_SYNC_EXTI6_EVT, DMAMUX_SYNC_EXTI7_EVT,
                           DMAMUX_SYNC_EVTX_OUT0, DMAMUX_SYNC_EVTX_OUT1, DMAMUX_SYNC_EVTX_OUT2, DMAMUX_SYNC_EVTX_OUT3
                  sync_polarity: DMAMUX_SYNC_NO_EVENT, DMAMUX_SYNC_RISING, DMAMUX_SYNC_FALLING, DMAMUX_SYNC_RISING_FALLING
                  request_number: the number of DMA request that will be authorized after a sync event, from 1 to 32
    \param[out] none
    \retval     none
*/
void dmamux_synchronization_init(dmamux_multiplexer_channel_enum channelx, dmamux_sync_parameter_struct *init_struct)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(init_struct)) {
        fw_debug_report_err(DMA_MODULE_ID, API_ID(0x0032U), ERR_PARAM_POINTER);
    } else
#endif
    {
        uint32_t cfg;

        /* disable synchronization mode and event generation for DMA request forward number configuration */
        DMAMUX_RM_CHXCFG(channelx) &= ~(DMAMUX_RM_CHXCFG_SYNCEN | DMAMUX_RM_CHXCFG_EVGEN);

        /* configure synchronization input identification, synchronization input polarity, number of DMA requests to forward */
        cfg = DMAMUX_RM_CHXCFG(channelx);
        cfg &= ~(DMAMUX_RM_CHXCFG_SYNCID | DMAMUX_RM_CHXCFG_NBR | DMAMUX_RM_CHXCFG_SYNCP);
        cfg |= (init_struct->sync_polarity);
        DMAMUX_RM_CHXCFG(channelx) = cfg;
        cfg |= (init_struct->sync_id);
        DMAMUX_RM_CHXCFG(channelx) = cfg;
        cfg |= (RM_CHXCFG_NBR(init_struct->request_number - 1U));
        DMAMUX_RM_CHXCFG(channelx) = cfg;
    }
}
/*!
    \brief      enable synchronization mode (API_ID(0x0033U))
    \param[in]  channelx: specify which DMAMUX request multiplexer channel is configured
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_MUXCHx(x=0..11)
    \param[out] none
    \retval     none
*/
void dmamux_synchronization_enable(dmamux_multiplexer_channel_enum channelx)
{
    DMAMUX_RM_CHXCFG(channelx) |= DMAMUX_RM_CHXCFG_SYNCEN;
}

/*!
    \brief      disable synchronization mode (API_ID(0x0034U))
    \param[in]  channelx: specify which DMAMUX request multiplexer channel is configured
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_MUXCHx(x=0..11)
    \param[out] none
    \retval     none
*/
void dmamux_synchronization_disable(dmamux_multiplexer_channel_enum channelx)
{
    DMAMUX_RM_CHXCFG(channelx) &= (~DMAMUX_RM_CHXCFG_SYNCEN);
}
/*!
    \brief      enable event generation (API_ID(0x0035U))
    \param[in]  channelx: specify which DMAMUX request multiplexer channel is configured
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_MUXCHx(x=0..11)
    \param[out] none
    \retval     none
*/
void dmamux_event_generation_enable(dmamux_multiplexer_channel_enum channelx)
{
    DMAMUX_RM_CHXCFG(channelx) |= DMAMUX_RM_CHXCFG_EVGEN;
}

/*!
    \brief      disable event generation (API_ID(0x0036U))
    \param[in]  channelx: specify which DMAMUX request multiplexer channel is configured
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_MUXCHx(x=0..11)
    \param[out] none
    \retval     none
*/

void dmamux_event_generation_disable(dmamux_multiplexer_channel_enum channelx)
{
    DMAMUX_RM_CHXCFG(channelx) &= (~DMAMUX_RM_CHXCFG_EVGEN);
}

/*!
    \brief      initialize the parameters of DMAMUX request generator structure with the default values (API_ID(0x0037U))
    \param[in]  none
    \param[out] init_struct: the initialization data needed to initialize DMAMUX request generator channel
    \retval     none
*/
void dmamux_gen_struct_para_init(dmamux_gen_parameter_struct *init_struct)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(init_struct)) {
        fw_debug_report_err(DMA_MODULE_ID, API_ID(0x0037U), ERR_PARAM_POINTER);
    } else
#endif
    {
        /* set the DMAMUX request generator structure with the default values */
        init_struct->trigger_id        = DMAMUX_TRIGGER_EVTX_OUT0;
        init_struct->trigger_polarity  = DMAMUX_GEN_RISING;
        init_struct->request_number    = 1U;
    }
}

/*!
    \brief      initialize DMAMUX request generator channel (API_ID(0x0042U))
    \param[in]  channelx: specify which DMAMUX request generator channel is initialized
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_GENCHx(x=0..3)
    \param[in]  init_struct: the data needed to initialize DMAMUX request generator channel
                  trigger_id: DMAMUX_TRIGGER_EXTI0_IT, DMAMUX_TRIGGER_EXTI1_IT, DMAMUX_TRIGGER_EXTI2_IT, DMAMUX_TRIGGER_EXTI3_IT,
                              DMAMUX_TRIGGER_EXTI4_IT, DMAMUX_TRIGGER_EXTI5_IT, DMAMUX_TRIGGER_EXTI6_IT, DMAMUX_TRIGGER_EXTI7_IT,
                              DMAMUX_TRIGGER_EXTI0_EVT, DMAMUX_TRIGGER_EXTI1_EVT, DMAMUX_TRIGGER_EXTI2_EVT, DMAMUX_TRIGGER_EXTI3_EVT,
                              DMAMUX_TRIGGER_EXTI4_EVT, DMAMUX_TRIGGER_EXTI5_EVT, DMAMUX_TRIGGER_EXTI6_EVT, DMAMUX_TRIGGER_EXTI7_EVT,
                              DMAMUX_TRIGGER_EVTX_OUT0, DMAMUX_TRIGGER_EVTX_OUT1, DMAMUX_TRIGGER_EVTX_OUT2, DMAMUX_TRIGGER_EVTX_OUT3,
                  trigger_polarity: DMAMUX_GEN_NO_EVENT, DMAMUX_GEN_RISING, DMAMUX_GEN_FALLING, DMAMUX_GEN_RISING_FALLING
                  request_number: the number of DMA request that will be generated after a signal event, from 1 to 32
    \param[out] none
    \retval     none
*/
void dmamux_request_generator_init(dmamux_generator_channel_enum channelx, dmamux_gen_parameter_struct *init_struct)
{
#ifdef FW_DEBUG_ERR_REPORT
    if(NOT_VALID_POINTER(init_struct)) {
        fw_debug_report_err(DMA_MODULE_ID, API_ID(0x0038U), ERR_PARAM_POINTER);
    } else
#endif
    {
        uint32_t cfg;

        /* disable DMAMUX request generator channel for DMA request generation number configuration */
        DMAMUX_RG_CHXCFG(channelx) &= ~(DMAMUX_RG_CHXCFG_RGEN);

        /* configure trigger input identification, trigger polarity, number of DMA requests to be generated */
        cfg = DMAMUX_RG_CHXCFG(channelx);
        cfg &= ~(DMAMUX_RG_CHXCFG_TID | DMAMUX_RG_CHXCFG_NBRG | DMAMUX_RG_CHXCFG_RGTP);
        cfg |= (RG_CHXCFG_NBRG(init_struct->request_number - 1U) | init_struct->trigger_id | init_struct->trigger_polarity);
        DMAMUX_RG_CHXCFG(channelx) = cfg;
    }
}

/*!
    \brief      enable DMAMUX request generator channel (API_ID(0x0043U))
    \param[in]  channelx: specify which DMAMUX request generator channel is configured
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_GENCHx(x=0..3)
    \param[out] none
    \retval     none
*/
void dmamux_request_generator_channel_enable(dmamux_generator_channel_enum channelx)
{
    DMAMUX_RG_CHXCFG(channelx) |= DMAMUX_RG_CHXCFG_RGEN;
}

/*!
    \brief      disable DMAMUX request generator channel (API_ID(0x0044U))
    \param[in]  channelx: specify which DMAMUX request generator channel is configured
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_GENCHx(x=0..3)
    \param[out] none
    \retval     none
*/
void dmamux_request_generator_channel_disable(dmamux_generator_channel_enum channelx)
{
    DMAMUX_RG_CHXCFG(channelx) &= (~DMAMUX_RG_CHXCFG_RGEN);
}

/*!
    \brief      configure synchronization input polarity (API_ID(0x003BU))
    \param[in]  channelx: specify which DMAMUX request multiplexer channel is configured
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_MUXCHx(x=0..11)
    \param[in]  polarity: synchronization input polarity
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_SYNC_NO_EVENT: no event detection
      \arg        DMAMUX_SYNC_RISING: rising edge
      \arg        DMAMUX_SYNC_FALLING: falling edge
      \arg        DMAMUX_SYNC_RISING_FALLING: rising and falling edges
    \param[out] none
    \retval     none
*/
void dmamux_synchronization_polarity_config(dmamux_multiplexer_channel_enum channelx, uint32_t polarity)
{
    DMAMUX_RM_CHXCFG(channelx) &= ~DMAMUX_RM_CHXCFG_SYNCP;
    DMAMUX_RM_CHXCFG(channelx) |= polarity;
}

/*!
    \brief      configure number of DMA requests to forward (API_ID(0x003CU))
    \param[in]  channelx: specify which DMAMUX request multiplexer channel is configured
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_MUXCHx(x=0..11)
    \param[in]  number: DMA requests number to forward 1 - 32
    \param[out] none
    \retval     none
*/
void dmamux_request_forward_number_config(dmamux_multiplexer_channel_enum channelx, uint32_t number)
{
    DMAMUX_RM_CHXCFG(channelx) &= ~DMAMUX_RM_CHXCFG_NBR;
    DMAMUX_RM_CHXCFG(channelx) |= ((number - 1U) << RM_CHXCFG_NBR_OFFSET);
}

/*!
    \brief      configure synchronization input identification (API_ID(0x003DU))
    \param[in]  channelx: specify which DMAMUX request multiplexer channel is configured
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_MUXCHx(x=0..15)
    \param[in]  id: synchronization input identification
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_SYNC_EXTI0_IT: synchronization input is EXTI0
      \arg        DMAMUX_SYNC_EXTI1_IT: synchronization input is EXTI1
      \arg        DMAMUX_SYNC_EXTI2_IT: synchronization input is EXTI2
      \arg        DMAMUX_SYNC_EXTI3_IT: synchronization input is EXTI3
      \arg        DMAMUX_SYNC_EXTI4_IT: synchronization input is EXTI4
      \arg        DMAMUX_SYNC_EXTI5_IT: synchronization input is EXTI5
      \arg        DMAMUX_SYNC_EXTI6_IT: synchronization input is EXTI6
      \arg        DMAMUX_SYNC_EXTI7_IT: synchronization input is EXTI7
      \arg        DMAMUX_SYNC_EXTI0_EVT: synchronization input is EXTI8
      \arg        DMAMUX_SYNC_EXTI1_EVT: synchronization input is EXTI9
      \arg        DMAMUX_SYNC_EXTI2_EVT: synchronization input is EXTI10
      \arg        DMAMUX_SYNC_EXTI3_EVT: synchronization input is EXTI11
      \arg        DMAMUX_SYNC_EXTI4_EVT: synchronization input is EXTI12
      \arg        DMAMUX_SYNC_EXTI5_EVT: synchronization input is EXTI13
      \arg        DMAMUX_SYNC_EXTI6_EVT: synchronization input is EXTI14
      \arg        DMAMUX_SYNC_EXTI7_EVT: synchronization input is EXTI15
      \arg        DMAMUX_SYNC_EVTX_OUT0: synchronization input is Evtx_out0
      \arg        DMAMUX_SYNC_EVTX_OUT1: synchronization input is Evtx_out1
      \arg        DMAMUX_SYNC_EVTX_OUT2: synchronization input is Evtx_out2
      \arg        DMAMUX_SYNC_EVTX_OUT3: synchronization input is Evtx_out3
    \param[out] none
    \retval     none
*/
void dmamux_sync_id_config(dmamux_multiplexer_channel_enum channelx, uint32_t id)
{
    DMAMUX_RM_CHXCFG(channelx) &= ~DMAMUX_RM_CHXCFG_SYNCID;
    DMAMUX_RM_CHXCFG(channelx) |= id;
}

/*!
    \brief      configure multiplexer input identification (API_ID(0x0041U))
    \param[in]  channelx: specify which DMAMUX request multiplexer channel is configured
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_MUXCHx(x=0..15)
    \param[in]  id: input DMA request identification
                only one parameter can be selected which is shown as below:
      \arg        DMA_REQUEST_M2M: memory to memory transfer
      \arg        DMA_REQUEST_GENERATOR0: DMAMUX request generator 0
      \arg        DMA_REQUEST_GENERATOR1: DMAMUX request generator 1
      \arg        DMA_REQUEST_GENERATOR2: DMAMUX request generator 2
      \arg        DMA_REQUEST_GENERATOR3: DMAMUX request generator 3
      \arg        DMA_REQUEST_ADC0_ROUTINE: DMAMUX ADC0 ROUTINE request
      \arg        DMA_REQUEST_ADC0_INSERTED: DMAMUX ADC0 INSERTED request
      \arg        DMA_REQUEST_DAC0_CH0: DMAMUX DAC0 CH0 request
      \arg        DMA_REQUEST_TIMER5_UP: DMAMUX TIMER5 UP request
      \arg        DMA_REQUEST_TIMER6_UP: DMAMUX TIMER6 UP request
      \arg        DMA_REQUEST_SPI0_RX: DMAMUX SPI0 RX request
      \arg        DMA_REQUEST_SPI0_TX: DMAMUX SPI0 TX request
      \arg        DMA_REQUEST_SPI1_RX: DMAMUX SPI1 RX request
      \arg        DMA_REQUEST_SPI1_TX: DMAMUX SPI1 TX request
      \arg        DMA_REQUEST_SPI2_RX: DMAMUX SPI2 RX request
      \arg        DMA_REQUEST_SPI2_TX: DMAMUX SPI2 TX request
      \arg        DMA_REQUEST_I2C0_RX: DMAMUX I2C0 RX request
      \arg        DMA_REQUEST_I2C0_TX: DMAMUX I2C0 TX request
      \arg        DMA_REQUEST_I2C1_RX: DMAMUX I2C1 RX request
      \arg        DMA_REQUEST_I2C1_TX: DMAMUX I2C1 TX request
      \arg        DMA_REQUEST_USART0_RX: DMAMUX USART0 RX request
      \arg        DMA_REQUEST_USART0_TX: DMAMUX USART0 TX request
      \arg        DMA_REQUEST_USART1_RX: DMAMUX USART1 RX request
      \arg        DMA_REQUEST_USART1_TX: DMAMUX USART1 TX request
      \arg        DMA_REQUEST_USART2_RX: DMAMUX USART2 RX request
      \arg        DMA_REQUEST_USART2_TX: DMAMUX USART2 TX request
      \arg        DMA_REQUEST_UART3_RX: DMAMUX UART3 RX request
      \arg        DMA_REQUEST_UART3_TX: DMAMUX UART3 TX request
      \arg        DMA_REQUEST_TIMER0_CH0: DMAMUX TIMER0 CH0 request
      \arg        DMA_REQUEST_TIMER0_CH1: DMAMUX TIMER0 CH1 request
      \arg        DMA_REQUEST_TIMER0_CH2: DMAMUX TIMER0 CH2 request
      \arg        DMA_REQUEST_TIMER0_CH3: DMAMUX TIMER0 CH3 request
      \arg        DMA_REQUEST_TIMER0_UP: DMAMUX TIMER0 UP request
      \arg        DMA_REQUEST_TIMER0_TI: DMAMUX TIMER0 TI request
      \arg        DMA_REQUEST_TIMER0_CMT: DMAMUX TIMER0 CMT request
      \arg        DMA_REQUEST_TIMER7_CH0: DMAMUX TIMER7 CH0 request
      \arg        DMA_REQUEST_TIMER7_CH1: DMAMUX TIMER7 CH1 request
      \arg        DMA_REQUEST_TIMER7_CH2: DMAMUX TIMER7 CH2 request
      \arg        DMA_REQUEST_TIMER7_CH3: DMAMUX TIMER7 CH3 request
      \arg        DMA_REQUEST_TIMER7_UP: DMAMUX TIMER7 UP request
      \arg        DMA_REQUEST_TIMER7_TI: DMAMUX TIMER7 TI request
      \arg        DMA_REQUEST_TIMER7_CMT: DMAMUX TIMER7 CMT request
      \arg        DMA_REQUEST_TIMER1_CH0: DMAMUX TIMER1 CH0 request
      \arg        DMA_REQUEST_TIMER1_CH1: DMAMUX TIMER1 CH1 request
      \arg        DMA_REQUEST_TIMER1_CH2: DMAMUX TIMER1 CH2 request
      \arg        DMA_REQUEST_TIMER1_CH3: DMAMUX TIMER1 CH3 request
      \arg        DMA_REQUEST_TIMER1_UP: DMAMUX TIMER1 UP request
      \arg        DMA_REQUEST_TIMER1_TI: DMAMUX TIMER1 TI request
      \arg        DMA_REQUEST_TIMER2_CH0: DMAMUX TIMER2 CH0 request
      \arg        DMA_REQUEST_TIMER2_CH1: DMAMUX TIMER2 CH1 request
      \arg        DMA_REQUEST_TIMER2_CH2: DMAMUX TIMER2 CH2 request
      \arg        DMA_REQUEST_TIMER2_CH3: DMAMUX TIMER2 CH3 request
      \arg        DMA_REQUEST_TIMER2_UP: DMAMUX TIMER2 UP request
      \arg        DMA_REQUEST_TIMER2_TI: DMAMUX TIMER2 TI request
      \arg        DMA_REQUEST_TIMER3_CH0: DMAMUX TIMER3 CH0 request
      \arg        DMA_REQUEST_TIMER3_CH1: DMAMUX TIMER3 CH1 request
      \arg        DMA_REQUEST_TIMER3_CH2: DMAMUX TIMER3 CH2 request
      \arg        DMA_REQUEST_TIMER3_CH3: DMAMUX TIMER3 CH3 request
      \arg        DMA_REQUEST_TIMER3_UP: DMAMUX TIMER3 UP request
      \arg        DMA_REQUEST_TIMER3_TI: DMAMUX TIMER3 TI request
      \arg        DMA_REQUEST_TIMER4_CH0: DMAMUX TIMER4 CH0 request
      \arg        DMA_REQUEST_TIMER4_CH1: DMAMUX TIMER4 CH1 request
      \arg        DMA_REQUEST_TIMER4_CH2: DMAMUX TIMER4 CH2 request
      \arg        DMA_REQUEST_TIMER4_CH3: DMAMUX TIMER4 CH3 request
      \arg        DMA_REQUEST_TIMER4_UP: DMAMUX TIMER4 UP request
      \arg        DMA_REQUEST_TIMER4_TI: DMAMUX TIMER4 TI request
      \arg        DMA_REQUEST_ADC1_ROUTINE: DMAMUX ADC1 ROUTINE request
      \arg        DMA_REQUEST_ADC1_INSERTED: DMAMUX ADC1 INSERTED request
      \arg        DMA_REQUEST_ADC2_ROUTINE: DMAMUX ADC2 ROUTINE request
      \arg        DMA_REQUEST_ADC2_INSERTED: DMAMUX ADC2 INSERTED request
      \arg        DMA_REQUEST_TIMER19_CH0: DMAMUX TIMER19 CH0 request
      \arg        DMA_REQUEST_TIMER19_CH1: DMAMUX TIMER19 CH1 request
      \arg        DMA_REQUEST_TIMER19_CH2: DMAMUX TIMER19 CH2 request
      \arg        DMA_REQUEST_TIMER19_CH3: DMAMUX TIMER19 CH3 request
      \arg        DMA_REQUEST_TIMER19_UP: DMAMUX TIMER19 UP request
      \arg        DMA_REQUEST_TIMER19_TI: DMAMUX TIMER19 TI request
      \arg        DMA_REQUEST_TIMER19_CMT: DMAMUX TIMER19 CMT request
      \arg        DMA_REQUEST_TIMER14_CH0: DMAMUX TIMER14 CH0 request
      \arg        DMA_REQUEST_TIMER14_CH1: DMAMUX TIMER14 CH1 request
      \arg        DMA_REQUEST_TIMER14_CH0N: DMAMUX TIMER14 CH0N request
      \arg        DMA_REQUEST_TIMER14_UP: DMAMUX TIMER14 UP request
      \arg        DMA_REQUEST_TIMER14_TI: DMAMUX TIMER14 TI request
      \arg        DMA_REQUEST_TIMER14_CMT: DMAMUX TIMER14 CMT request
      \arg        DMA_REQUEST_TIMER40_CH0: DMAMUX TIMER40 CH0 request
      \arg        DMA_REQUEST_TIMER40_CH1: DMAMUX TIMER40 CH1 request
      \arg        DMA_REQUEST_TIMER40_CH0N: DMAMUX TIMER40 CH0N request
      \arg        DMA_REQUEST_TIMER40_UP: DMAMUX TIMER40 UP request
      \arg        DMA_REQUEST_TIMER40_TI: DMAMUX TIMER40 TI request
      \arg        DMA_REQUEST_TIMER40_CMT: DMAMUX TIMER40 CMT request
      \arg        DMA_REQUEST_TIMER41_CH0: DMAMUX TIMER41 CH0 request
      \arg        DMA_REQUEST_TIMER41_CH1: DMAMUX TIMER41 CH1 request
      \arg        DMA_REQUEST_TIMER41_CH0N: DMAMUX TIMER41 CH0N request
      \arg        DMA_REQUEST_TIMER41_UP: DMAMUX TIMER41 UP request
      \arg        DMA_REQUEST_TIMER41_TI: DMAMUX TIMER41 TI request
      \arg        DMA_REQUEST_TIMER41_CMT: DMAMUX TIMER41 CMT request
      \arg        DMA_REQUEST_TIMER42_CH0: DMAMUX TIMER42 CH0 request
      \arg        DMA_REQUEST_TIMER42_CH1: DMAMUX TIMER42 CH1 request
      \arg        DMA_REQUEST_TIMER42_CH0N: DMAMUX TIMER42 CH0N request
      \arg        DMA_REQUEST_TIMER42_UP: DMAMUX TIMER42 UP request
      \arg        DMA_REQUEST_TIMER42_TI: DMAMUX TIMER42 TI request
      \arg        DMA_REQUEST_TIMER42_CMT: DMAMUX TIMER42 CMT request
      \arg        DMA_REQUEST_TIMER43_CH0: DMAMUX TIMER43 CH0 request
      \arg        DMA_REQUEST_TIMER43_CH1: DMAMUX TIMER43 CH1 request
      \arg        DMA_REQUEST_TIMER43_CH0N: DMAMUX TIMER43 CH0N request
      \arg        DMA_REQUEST_TIMER43_UP: DMAMUX TIMER43 UP request
      \arg        DMA_REQUEST_TIMER43_TI: DMAMUX TIMER43 TI request
      \arg        DMA_REQUEST_TIMER43_CMT: DMAMUX TIMER43 CMT request
      \arg        DMA_REQUEST_TIMER44_CH0: DMAMUX TIMER44 CH0 request
      \arg        DMA_REQUEST_TIMER44_CH1: DMAMUX TIMER44 CH1 request
      \arg        DMA_REQUEST_TIMER44_CH0N: DMAMUX TIMER44 CH0N request
      \arg        DMA_REQUEST_TIMER44_UP: DMAMUX TIMER44 UP request
      \arg        DMA_REQUEST_TIMER44_TI: DMAMUX TIMER44 TI request
      \arg        DMA_REQUEST_TIMER44_CMT: DMAMUX TIMER44 CMT request
      \arg        DMA_REQUEST_TIMER50_UP: DMAMUX TIMER50 UP request
      \arg        DMA_REQUEST_TIMER51_UP: DMAMUX TIMER51 UP request
      \arg        DMA_REQUEST_CAU_IN: DMAMUX CAU IN request
      \arg        DMA_REQUEST_CAU_OUT: DMAMUX CAU OUT request
      \arg        DMA_REQUEST_HAU_IN: DMAMUX HAU IN request
      \arg        DMA_REQUEST_SPI3_RX: DMAMUX SPI2 RX request
      \arg        DMA_REQUEST_SPI3_TX: DMAMUX SPI2 TX request
      \arg        DMA_REQUEST_USART5_RX: DMAMUX USART5 RX request
      \arg        DMA_REQUEST_USART5_TX: DMAMUX USART5 TX request
      \arg        DMA_REQUEST_OSPI_TC: DMAMUX OSPI TC request
      \arg        DMA_REQUEST_OSPI_FT: DMAMUX OSPI FT request
      \arg        DMA_REQUEST_SDIO: DMAMUX SDIO request
      \arg        DMA_REQUEST_DAC0_CH0: DMAMUX DAC0 CH0 request
      \arg        DMA_REQUEST_I2C2_RX: DMAMUX I2C2 RX request
      \arg        DMA_REQUEST_I2C2_TX: DMAMUX I2C2 TX request
      \arg        DMA_REQUEST_I2S1_RX: DMAMUX I2S1 RX request
      \arg        DMA_REQUEST_I2S1_TX: DMAMUX I2S1 TX request
      \arg        DMA_REQUEST_I2S2_RX: DMAMUX I2S2 RX request
      \arg        DMA_REQUEST_I2S2_TX: DMAMUX I2S2 TX request
    \param[out] none
    \retval     none
*/
void dmamux_request_id_config(dmamux_multiplexer_channel_enum channelx, uint32_t id)
{
    DMAMUX_RM_CHXCFG(channelx) &= ~DMAMUX_RM_CHXCFG_MUXID;
    DMAMUX_RM_CHXCFG(channelx) |= id;
}

/*!
    \brief      configure trigger input polarity (API_ID(0x003EU))
    \param[in]  channelx: specify which DMAMUX request generator channel is configured
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_GENCHx(x=0..3)
    \param[in]  polarity: trigger input polarity
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_GEN_NO_EVENT: no event detection
      \arg        DMAMUX_GEN_RISING: rising edge
      \arg        DMAMUX_GEN_FALLING: falling edge
      \arg        DMAMUX_GEN_RISING_FALLING: rising and falling edges
    \param[out] none
    \retval     none
*/
void dmamux_trigger_polarity_config(dmamux_generator_channel_enum channelx, uint32_t polarity)
{
    DMAMUX_RG_CHXCFG(channelx) &= ~DMAMUX_RG_CHXCFG_RGTP;
    DMAMUX_RG_CHXCFG(channelx) |= polarity;
}

/*!
    \brief      configure number of DMA requests to be generated (API_ID(0x003FU))
    \param[in]  channelx: specify which DMAMUX request generator channel is configured
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_GENCHx(x=0..3)
    \param[in]  number: DMA requests number to be generated 1 - 32
    \param[out] none
    \retval     none
*/
void dmamux_request_generate_number_config(dmamux_generator_channel_enum channelx, uint32_t number)
{
    DMAMUX_RG_CHXCFG(channelx) &= ~DMAMUX_RG_CHXCFG_NBRG;
    DMAMUX_RG_CHXCFG(channelx) |= ((number - 1U) << RG_CHXCFG_NBRG_OFFSET);
}

/*!
    \brief      configure trigger input identification (API_ID(0x0040U))
    \param[in]  channelx: specify which DMAMUX request generator channel is configured
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_GENCHx(x=0..3)
    \param[in]  id: trigger input identification
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_TRIGGER_EVTX_OUT0: trigger input is Evtx_out0
      \arg        DMAMUX_TRIGGER_EVTX_OUT1: trigger input is Evtx_out1
      \arg        DMAMUX_TRIGGER_EVTX_OUT2: trigger input is Evtx_out2
      \arg        DMAMUX_TRIGGER_EVTX_OUT3: trigger input is Evtx_out3
      \arg        DMAMUX_TRIGGER_EXTI0_IT: trigger input is EXTI0
      \arg        DMAMUX_TRIGGER_EXTI1_IT: trigger input is EXTI1
      \arg        DMAMUX_TRIGGER_EXTI2_IT: trigger input is EXTI2
      \arg        DMAMUX_TRIGGER_EXTI3_IT: trigger input is EXTI3
      \arg        DMAMUX_TRIGGER_EXTI4_IT: trigger input is EXTI4
      \arg        DMAMUX_TRIGGER_EXTI5_IT: trigger input is EXTI5
      \arg        DMAMUX_TRIGGER_EXTI6_IT: trigger input is EXTI6
      \arg        DMAMUX_TRIGGER_EXTI7_IT: trigger input is EXTI7
      \arg        DMAMUX_TRIGGER_EXTI0_EVT: trigger input is EXTI8
      \arg        DMAMUX_TRIGGER_EXTI1_EVT: trigger input is EXTI9
      \arg        DMAMUX_TRIGGER_EXTI2_EVT: trigger input is EXTI10
      \arg        DMAMUX_TRIGGER_EXTI3_EVT: trigger input is EXTI11
      \arg        DMAMUX_TRIGGER_EXTI4_EVT: trigger input is EXTI12
      \arg        DMAMUX_TRIGGER_EXTI5_EVT: trigger input is EXTI13
      \arg        DMAMUX_TRIGGER_EXTI6_EVT: trigger input is EXTI14
      \arg        DMAMUX_TRIGGER_EXTI7_EVT: trigger input is EXTI15
    \param[out] none
    \retval     none
*/
void dmamux_trigger_id_config(dmamux_generator_channel_enum channelx, uint32_t id)
{
    DMAMUX_RG_CHXCFG(channelx) &= ~DMAMUX_RG_CHXCFG_TID;
    DMAMUX_RG_CHXCFG(channelx) |= id;
}

/*!
    \brief      get DMAMUX flag (API_ID(0x004CU))
    \param[in]  flag: flag type
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_FLAG_MUXCH0_SO: DMAMUX request multiplexer channel 0 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH1_SO: DMAMUX request multiplexer channel 1 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH2_SO: DMAMUX request multiplexer channel 2 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH3_SO: DMAMUX request multiplexer channel 3 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH4_SO: DMAMUX request multiplexer channel 4 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH5_SO: DMAMUX request multiplexer channel 5 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH6_SO: DMAMUX request multiplexer channel 6 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH7_SO: DMAMUX request multiplexer channel 7 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH8_SO: DMAMUX request multiplexer channel 8 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH9_SO: DMAMUX request multiplexer channel 9 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH10_SO: DMAMUX request multiplexer channel 10 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH11_SO: DMAMUX request multiplexer channel 11 synchronization overrun flag
      \arg        DMAMUX_FLAG_GENCH0_TO: DMAMUX request generator channel 0 trigger overrun flag
      \arg        DMAMUX_FLAG_GENCH1_TO: DMAMUX request generator channel 1 trigger overrun flag
      \arg        DMAMUX_FLAG_GENCH2_TO: DMAMUX request generator channel 2 trigger overrun flag
      \arg        DMAMUX_FLAG_GENCH3_TO: DMAMUX request generator channel 3 trigger overrun flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus dmamux_flag_get(dmamux_flag_enum flag)
{
    FlagStatus reval;

    if(RESET != (DMAMUX_REG_VAL(flag) & BIT(DMAMUX_BIT_POS(flag)))) {
        reval = SET;
    } else {
        reval = RESET;
    }

    return reval;
}

/*!
    \brief      clear DMAMUX flag (API_ID(0x004DU))
    \param[in]  flag: flag type
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_FLAG_MUXCH0_SO: DMAMUX request multiplexer channel 0 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH1_SO: DMAMUX request multiplexer channel 1 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH2_SO: DMAMUX request multiplexer channel 2 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH3_SO: DMAMUX request multiplexer channel 3 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH4_SO: DMAMUX request multiplexer channel 4 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH5_SO: DMAMUX request multiplexer channel 5 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH6_SO: DMAMUX request multiplexer channel 6 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH7_SO: DMAMUX request multiplexer channel 7 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH8_SO: DMAMUX request multiplexer channel 8 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH9_SO: DMAMUX request multiplexer channel 9 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH10_SO: DMAMUX request multiplexer channel 10 synchronization overrun flag
      \arg        DMAMUX_FLAG_MUXCH11_SO: DMAMUX request multiplexer channel 11 synchronization overrun flag
      \arg        DMAMUX_FLAG_GENCH0_TO: DMAMUX request generator channel 0 trigger overrun flag
      \arg        DMAMUX_FLAG_GENCH1_TO: DMAMUX request generator channel 1 trigger overrun flag
      \arg        DMAMUX_FLAG_GENCH2_TO: DMAMUX request generator channel 2 trigger overrun flag
      \arg        DMAMUX_FLAG_GENCH3_TO: DMAMUX request generator channel 3 trigger overrun flag
    \param[out] none
    \retval     none
*/
void dmamux_flag_clear(dmamux_flag_enum flag)
{
    DMAMUX_REG_VAL3(flag) = BIT(DMAMUX_BIT_POS(flag));
}

/*!
    \brief      enable DMAMUX interrupt (API_ID(0x004EU))
    \param[in]  interrupt: specify which interrupt to enable
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_INT_MUXCH0_SO: DMAMUX request multiplexer channel 0 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH1_SO: DMAMUX request multiplexer channel 1 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH2_SO: DMAMUX request multiplexer channel 2 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH3_SO: DMAMUX request multiplexer channel 3 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH4_SO: DMAMUX request multiplexer channel 4 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH5_SO: DMAMUX request multiplexer channel 5 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH6_SO: DMAMUX request multiplexer channel 6 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH7_SO: DMAMUX request multiplexer channel 7 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH8_SO: DMAMUX request multiplexer channel 8 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH9_SO: DMAMUX request multiplexer channel 9 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH10_SO: DMAMUX request multiplexer channel 10 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH11_SO: DMAMUX request multiplexer channel 11 synchronization overrun interrupt
      \arg        DMAMUX_INT_GENCH0_TO: DMAMUX request generator channel 0 trigger overrun interrupt
      \arg        DMAMUX_INT_GENCH1_TO: DMAMUX request generator channel 1 trigger overrun interrupt
      \arg        DMAMUX_INT_GENCH2_TO: DMAMUX request generator channel 2 trigger overrun interrupt
      \arg        DMAMUX_INT_GENCH3_TO: DMAMUX request generator channel 3 trigger overrun interrupt
    \param[out] none
    \retval     none
*/
void dmamux_interrupt_enable(dmamux_interrupt_enum interrupt)
{
    DMAMUX_REG_VAL(interrupt) |= BIT(DMAMUX_BIT_POS(interrupt));
}

/*!
    \brief      disable DMAMUX interrupt (API_ID(0x004FU))
    \param[in]  interrupt: specify which interrupt to disable
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_INT_MUXCH0_SO: DMAMUX request multiplexer channel 0 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH1_SO: DMAMUX request multiplexer channel 1 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH2_SO: DMAMUX request multiplexer channel 2 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH3_SO: DMAMUX request multiplexer channel 3 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH4_SO: DMAMUX request multiplexer channel 4 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH5_SO: DMAMUX request multiplexer channel 5 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH6_SO: DMAMUX request multiplexer channel 6 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH7_SO: DMAMUX request multiplexer channel 7 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH8_SO: DMAMUX request multiplexer channel 8 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH9_SO: DMAMUX request multiplexer channel 9 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH10_SO: DMAMUX request multiplexer channel 10 synchronization overrun interrupt
      \arg        DMAMUX_INT_MUXCH11_SO: DMAMUX request multiplexer channel 11 synchronization overrun interrupt
      \arg        DMAMUX_INT_GENCH0_TO: DMAMUX request generator channel 0 trigger overrun interrupt
      \arg        DMAMUX_INT_GENCH1_TO: DMAMUX request generator channel 1 trigger overrun interrupt
      \arg        DMAMUX_INT_GENCH2_TO: DMAMUX request generator channel 2 trigger overrun interrupt
      \arg        DMAMUX_INT_GENCH3_TO: DMAMUX request generator channel 3 trigger overrun interrupt
    \param[out] none
    \retval     none
*/
void dmamux_interrupt_disable(dmamux_interrupt_enum interrupt)
{
    DMAMUX_REG_VAL(interrupt) &= ~BIT(DMAMUX_BIT_POS(interrupt));
}

/*!
    \brief      get DMAMUX interrupt flag (API_ID(0x0050U))
    \param[in]  int_flag: flag type
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_INT_FLAG_MUXCH0_SO: DMAMUX request multiplexer channel 0 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH1_SO: DMAMUX request multiplexer channel 1 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH2_SO: DMAMUX request multiplexer channel 2 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH3_SO: DMAMUX request multiplexer channel 3 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH4_SO: DMAMUX request multiplexer channel 4 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH5_SO: DMAMUX request multiplexer channel 5 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH6_SO: DMAMUX request multiplexer channel 6 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH7_SO: DMAMUX request multiplexer channel 7 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH8_SO: DMAMUX request multiplexer channel 8 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH9_SO: DMAMUX request multiplexer channel 9 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH10_SO: DMAMUX request multiplexer channel 10 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH11_SO: DMAMUX request multiplexer channel 11 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_GENCH0_TO: DMAMUX request generator channel 0 trigger overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_GENCH1_TO: DMAMUX request generator channel 1 trigger overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_GENCH2_TO: DMAMUX request generator channel 2 trigger overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_GENCH3_TO: DMAMUX request generator channel 3 trigger overrun interrupt flag
    \param[out] none
    \retval     FlagStatus: SET or RESET
*/
FlagStatus dmamux_interrupt_flag_get(dmamux_interrupt_flag_enum int_flag)
{
    FlagStatus reval;
    uint32_t intenable = 0U, flagstatus = 0U;

    /* get the interrupt enable bit status */
    intenable = (DMAMUX_REG_VAL2(int_flag) & BIT(DMAMUX_BIT_POS2(int_flag)));
    /* get the corresponding flag bit status */
    flagstatus = (DMAMUX_REG_VAL(int_flag) & BIT(DMAMUX_BIT_POS(int_flag)));

    if(flagstatus && intenable) {
        reval = SET;
    } else {
        reval = RESET;
    }

    return reval;
}

/*!
    \brief      clear DMAMUX interrupt flag (API_ID(0x0051U))
    \param[in]  int_flag: flag type
                only one parameter can be selected which is shown as below:
      \arg        DMAMUX_INT_FLAG_MUXCH0_SO: DMAMUX request multiplexer channel 0 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH1_SO: DMAMUX request multiplexer channel 1 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH2_SO: DMAMUX request multiplexer channel 2 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH3_SO: DMAMUX request multiplexer channel 3 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH4_SO: DMAMUX request multiplexer channel 4 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH5_SO: DMAMUX request multiplexer channel 5 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH6_SO: DMAMUX request multiplexer channel 6 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH7_SO: DMAMUX request multiplexer channel 7 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH8_SO: DMAMUX request multiplexer channel 8 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH9_SO: DMAMUX request multiplexer channel 9 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH10_SO: DMAMUX request multiplexer channel 10 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_MUXCH11_SO: DMAMUX request multiplexer channel 11 synchronization overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_GENCH0_TO: DMAMUX request generator channel 0 trigger overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_GENCH1_TO: DMAMUX request generator channel 1 trigger overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_GENCH2_TO: DMAMUX request generator channel 2 trigger overrun interrupt flag
      \arg        DMAMUX_INT_FLAG_GENCH3_TO: DMAMUX request generator channel 3 trigger overrun interrupt flag
    \param[out] none
    \retval     none
*/
void dmamux_interrupt_flag_clear(dmamux_interrupt_flag_enum int_flag)
{
    DMAMUX_REG_VAL3(int_flag) = BIT(DMAMUX_BIT_POS(int_flag));
}
