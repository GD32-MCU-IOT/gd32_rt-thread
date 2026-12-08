/*
 * Copyright (c) 2006-2026, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-12-08     RT-Thread    first implementation for GD32H77DI-EVAL
 */
#ifndef __BOARD_H__
#define __BOARD_H__

#include "gd32h77x_78x.h"
#include "drv_gpio.h"

#include "gd32h77x_78x_exti.h"
#include "drv_hard_i2c.h"
#include "drv_usart.h"
#include "drv_spi.h"

/* External SDRAM configuration */
#define EXT_SDRAM_BEGIN    (0xC0000000U) /* the beginning address of external SDRAM */
#define EXT_SDRAM_END      (EXT_SDRAM_BEGIN + (32U * 1024 * 1024)) /* the end address of external SDRAM */

/* GD32H77D SRAM Configuration
 * Main SRAM base address: 0x24000000
 * GD32H77D IWK7/IPK7: 512KB SRAM
 * GD32H77D IIK7: 256KB SRAM
 * TCM SRAM: 640KB (0x20000000 for ITCM, 0x20100000 for DTCM)
 */

// <o> Internal SRAM memory size[Kbytes] <256-512>
//  <i>Default: 512
#ifdef __ICCARM__
// Use *.icf ram symbol, to avoid hardcode.
extern char __ICFEDIT_region_RAM_end__;
#define GD32_SRAM_END          &__ICFEDIT_region_RAM_end__
#else
#define GD32_SRAM_SIZE         512
#define GD32_SRAM_END          (0x24000000 + GD32_SRAM_SIZE * 1024)
#endif

#ifdef __ARMCC_VERSION
extern int Image$$RW_IRAM1$$ZI$$Limit;
#define HEAP_BEGIN    (&Image$$RW_IRAM1$$ZI$$Limit)
#elif __ICCARM__
#pragma section="HEAP"
#define HEAP_BEGIN    (__segment_end("HEAP"))
#else
extern int __bss_end;
#define HEAP_BEGIN    (&__bss_end)
#endif

#define HEAP_END          GD32_SRAM_END

#endif /* __BOARD_H__ */
