/*!
    \file    gd32e53x_syscfg.h
    \brief   definitions for the SYSCFG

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

#ifndef GD32E53X_SYSCFG_H
#define GD32E53X_SYSCFG_H

#include "gd32e53x.h"

/* peripheral definitions */
#define SYSCFG                            SYSCFG_BASE                          /*!< SYSCFG base address */

/* registers definitions */
#define SYSCFG_CFG0                       REG32(SYSCFG + 0x00000000U)               /*!< configuration register 0 */
#define SYSCFG_CFG1                       REG32(SYSCFG + 0x00000004U)               /*!< configuration register 1 */
#define SYSCFG_LKCTL                      REG32(SYSCFG + 0x00000018U)               /*!< lockup control register */
#define SYSCFG_BUSTO                      REG32(SYSCFG + 0x0000001CU)               /*!< bus timeout register */
#define SYSCFG_ECCS0                      REG32(SYSCFG + 0x00000020U)               /*!< SRAM_ECC error status register 0 */
#define SYSCFG_FPUINTEN                   REG32(SYSCFG + 0x00000024U)               /*!< FPU interrupt enable register */
#define SYSCFG_SRAMWP0                    REG32(SYSCFG + 0x00000028U)               /*!< SRAM write protection register 0 */
#define SYSCFG_ECCS1                      REG32(SYSCFG + 0x0000002CU)               /*!< SRAM ECC error status register 1 */
#define SYSCFG_ECCCFG0                    REG32(SYSCFG + 0x00000030U)               /*!< SRAM ECC configuration register */
#define SYSCFG_ECCCFG1                    REG32(SYSCFG + 0x00000034U)               /*!< ECC configuration register */
#define SYSCFG_ECCCFG2                    REG32(SYSCFG + 0x00000038U)               /*!< SRAM ECC configuration register */
#define SYSCFG_ECCCFG3                    REG32(SYSCFG + 0x0000003CU)               /*!< SRAM ECC configuration register */
#define SYSCFG_BUSTOSTAT                  REG32(SYSCFG + 0x00000040U)               /*!< bus timeout states register */
#define SYSCFG_SRAMWP1                    REG32(SYSCFG + 0x00000044U)               /*!< SRAM write protection register 1 */
#define SYSCFG_TIMERCISEL                 REG32(SYSCFG + 0x00000048U)               /*!< timer input selection register */
#define SYSCFG_ECCCFG4                    REG32(SYSCFG + 0x0000004CU)               /*!< SRAM ECC configuration register */
#define SYSCFG_ECCCFG5                    REG32(SYSCFG + 0x00000050U)               /*!< SRAM ECC configuration register5 */
#define SYSCFG_TIMER0CFG0                 REG32(SYSCFG + 0x00000100U)               /*!< TIMER0 configuration register 0 */
#define SYSCFG_TIMER0CFG1                 REG32(SYSCFG + 0x00000104U)               /*!< TIMER0 configuration register 1 */
#define SYSCFG_TIMER0CFG2                 REG32(SYSCFG + 0x00000108U)               /*!< TIMER0 configuration register 2 */
#define SYSCFG_TIMER1CFG0                 REG32(SYSCFG + 0x0000010CU)               /*!< TIMER1 configuration register 0 */
#define SYSCFG_TIMER1CFG1                 REG32(SYSCFG + 0x00000110U)               /*!< TIMER1 configuration register 1 */
#define SYSCFG_TIMER1CFG2                 REG32(SYSCFG + 0x00000114U)               /*!< TIMER1 configuration register 2 */
#define SYSCFG_TIMER2CFG0                 REG32(SYSCFG + 0x00000118U)               /*!< TIMER2 configuration register 0 */
#define SYSCFG_TIMER2CFG1                 REG32(SYSCFG + 0x0000011CU)               /*!< TIMER2 configuration register 1 */
#define SYSCFG_TIMER2CFG2                 REG32(SYSCFG + 0x00000120U)               /*!< TIMER2 configuration register 2 */
#define SYSCFG_TIMER3CFG0                 REG32(SYSCFG + 0x00000124U)               /*!< TIMER3 configuration register 0 */
#define SYSCFG_TIMER3CFG1                 REG32(SYSCFG + 0x00000128U)               /*!< TIMER3 configuration register 1 */
#define SYSCFG_TIMER3CFG2                 REG32(SYSCFG + 0x0000012CU)               /*!< TIMER3 configuration register 2 */
#define SYSCFG_TIMER4CFG0                 REG32(SYSCFG + 0x00000130U)               /*!< TIMER4 configuration register 0 */
#define SYSCFG_TIMER4CFG1                 REG32(SYSCFG + 0x00000134U)               /*!< TIMER4 configuration register 1 */
#define SYSCFG_TIMER4CFG2                 REG32(SYSCFG + 0x00000138U)               /*!< TIMER4 configuration register 2 */
#define SYSCFG_TIMER7CFG0                 REG32(SYSCFG + 0x0000013CU)               /*!< TIMER7 configuration register 0 */
#define SYSCFG_TIMER7CFG1                 REG32(SYSCFG + 0x00000140U)               /*!< TIMER7 configuration register 1 */
#define SYSCFG_TIMER7CFG2                 REG32(SYSCFG + 0x00000144U)               /*!< TIMER7 configuration register 2 */
#define SYSCFG_TIMER9CFG0                 REG32(SYSCFG + 0x00000148U)               /*!< TIMER9 configuration register 0 */
#define SYSCFG_TIMER9CFG1                 REG32(SYSCFG + 0x0000014CU)               /*!< TIMER9 configuration register 1 */
#define SYSCFG_TIMER9CFG2                 REG32(SYSCFG + 0x00000150U)               /*!< TIMER9 configuration register 2 */
#define SYSCFG_TIMER10CFG0                REG32(SYSCFG + 0x00000154U)               /*!< TIMER10 configuration register 0 */
#define SYSCFG_TIMER10CFG1                REG32(SYSCFG + 0x00000158U)               /*!< TIMER10 configuration register 1 */
#define SYSCFG_TIMER10CFG2                REG32(SYSCFG + 0x0000015CU)               /*!< TIMER10 configuration register 2 */
#define SYSCFG_TIMER12CFG0                REG32(SYSCFG + 0x00000160U)               /*!< TIMER12 configuration register 0 */
#define SYSCFG_TIMER12CFG1                REG32(SYSCFG + 0x00000164U)               /*!< TIMER12 configuration register 1 */
#define SYSCFG_TIMER12CFG2                REG32(SYSCFG + 0x00000168U)               /*!< TIMER12 configuration register 2 */
#define SYSCFG_TIMER13CFG0                REG32(SYSCFG + 0x0000016CU)               /*!< TIMER13 configuration register 0 */
#define SYSCFG_TIMER13CFG1                REG32(SYSCFG + 0x00000170U)               /*!< TIMER13 configuration register 1 */
#define SYSCFG_TIMER13CFG2                REG32(SYSCFG + 0x00000174U)               /*!< TIMER13 configuration register 2 */
#define SYSCFG_TIMER14CFG0                REG32(SYSCFG + 0x00000178U)               /*!< TIMER14 configuration register 0 */
#define SYSCFG_TIMER14CFG1                REG32(SYSCFG + 0x0000017CU)               /*!< TIMER14 configuration register 1 */
#define SYSCFG_TIMER14CFG2                REG32(SYSCFG + 0x00000180U)               /*!< TIMER14 configuration register 2 */
#define SYSCFG_TIMER19CFG0                REG32(SYSCFG + 0x00000184U)               /*!< TIMER19 configuration register 0 */
#define SYSCFG_TIMER19CFG1                REG32(SYSCFG + 0x00000188U)               /*!< TIMER19 configuration register 1 */
#define SYSCFG_TIMER19CFG2                REG32(SYSCFG + 0x0000018CU)               /*!< TIMER19 configuration register 2 */
#define SYSCFG_TIMER40CFG0                REG32(SYSCFG + 0x00000190U)               /*!< TIMER40 configuration register 0 */
#define SYSCFG_TIMER40CFG1                REG32(SYSCFG + 0x00000194U)               /*!< TIMER40 configuration register 1 */
#define SYSCFG_TIMER40CFG2                REG32(SYSCFG + 0x00000198U)               /*!< TIMER40 configuration register 2 */
#define SYSCFG_TIMER41CFG0                REG32(SYSCFG + 0x0000019CU)               /*!< TIMER41 configuration register 0 */
#define SYSCFG_TIMER41CFG1                REG32(SYSCFG + 0x000001A0U)               /*!< TIMER41 configuration register 1 */
#define SYSCFG_TIMER41CFG2                REG32(SYSCFG + 0x000001A4U)               /*!< TIMER41 configuration register 2 */
#define SYSCFG_TIMER42CFG0                REG32(SYSCFG + 0x000001A8U)               /*!< TIMER42 configuration register 0 */
#define SYSCFG_TIMER42CFG1                REG32(SYSCFG + 0x000001ACU)               /*!< TIMER42 configuration register 1 */
#define SYSCFG_TIMER42CFG2                REG32(SYSCFG + 0x000001B0U)               /*!< TIMER42 configuration register 2 */
#define SYSCFG_TIMER43CFG0                REG32(SYSCFG + 0x000001B4U)               /*!< TIMER43 configuration register 0 */
#define SYSCFG_TIMER43CFG1                REG32(SYSCFG + 0x000001B8U)               /*!< TIMER43 configuration register 1 */
#define SYSCFG_TIMER43CFG2                REG32(SYSCFG + 0x000001BCU)               /*!< TIMER43 configuration register 2 */
#define SYSCFG_TIMER44CFG0                REG32(SYSCFG + 0x000001C0U)               /*!< TIMER44 configuration register 0 */
#define SYSCFG_TIMER44CFG1                REG32(SYSCFG + 0x000001C4U)               /*!< TIMER44 configuration register 1 */
#define SYSCFG_TIMER44CFG2                REG32(SYSCFG + 0x000001C8U)               /*!< TIMER44 configuration register 2 */

/* bits definitions */
/* SYSCFG_CFG0 */
#define SYSCFG_CFG0_BOOT_MODE             BITS(0,2)                            /*!< boot mode */

/* SYSCFG_CFG1 */
#define SYSCFG_CFG1_I2C2FMP               BIT(2)                               /*!< I2C2 Fm+ */
#define SYSCFG_CFG1_I2C1FMP               BIT(1)                               /*!< I2C1 Fm+ */
#define SYSCFG_CFG1_I2C0FMP               BIT(0)                               /*!< I2C0 Fm+ */

/* SYSCFG_LKCTL */
#define SYSCFG_LKCTL_IWAY1ECCMERRLK       BIT(16)                              /*!< ICACHE way1 SRAM ECC multi-bits non-correction error lock bit */
#define SYSCFG_LKCTL_DWAY1ECCMERRLK       BIT(15)                              /*!< DCACHE way1 SRAM ECC multi-bits non-correction error lock bit */
#define SYSCFG_LKCTL_IWAY0ECCMERRLK       BIT(14)                              /*!< ICACHE way0 SRAM ECC multi-bits non-correction error lock bit */
#define SYSCFG_LKCTL_DWAY0ECCMERRLK       BIT(13)                              /*!< DCACHE way0 SRAM ECC multi-bits non-correction error lock bit */
#define SYSCFG_LKCTL_SRAM0ECCMERRLK       BIT(12)                              /*!< SRAM0 ECC multi-bits non-correction error lockup bit */
#define SYSCFG_LKCTL_BKPSRAMECCMERRLK     BIT(7)                               /*!< BKPSRAM ECC multi-bits non-correction lockup bit */
#define SYSCFG_LKCTL_CPU_LOCK             BIT(6)                               /*!< CPU lockup bit */
#define SYSCFG_LKCTL_PVD_LOCK             BIT(2)                               /*!< programmable voltage detector lockup bit. */

/* SYSCFG_BUSTO */
#define SYSCFG_BUSTO_DMA1BUSTO            BIT(5)                               /*!< DMA1 bus timeout enable bit */
#define SYSCFG_BUSTO_DMA0BUSTO            BIT(4)                               /*!< DMA0 bus timeout enable bit */
#define SYSCFG_BUSTO_CPUSBUSSTO           BIT(3)                               /*!< CPU Sbus-Slow timeout enable bit */
#define SYSCFG_BUSTO_CPUSBUSFTO           BIT(2)                               /*!< CPU Sbus-Fast timeout enable bit */
#define SYSCFG_BUSTO_CPUCBUSSTO           BIT(1)                               /*!< CPU Cbus-Slow timeout enable bit */
#define SYSCFG_BUSTO_CPUCBUSFTO           BIT(0)                               /*!< CPU Cbus-Fast timeout enable bit */

/* SYSCFG_ECCS0 */
#define SYSCFG_ECCS0_DWAY1ECCERRBITS      BITS(26,31)                          /*!< indicates the error bit of the DCACHE way1 */
#define SYSCFG_ECCS0_DWAY0ECCERRBITS      BITS(20,25)                          /*!< indicates the error bit of the DCACHE way0 */
#define SYSCFG_ECCS0_IWAY1ECCERRBITS      BITS(14,19)                          /*!< indicates the error bit of the ICACHE way1 */
#define SYSCFG_ECCS0_IWAY0ECCERRBITS      BITS(8,13)                           /*!< indicates the error bit of the ICACHE way0 */

/* SYSCFG_FPUINTEN */
#define SYSCFG_FPUINTEN_IXIE              BIT(5)                               /*!< inexact interrupt enable bit */
#define SYSCFG_FPUINTEN_IDIE              BIT(4)                               /*!< input denormal interrupt enable bit */
#define SYSCFG_FPUINTEN_OVFIE             BIT(3)                               /*!< overflow interrupt enable bit */
#define SYSCFG_FPUINTEN_UFIE              BIT(2)                               /*!< underflow interrupt enable bit */
#define SYSCFG_FPUINTEN_DZIE              BIT(1)                               /*!< divide by 0 interrupt enable bit */
#define SYSCFG_FPUINTEN_IOPIE             BIT(0)                               /*!< invalid operation interrupt enable bit */

/* SYSCFG_SRAMWP0 */
#define SYSCFG_SRAMWP0_SRAM_P31WP         BIT(31)                              /*!< SRAM page 31 write protection */
#define SYSCFG_SRAMWP0_SRAM_P30WP         BIT(30)                              /*!< SRAM page 30 write protection */
#define SYSCFG_SRAMWP0_SRAM_P29WP         BIT(29)                              /*!< SRAM page 29 write protection */
#define SYSCFG_SRAMWP0_SRAM_P28WP         BIT(28)                              /*!< SRAM page 28 write protection */
#define SYSCFG_SRAMWP0_SRAM_P27WP         BIT(27)                              /*!< SRAM page 27 write protection */
#define SYSCFG_SRAMWP0_SRAM_P26WP         BIT(26)                              /*!< SRAM page 26 write protection */
#define SYSCFG_SRAMWP0_SRAM_P25WP         BIT(25)                              /*!< SRAM page 25 write protection */
#define SYSCFG_SRAMWP0_SRAM_P24WP         BIT(24)                              /*!< SRAM page 24 write protection */
#define SYSCFG_SRAMWP0_SRAM_P23WP         BIT(23)                              /*!< SRAM page 23 write protection */
#define SYSCFG_SRAMWP0_SRAM_P22WP         BIT(22)                              /*!< SRAM page 22 write protection */
#define SYSCFG_SRAMWP0_SRAM_P21WP         BIT(21)                              /*!< SRAM page 21 write protection */
#define SYSCFG_SRAMWP0_SRAM_P20WP         BIT(20)                              /*!< SRAM page 20 write protection */
#define SYSCFG_SRAMWP0_SRAM_P19WP         BIT(19)                              /*!< SRAM page 19 write protection */
#define SYSCFG_SRAMWP0_SRAM_P18WP         BIT(18)                              /*!< SRAM page 18 write protection */
#define SYSCFG_SRAMWP0_SRAM_P17WP         BIT(17)                              /*!< SRAM page 17 write protection */
#define SYSCFG_SRAMWP0_SRAM_P16WP         BIT(16)                              /*!< SRAM page 16 write protection */
#define SYSCFG_SRAMWP0_SRAM_P15WP         BIT(15)                              /*!< SRAM page 15 write protection */
#define SYSCFG_SRAMWP0_SRAM_P14WP         BIT(14)                              /*!< SRAM page 14 write protection */
#define SYSCFG_SRAMWP0_SRAM_P13WP         BIT(13)                              /*!< SRAM page 13 write protection */
#define SYSCFG_SRAMWP0_SRAM_P12WP         BIT(12)                              /*!< SRAM page 12 write protection */
#define SYSCFG_SRAMWP0_SRAM_P11WP         BIT(11)                              /*!< SRAM page 11 write protection */
#define SYSCFG_SRAMWP0_SRAM_P10WP         BIT(10)                              /*!< SRAM page 10 write protection */
#define SYSCFG_SRAMWP0_SRAM_P9WP          BIT(9)                               /*!< SRAM page 9 write protection */
#define SYSCFG_SRAMWP0_SRAM_P8WP          BIT(8)                               /*!< SRAM page 8 write protection */
#define SYSCFG_SRAMWP0_SRAM_P7WP          BIT(7)                               /*!< SRAM page 7 write protection */
#define SYSCFG_SRAMWP0_SRAM_P6WP          BIT(6)                               /*!< SRAM page 6 write protection */
#define SYSCFG_SRAMWP0_SRAM_P5WP          BIT(5)                               /*!< SRAM page 5 write protection */
#define SYSCFG_SRAMWP0_SRAM_P4WP          BIT(4)                               /*!< SRAM page 4 write protection */
#define SYSCFG_SRAMWP0_SRAM_P3WP          BIT(3)                               /*!< SRAM page 3 write protection */
#define SYSCFG_SRAMWP0_SRAM_P2WP          BIT(2)                               /*!< SRAM page 2 write protection */
#define SYSCFG_SRAMWP0_SRAM_P1WP          BIT(1)                               /*!< SRAM page 1 write protection */
#define SYSCFG_SRAMWP0_SRAM_P0WP          BIT(0)                               /*!< SRAM page 0 write protection */

/* SYSCFG_SRAMWP1 */
#define SYSCFG_SRAMWP1_SRAM_P63WP         BIT(31)                              /*!< SRAM page 63 write protection */
#define SYSCFG_SRAMWP1_SRAM_P62WP         BIT(30)                              /*!< SRAM page 62 write protection */
#define SYSCFG_SRAMWP1_SRAM_P61WP         BIT(29)                              /*!< SRAM page 61 write protection */
#define SYSCFG_SRAMWP1_SRAM_P60WP         BIT(28)                              /*!< SRAM page 60 write protection */
#define SYSCFG_SRAMWP1_SRAM_P59WP         BIT(27)                              /*!< SRAM page 59 write protection */
#define SYSCFG_SRAMWP1_SRAM_P58WP         BIT(26)                              /*!< SRAM page 58 write protection */
#define SYSCFG_SRAMWP1_SRAM_P57WP         BIT(25)                              /*!< SRAM page 57 write protection */
#define SYSCFG_SRAMWP1_SRAM_P56WP         BIT(24)                              /*!< SRAM page 56 write protection */
#define SYSCFG_SRAMWP1_SRAM_P55WP         BIT(23)                              /*!< SRAM page 55 write protection */
#define SYSCFG_SRAMWP1_SRAM_P54WP         BIT(22)                              /*!< SRAM page 54 write protection */
#define SYSCFG_SRAMWP1_SRAM_P53WP         BIT(21)                              /*!< SRAM page 53 write protection */
#define SYSCFG_SRAMWP1_SRAM_P52WP         BIT(20)                              /*!< SRAM page 52 write protection */
#define SYSCFG_SRAMWP1_SRAM_P51WP         BIT(19)                              /*!< SRAM page 51 write protection */
#define SYSCFG_SRAMWP1_SRAM_P50WP         BIT(18)                              /*!< SRAM page 50 write protection */
#define SYSCFG_SRAMWP1_SRAM_P49WP         BIT(17)                              /*!< SRAM page 49 write protection */
#define SYSCFG_SRAMWP1_SRAM_P48WP         BIT(16)                              /*!< SRAM page 48 write protection */
#define SYSCFG_SRAMWP1_SRAM_P47WP         BIT(15)                              /*!< SRAM page 47 write protection */
#define SYSCFG_SRAMWP1_SRAM_P46WP         BIT(14)                              /*!< SRAM page 46 write protection */
#define SYSCFG_SRAMWP1_SRAM_P45WP         BIT(13)                              /*!< SRAM page 45 write protection */
#define SYSCFG_SRAMWP1_SRAM_P44WP         BIT(12)                              /*!< SRAM page 44 write protection */
#define SYSCFG_SRAMWP1_SRAM_P43WP         BIT(11)                              /*!< SRAM page 43 write protection */
#define SYSCFG_SRAMWP1_SRAM_P42WP         BIT(10)                              /*!< SRAM page 42 write protection */
#define SYSCFG_SRAMWP1_SRAM_P41WP         BIT(9)                               /*!< SRAM page 41 write protection */
#define SYSCFG_SRAMWP1_SRAM_P40WP         BIT(8)                               /*!< SRAM page 40 write protection */
#define SYSCFG_SRAMWP1_SRAM_P39WP         BIT(7)                               /*!< SRAM page 39 write protection */
#define SYSCFG_SRAMWP1_SRAM_P38WP         BIT(6)                               /*!< SRAM page 38 write protection */
#define SYSCFG_SRAMWP1_SRAM_P37WP         BIT(5)                               /*!< SRAM page 37 write protection */
#define SYSCFG_SRAMWP1_SRAM_P36WP         BIT(4)                               /*!< SRAM page 36 write protection */
#define SYSCFG_SRAMWP1_SRAM_P35WP         BIT(3)                               /*!< SRAM page 35 write protection */
#define SYSCFG_SRAMWP1_SRAM_P34WP         BIT(2)                               /*!< SRAM page 34 write protection */
#define SYSCFG_SRAMWP1_SRAM_P33WP         BIT(1)                               /*!< SRAM page 33 write protection */
#define SYSCFG_SRAMWP1_SRAM_P32WP         BIT(0)                               /*!< SRAM page 32 write protection */

/* SYSCFG_ECCS1 */
#define SYSCFG_ECCS1_DWAY1ECCSEIF         BIT(11)                              /*!< DCACHE way1 SRAM single-bit correction event flag */
#define SYSCFG_ECCS1_DWAY1ECCMEIF         BIT(10)                              /*!< DCACHE way1 SRAM multi-bits non-correction error flag */
#define SYSCFG_ECCS1_DWAY0ECCSEIF         BIT(9)                               /*!< DCACHE way0 SRAM single-bit correction event flag */
#define SYSCFG_ECCS1_DWAY0ECCMEIF         BIT(8)                               /*!< DCACHE way0 SRAM multi-bits non-correction error flag */
#define SYSCFG_ECCS1_IWAY1ECCSEIF         BIT(7)                               /*!< ICACHE way1 SRAM single-bit correction event flag */
#define SYSCFG_ECCS1_IWAY1ECCMEIF         BIT(6)                               /*!< ICACHE way1 SRAM multi-bits non-correction error flag */
#define SYSCFG_ECCS1_IWAY0ECCSEIF         BIT(5)                               /*!< ICACHE way0 SRAM single-bit correction event flag */
#define SYSCFG_ECCS1_IWAY0ECCMEIF         BIT(4)                               /*!< ICACHE way0 SRAM multi-bits non-correction error flag */
#define SYSCFG_ECCS1_BKPECCSEIF           BIT(3)                               /*!< BKPSRAM single-bit correction event flag */
#define SYSCFG_ECCS1_BKPECCMEIF           BIT(2)                               /*!< BKPSRAM multi-bits non-correction error flag */
#define SYSCFG_ECCS1_SRAM0ECCSEIF         BIT(1)                               /*!< SRAM0 single bit correction error flag */
#define SYSCFG_ECCS1_SRAM0ECCMEIF         BIT(0)                               /*!< SRAM0 multi-bits non-correction error flag */

/* SYSCFG_ECCCFG0 */
#define SYSCFG_ECCCFG0_SRAM0ECCEADDR      BITS(18,31)                          /*!< record the faulting system address where the last SRAM ECC event on SRAM0 occurred. */
#define SYSCFG_ECCCFG0_ECCSERRBITS        BITS(10,15)                          /*!< indicates the error bit */
#define SYSCFG_ECCCFG0_SRAM0ECCSEIE       BIT(4)                               /*!< SRAM0 single bit correction error NMI interrupt enable */
#define SYSCFG_ECCCFG0_SRAM0ECCMEIE       BIT(3)                               /*!< SRAM0 multi-bits non-correction error NMI interrupt enable */
#define SYSCFG_ECCCFG0_FLASHECCMEIE       BIT(0)                               /*!< flash multi-bits non-correction error NMI interrupt enable */

/* SYSCFG_ECCCFG1 */
#define SYSCFG_ECCCFG1_BKPECCEADDR        BITS(19,28)                          /*!< indicates the last ECC event on BKPSRAM occurred */
#define SYSCFG_ECCCFG1_BKPECCERRBITS      BITS(10,15)                          /*!< indicates the error bit of the BKPSRAM */
#define SYSCFG_ECCCFG1_BKPECCSEIE         BIT(4)                               /*!< BKPSRAM single bit correction error interrupt enable */
#define SYSCFG_ECCCFG1_BKPECCMEIE         BIT(3)                               /*!< BKPSRAM multi-bits non-correction error NMI interrupt enable */

/* SYSCFG_ECCCFG2 */
#define SYSCFG_ECCCFG2_IWAY0ECCEADDR      BITS(2,31)                           /*!< indicates the last ECC event on ICACHE way0 SRAM occurred. */
#define SYSCFG_ECCCFG2_IWAY0ECCSEIE       BIT(1)                               /*!< ICACHE way0 single bit correction error interrupt enable */
#define SYSCFG_ECCCFG2_IWAY0ECCMEIE       BIT(0)                               /*!< ICACHE way0 multi-bits non-correction error NMI interrupt enable */

/* SYSCFG_ECCCFG3 */
#define SYSCFG_ECCCFG3_IWAY1ECCEADDR      BITS(2,31)                           /*!< indicates the last ECC event on ICACHE way1 SRAM occurred */
#define SYSCFG_ECCCFG3_IWAY1ECCSEIE       BIT(1)                               /*!< ICACHE way1 single bit correction error interrupt enable */
#define SYSCFG_ECCCFG3_IWAY1ECCMEIE       BIT(0)                               /*!< ICACHE way1 multi-bits non-correction error NMI interrupt enable */

/* SYSCFG_BUSTOSTAT */
#define SYSCFG_BUSTOSTAT_DMA1BUSTOF       BIT(5)                               /*!< DMA1 bus timeout flag */
#define SYSCFG_BUSTOSTAT_DMA0BUSTOF       BIT(4)                               /*!< DMA0 bus timeout flag */
#define SYSCFG_BUSTOSTAT_CPUSBUSSTOF      BIT(3)                               /*!< CPU Sbus-Slow timeout flag */
#define SYSCFG_BUSTOSTAT_CPUSBUSFTOF      BIT(2)                               /*!< CPU Sbus-Fast timeout flag */
#define SYSCFG_BUSTOSTAT_CPUCBUSSTOF      BIT(1)                               /*!< CPU Cbus-Slow timeout flag */
#define SYSCFG_BUSTOSTAT_CPUCBUSFTOF      BIT(0)                               /*!< CPU Cbus-Fast timeout flag */

/* SYSCFG_TIMERCISEL */
#define SYSCFG_TIMERCISEL_TIMER42_CI1_SEL BITS(28,29)                          /*!< TIMER42 channel 1 input selection */
#define SYSCFG_TIMERCISEL_TIMER42_CI0_SEL BITS(24,26)                          /*!< TIMER42 channel 0 input selection */
#define SYSCFG_TIMERCISEL_TIMER41_CI1_SEL BITS(20,21)                          /*!< TIMER41 channel 1 input selection */
#define SYSCFG_TIMERCISEL_TIMER41_CI0_SEL BITS(16,18)                          /*!< TIMER41 channel 0 input selection */
#define SYSCFG_TIMERCISEL_TIMER40_CI1_SEL BITS(12,13)                          /*!< TIMER40 channel 1 input selection */
#define SYSCFG_TIMERCISEL_TIMER40_CI0_SEL BITS(8,10)                           /*!< TIMER40 channel 0 input selection */
#define SYSCFG_TIMERCISEL_TIMER14_CI1_SEL BITS(4,5)                            /*!< TIMER14 channel 1 input selection */
#define SYSCFG_TIMERCISEL_TIMER14_CI0_SEL BITS(0,2)                            /*!< TIMER14 channel 0 input selection */

/* SYSCFG_ECCCFG4 */
#define SYSCFG_ECCCFG4_DWAY0ECCEADDR      BITS(2,31)                           /*!< indicates the last ECC event on DCACHE way0 SRAM occurred */
#define SYSCFG_ECCCFG4_DWAY0ECCSEIE       BIT(1)                               /*!< DCACHE way0 single bit correction error interrupt enable */
#define SYSCFG_ECCCFG4_DWAY0ECCMEIE       BIT(0)                               /*!< DCACHE way0 multi-bits non-correction error NMI interrupt enable */

/* SYSCFG_ECCCFG5 */
#define SYSCFG_ECCCFG5_DWAY1ECCEADDR      BITS(2,31)                           /*!< indicates the last ECC event on DCACHE way1 SRAM occurred */
#define SYSCFG_ECCCFG5_DWAY1ECCSEIE       BIT(1)                               /*!< DCACHE way1 single bit correction error interrupt enable */
#define SYSCFG_ECCCFG5_DWAY1ECCMEIE       BIT(0)                               /*!< DCACHE way1 multi-bits non-correction error NMI interrupt enable */

/* SYSCFG_TIMERxCFG0 (x=0, 1, 2, 3, 4, 7, 9, 10, 12, 13, 14, 19, 40~44) */
#define SYSCFG_TIMERCFG0_TSCFG5           BITS(26,30)                          /*!< event mode configuration */
#define SYSCFG_TIMERCFG0_TSCFG4           BITS(21,25)                          /*!< pause mode configuration */
#define SYSCFG_TIMERCFG0_TSCFG3           BITS(16,20)                          /*!< restart mode configuration */
#define SYSCFG_TIMERCFG0_TSCFG2           BITS(10,14)                          /*!< quadrature decoder mode 2 configuration */
#define SYSCFG_TIMERCFG0_TSCFG1           BITS(5,9)                            /*!< quadrature decoder mode 1 configuration */
#define SYSCFG_TIMERCFG0_TSCFG0           BITS(0,4)                            /*!< quadrature decoder mode 0 configuration */

/* SYSCFG_TIMERxCFG1 (x=0, 1, 2, 3, 4, 7, 9, 10, 12, 13, 14, 19, 40~44) */
#define SYSCFG_TIMERCFG1_TSCFG11          BITS(26,30)                          /*!< decoder mode 2 or quadrature decoder mode 4 configuration */
#define SYSCFG_TIMERCFG1_TSCFG10          BITS(21,25)                          /*!< decoder mode 1 or quadrature decoder mode 3 configuration */
#define SYSCFG_TIMERCFG1_TSCFG9           BITS(16,20)                          /*!< decoder mode 0 or decoder mode 3 configuration */
#define SYSCFG_TIMERCFG1_TSCFG7           BITS(5,9)                            /*!< restart and event mode configuration */
#define SYSCFG_TIMERCFG1_TSCFG6           BITS(0,4)                            /*!< external clock mode 0 configuration */

/* SYSCFG_TIMERxCFG2 (x=0, 1, 2, 3, 4, 7, 9, 10, 12, 13, 14, 19, 40~44) */
#define SYSCFG_TIMERCFG2_TSCFG15          BITS(16,20)                          /*!< internal trigger input source configuration */
#define SYSCFG_TIMERCFG2_TSCFG14          BITS(10,14)                          /*!< quadrature decoder mode 4 or encoder mode x1 configuration */
#define SYSCFG_TIMERCFG2_TSCFG13          BITS(5,9)                            /*!< quadrature decoder mode 3 or encoder mode x1 configuration */
#define SYSCFG_TIMERCFG2_TSCFG12          BITS(0,4)                            /*!< decoder mode 3 or encoder mode directional clock configuration */

/* constants definitions */
/* I2Cx fast mode plus enable definitions */
#define SYSCFG_I2C0_FMP                     SYSCFG_CFG1_I2C0FMP                /*!< I2C0 fast mode plus */
#define SYSCFG_I2C1_FMP                     SYSCFG_CFG1_I2C1FMP                /*!< I2C1 fast mode plus */
#define SYSCFG_I2C2_FMP                     SYSCFG_CFG1_I2C2FMP                /*!< I2C2 fast mode plus */

/* lockup enable */
#define SYSCFG_LOCKUP_PVD                 SYSCFG_LKCTL_PVD_LOCK                /*!< programmable voltage detector lockup */
#define SYSCFG_LOCKUP_CPU                 SYSCFG_LKCTL_CPU_LOCK                /*!< CPU lockup */
#define SYSCFG_LOCKUP_BKPSRAM_ECCMERR     SYSCFG_LKCTL_BKPSRAMECCMERRLK        /*!< BKPSRAM ECC multi-bits error lockup */
#define SYSCFG_LOCKUP_SRAM0_ECCMERR       SYSCFG_LKCTL_SRAM0ECCMERRLK          /*!< SRAM0 ECC multi-bits error lockup */
#define SYSCFG_LOCKUP_DCACHE_WAY0_ECCMERR SYSCFG_LKCTL_DWAY0ECCMERRLK          /*!< DCACHE way0 ECC multi-bits error lockup */
#define SYSCFG_LOCKUP_ICACHE_WAY0_ECCMERR SYSCFG_LKCTL_IWAY0ECCMERRLK          /*!< ICACHE way0 ECC multi-bits error lockup */
#define SYSCFG_LOCKUP_DCACHE_WAY1_ECCMERR SYSCFG_LKCTL_DWAY1ECCMERRLK          /*!< DCACHE way1 ECC multi-bits error lockup */
#define SYSCFG_LOCKUP_ICACHE_WAY1_ECCMERR SYSCFG_LKCTL_IWAY1ECCMERRLK          /*!< ICACHE way1 ECC multi-bits error lockup */

/* bus timeout enable */
#define SYSCFG_BUSTO_CPUCBUS_FAST         SYSCFG_BUSTO_CPUCBUSFTO              /*!< CPU Cbus-Fast timeout enable */
#define SYSCFG_BUSTO_CPUCBUS_SLOW         SYSCFG_BUSTO_CPUCBUSSTO              /*!< CPU Cbus-Slow timeout enable */
#define SYSCFG_BUSTO_CPUSBUS_FAST         SYSCFG_BUSTO_CPUSBUSFTO              /*!< CPU Sbus-Fast timeout enable */
#define SYSCFG_BUSTO_CPUSBUS_SLOW         SYSCFG_BUSTO_CPUSBUSSTO              /*!< CPU Sbus-Slow timeout enable */
#define SYSCFG_BUSTO_DMA0                 SYSCFG_BUSTO_DMA0BUSTO               /*!< DMA0 bus timeout enable */
#define SYSCFG_BUSTO_DMA1                 SYSCFG_BUSTO_DMA1BUSTO               /*!< DMA1 bus timeout enable */

/* FPU interrupt enable */
#define SYSCFG_FPUINT_INVALID_OPERATION    SYSCFG_FPUINTEN_IOPIE               /*!< invalid operation interrupt enable */
#define SYSCFG_FPUINT_DIV0                 SYSCFG_FPUINTEN_DZIE                /*!< divide-by-zero interrupt enable */
#define SYSCFG_FPUINT_UNDERFLOW            SYSCFG_FPUINTEN_UFIE                /*!< underflow interrupt enable */
#define SYSCFG_FPUINT_OVERFLOW             SYSCFG_FPUINTEN_OVFIE               /*!< overflow interrupt enable */
#define SYSCFG_FPUINT_INPUT_ABNORMAL       SYSCFG_FPUINTEN_IDIE                /*!< input abnormal interrupt enable */
#define SYSCFG_FPUINT_INEXACT              SYSCFG_FPUINTEN_IXIE                /*!< inexact interrupt enable */

/* SRAM page write protection */
#define SYSCFG_SRAM_PAGE_0                SYSCFG_SRAMWP0_SRAM_P0WP             /*!< SRAM page 0 write protection */
#define SYSCFG_SRAM_PAGE_1                SYSCFG_SRAMWP0_SRAM_P1WP             /*!< SRAM page 1 write protection */
#define SYSCFG_SRAM_PAGE_2                SYSCFG_SRAMWP0_SRAM_P2WP             /*!< SRAM page 2 write protection */
#define SYSCFG_SRAM_PAGE_3                SYSCFG_SRAMWP0_SRAM_P3WP             /*!< SRAM page 3 write protection */
#define SYSCFG_SRAM_PAGE_4                SYSCFG_SRAMWP0_SRAM_P4WP             /*!< SRAM page 4 write protection */
#define SYSCFG_SRAM_PAGE_5                SYSCFG_SRAMWP0_SRAM_P5WP             /*!< SRAM page 5 write protection */
#define SYSCFG_SRAM_PAGE_6                SYSCFG_SRAMWP0_SRAM_P6WP             /*!< SRAM page 6 write protection */
#define SYSCFG_SRAM_PAGE_7                SYSCFG_SRAMWP0_SRAM_P7WP             /*!< SRAM page 7 write protection */
#define SYSCFG_SRAM_PAGE_8                SYSCFG_SRAMWP0_SRAM_P8WP             /*!< SRAM page 8 write protection */
#define SYSCFG_SRAM_PAGE_9                SYSCFG_SRAMWP0_SRAM_P9WP             /*!< SRAM page 9 write protection */
#define SYSCFG_SRAM_PAGE_10               SYSCFG_SRAMWP0_SRAM_P10WP            /*!< SRAM page 10 write protection */
#define SYSCFG_SRAM_PAGE_11               SYSCFG_SRAMWP0_SRAM_P11WP            /*!< SRAM page 11 write protection */
#define SYSCFG_SRAM_PAGE_12               SYSCFG_SRAMWP0_SRAM_P12WP            /*!< SRAM page 12 write protection */
#define SYSCFG_SRAM_PAGE_13               SYSCFG_SRAMWP0_SRAM_P13WP            /*!< SRAM page 13 write protection */
#define SYSCFG_SRAM_PAGE_14               SYSCFG_SRAMWP0_SRAM_P14WP            /*!< SRAM page 14 write protection */
#define SYSCFG_SRAM_PAGE_15               SYSCFG_SRAMWP0_SRAM_P15WP            /*!< SRAM page 15 write protection */
#define SYSCFG_SRAM_PAGE_16               SYSCFG_SRAMWP0_SRAM_P16WP            /*!< SRAM page 16 write protection */
#define SYSCFG_SRAM_PAGE_17               SYSCFG_SRAMWP0_SRAM_P17WP            /*!< SRAM page 17 write protection */
#define SYSCFG_SRAM_PAGE_18               SYSCFG_SRAMWP0_SRAM_P18WP            /*!< SRAM page 18 write protection */
#define SYSCFG_SRAM_PAGE_19               SYSCFG_SRAMWP0_SRAM_P19WP            /*!< SRAM page 19 write protection */
#define SYSCFG_SRAM_PAGE_20               SYSCFG_SRAMWP0_SRAM_P20WP            /*!< SRAM page 20 write protection */
#define SYSCFG_SRAM_PAGE_21               SYSCFG_SRAMWP0_SRAM_P21WP            /*!< SRAM page 21 write protection */
#define SYSCFG_SRAM_PAGE_22               SYSCFG_SRAMWP0_SRAM_P22WP            /*!< SRAM page 22 write protection */
#define SYSCFG_SRAM_PAGE_23               SYSCFG_SRAMWP0_SRAM_P23WP            /*!< SRAM page 23 write protection */
#define SYSCFG_SRAM_PAGE_24               SYSCFG_SRAMWP0_SRAM_P24WP            /*!< SRAM page 24 write protection */
#define SYSCFG_SRAM_PAGE_25               SYSCFG_SRAMWP0_SRAM_P25WP            /*!< SRAM page 25 write protection */
#define SYSCFG_SRAM_PAGE_26               SYSCFG_SRAMWP0_SRAM_P26WP            /*!< SRAM page 26 write protection */
#define SYSCFG_SRAM_PAGE_27               SYSCFG_SRAMWP0_SRAM_P27WP            /*!< SRAM page 27 write protection */
#define SYSCFG_SRAM_PAGE_28               SYSCFG_SRAMWP0_SRAM_P28WP            /*!< SRAM page 28 write protection */
#define SYSCFG_SRAM_PAGE_29               SYSCFG_SRAMWP0_SRAM_P29WP            /*!< SRAM page 29 write protection */
#define SYSCFG_SRAM_PAGE_30               SYSCFG_SRAMWP0_SRAM_P30WP            /*!< SRAM page 30 write protection */
#define SYSCFG_SRAM_PAGE_31               SYSCFG_SRAMWP0_SRAM_P31WP            /*!< SRAM page 31 write protection */
#define SYSCFG_SRAM_PAGE_32               SYSCFG_SRAMWP1_SRAM_P32WP            /*!< SRAM page 32 write protection */
#define SYSCFG_SRAM_PAGE_33               SYSCFG_SRAMWP1_SRAM_P33WP            /*!< SRAM page 33 write protection */
#define SYSCFG_SRAM_PAGE_34               SYSCFG_SRAMWP1_SRAM_P34WP            /*!< SRAM page 34 write protection */
#define SYSCFG_SRAM_PAGE_35               SYSCFG_SRAMWP1_SRAM_P35WP            /*!< SRAM page 35 write protection */
#define SYSCFG_SRAM_PAGE_36               SYSCFG_SRAMWP1_SRAM_P36WP            /*!< SRAM page 36 write protection */
#define SYSCFG_SRAM_PAGE_37               SYSCFG_SRAMWP1_SRAM_P37WP            /*!< SRAM page 37 write protection */
#define SYSCFG_SRAM_PAGE_38               SYSCFG_SRAMWP1_SRAM_P38WP            /*!< SRAM page 38 write protection */
#define SYSCFG_SRAM_PAGE_39               SYSCFG_SRAMWP1_SRAM_P39WP            /*!< SRAM page 39 write protection */
#define SYSCFG_SRAM_PAGE_40               SYSCFG_SRAMWP1_SRAM_P40WP            /*!< SRAM page 40 write protection */
#define SYSCFG_SRAM_PAGE_41               SYSCFG_SRAMWP1_SRAM_P41WP            /*!< SRAM page 41 write protection */
#define SYSCFG_SRAM_PAGE_42               SYSCFG_SRAMWP1_SRAM_P42WP            /*!< SRAM page 42 write protection */
#define SYSCFG_SRAM_PAGE_43               SYSCFG_SRAMWP1_SRAM_P43WP            /*!< SRAM page 43 write protection */
#define SYSCFG_SRAM_PAGE_44               SYSCFG_SRAMWP1_SRAM_P44WP            /*!< SRAM page 44 write protection */
#define SYSCFG_SRAM_PAGE_45               SYSCFG_SRAMWP1_SRAM_P45WP            /*!< SRAM page 45 write protection */
#define SYSCFG_SRAM_PAGE_46               SYSCFG_SRAMWP1_SRAM_P46WP            /*!< SRAM page 46 write protection */
#define SYSCFG_SRAM_PAGE_47               SYSCFG_SRAMWP1_SRAM_P47WP            /*!< SRAM page 47 write protection */
#define SYSCFG_SRAM_PAGE_48               SYSCFG_SRAMWP1_SRAM_P48WP            /*!< SRAM page 48 write protection */
#define SYSCFG_SRAM_PAGE_49               SYSCFG_SRAMWP1_SRAM_P49WP            /*!< SRAM page 49 write protection */
#define SYSCFG_SRAM_PAGE_50               SYSCFG_SRAMWP1_SRAM_P50WP            /*!< SRAM page 50 write protection */
#define SYSCFG_SRAM_PAGE_51               SYSCFG_SRAMWP1_SRAM_P51WP            /*!< SRAM page 51 write protection */
#define SYSCFG_SRAM_PAGE_52               SYSCFG_SRAMWP1_SRAM_P52WP            /*!< SRAM page 52 write protection */
#define SYSCFG_SRAM_PAGE_53               SYSCFG_SRAMWP1_SRAM_P53WP            /*!< SRAM page 53 write protection */
#define SYSCFG_SRAM_PAGE_54               SYSCFG_SRAMWP1_SRAM_P54WP            /*!< SRAM page 54 write protection */
#define SYSCFG_SRAM_PAGE_55               SYSCFG_SRAMWP1_SRAM_P55WP            /*!< SRAM page 55 write protection */
#define SYSCFG_SRAM_PAGE_56               SYSCFG_SRAMWP1_SRAM_P56WP            /*!< SRAM page 56 write protection */
#define SYSCFG_SRAM_PAGE_57               SYSCFG_SRAMWP1_SRAM_P57WP            /*!< SRAM page 57 write protection */
#define SYSCFG_SRAM_PAGE_58               SYSCFG_SRAMWP1_SRAM_P58WP            /*!< SRAM page 58 write protection */
#define SYSCFG_SRAM_PAGE_59               SYSCFG_SRAMWP1_SRAM_P59WP            /*!< SRAM page 59 write protection */
#define SYSCFG_SRAM_PAGE_60               SYSCFG_SRAMWP1_SRAM_P60WP            /*!< SRAM page 60 write protection */
#define SYSCFG_SRAM_PAGE_61               SYSCFG_SRAMWP1_SRAM_P61WP            /*!< SRAM page 61 write protection */
#define SYSCFG_SRAM_PAGE_62               SYSCFG_SRAMWP1_SRAM_P62WP            /*!< SRAM page 62 write protection */
#define SYSCFG_SRAM_PAGE_63               SYSCFG_SRAMWP1_SRAM_P63WP            /*!< SRAM page 63 write protection */

/* SRAM write protection register selection */
#define SYSCFG_SRAM_WP_REG0               ((uint32_t)0x00000000U)               /*!< SRAMWP0 register (page 0-31) */
#define SYSCFG_SRAM_WP_REG1               ((uint32_t)0x00000001U)               /*!< SRAMWP1 register (page 32-63) */

/* ECC flags */
#define SYSCFG_FLAG_SRAM0_ECCME           SYSCFG_ECCS1_SRAM0ECCMEIF            /*!< SRAM0 multi-bits non-correction error flag */
#define SYSCFG_FLAG_SRAM0_ECCSE           SYSCFG_ECCS1_SRAM0ECCSEIF            /*!< SRAM0 single bit correction error flag */
#define SYSCFG_FLAG_BKPSRAM_ECCME         SYSCFG_ECCS1_BKPECCMEIF              /*!< BKPSRAM multi-bits non-correction error flag */
#define SYSCFG_FLAG_BKPSRAM_ECCSE         SYSCFG_ECCS1_BKPECCSEIF              /*!< BKPSRAM single-bit correction event flag */
#define SYSCFG_FLAG_ICACHE_WAY0_ECCME     SYSCFG_ECCS1_IWAY0ECCMEIF            /*!< ICACHE way0 SRAM multi-bits non-correction error flag */
#define SYSCFG_FLAG_ICACHE_WAY0_ECCSE     SYSCFG_ECCS1_IWAY0ECCSEIF            /*!< ICACHE way0 SRAM single-bit correction event flag */
#define SYSCFG_FLAG_DCACHE_WAY0_ECCME     SYSCFG_ECCS1_DWAY0ECCMEIF            /*!< DCACHE way0 SRAM multi-bits non-correction error flag */
#define SYSCFG_FLAG_DCACHE_WAY0_ECCSE     SYSCFG_ECCS1_DWAY0ECCSEIF            /*!< DCACHE way0 SRAM single-bit correction event flag */
#define SYSCFG_FLAG_ICACHE_WAY1_ECCME     SYSCFG_ECCS1_IWAY1ECCMEIF            /*!< ICACHE way1 SRAM multi-bits non-correction error flag */
#define SYSCFG_FLAG_ICACHE_WAY1_ECCSE     SYSCFG_ECCS1_IWAY1ECCSEIF            /*!< ICACHE way1 SRAM single-bit correction event flag */
#define SYSCFG_FLAG_DCACHE_WAY1_ECCME     SYSCFG_ECCS1_DWAY1ECCMEIF            /*!< DCACHE way1 SRAM multi-bits non-correction error flag */
#define SYSCFG_FLAG_DCACHE_WAY1_ECCSE     SYSCFG_ECCS1_DWAY1ECCSEIF            /*!< DCACHE way1 SRAM single-bit correction event flag */

/* bus timeout flags */
#define SYSCFG_FLAG_CPUCBUS_FAST_TO       SYSCFG_BUSTOSTAT_CPUCBUSFTOF         /*!< CPU Cbus-Fast timeout flag */
#define SYSCFG_FLAG_CPUCBUS_SLOW_TO       SYSCFG_BUSTOSTAT_CPUCBUSSTOF         /*!< CPU Cbus-Slow timeout flag */
#define SYSCFG_FLAG_CPUSBUS_FAST_TO       SYSCFG_BUSTOSTAT_CPUSBUSFTOF         /*!< CPU Sbus-Fast timeout flag */
#define SYSCFG_FLAG_CPUSBUS_SLOW_TO       SYSCFG_BUSTOSTAT_CPUSBUSSTOF         /*!< CPU Sbus-Slow timeout flag */
#define SYSCFG_FLAG_DMA0_BUSTO            SYSCFG_BUSTOSTAT_DMA0BUSTOF          /*!< DMA0 bus timeout flag */
#define SYSCFG_FLAG_DMA1_BUSTO            SYSCFG_BUSTOSTAT_DMA1BUSTOF          /*!< DMA1 bus timeout flag */

/* define the SYSCFG bit position and its register index offset */
#define SYSCFG_REGIDX_BIT(regidx, bitpos)    (((uint32_t)(regidx) << 6U) | (uint32_t)(bitpos))
#define SYSCFG_REG_VAL(offset)               REG32(SYSCFG + (((uint32_t)(offset) & 0xFFFFU) >> 6U))
#define SYSCFG_BIT_POS(val)                  ((uint32_t)(val) & 0x1FU)
#define SYSCFG_REGIDX_BIT2(regidx, bitpos, regidx2, bitpos2)   (((uint32_t)(regidx2) << 22U) | ((uint32_t)(bitpos2) << 16U) \
                                                              | (((uint32_t)(regidx) << 6U) | (uint32_t)(bitpos)))
#define SYSCFG_REG_VAL2(offset)              REG32(SYSCFG + ((uint32_t)(offset) >> 22U))
#define SYSCFG_BIT_POS2(val)                 (((uint32_t)(val) >> 16U) & 0x1FU)

/* SYSCFG register offsets */
#define SYSCFG_ECCS1_REG_OFFSET            0x0000002CU                          /*!< ECCS1 register offset */
#define SYSCFG_ECCCFG0_REG_OFFSET          0x00000030U                          /*!< ECCCFG0 register offset */
#define SYSCFG_ECCCFG1_REG_OFFSET          0x00000034U                          /*!< ECCCFG1 register offset */
#define SYSCFG_ECCCFG2_REG_OFFSET          0x00000038U                          /*!< ECCCFG2 register offset */
#define SYSCFG_ECCCFG3_REG_OFFSET          0x0000003CU                          /*!< ECCCFG3 register offset */
#define SYSCFG_ECCCFG4_REG_OFFSET          0x0000004CU                          /*!< ECCCFG4 register offset */
#define SYSCFG_ECCCFG5_REG_OFFSET          0x00000050U                          /*!< ECCCFG5 register offset */

/* SYSCFG ECC interrupt enable or disable */
typedef enum {
    SYSCFG_INT_FLASH_ECC              = SYSCFG_REGIDX_BIT(SYSCFG_ECCCFG0_REG_OFFSET, 0U),  /*!< flash multi-bits non-correction error NMI interrupt */
    SYSCFG_INT_SRAM0_ECCME            = SYSCFG_REGIDX_BIT(SYSCFG_ECCCFG0_REG_OFFSET, 3U),  /*!< SRAM0 multi-bits non-correction error NMI interrupt */
    SYSCFG_INT_SRAM0_ECCSE            = SYSCFG_REGIDX_BIT(SYSCFG_ECCCFG0_REG_OFFSET, 4U),  /*!< SRAM0 single bit correction error NMI interrupt */
    SYSCFG_INT_BKPSRAM_ECCME          = SYSCFG_REGIDX_BIT(SYSCFG_ECCCFG1_REG_OFFSET, 3U),  /*!< BKPSRAM multi-bits non-correction error NMI interrupt */
    SYSCFG_INT_BKPSRAM_ECCSE          = SYSCFG_REGIDX_BIT(SYSCFG_ECCCFG1_REG_OFFSET, 4U),  /*!< BKPSRAM single bit correction error interrupt */
    SYSCFG_INT_ICACHE_WAY0_ECCME      = SYSCFG_REGIDX_BIT(SYSCFG_ECCCFG2_REG_OFFSET, 0U),  /*!< ICACHE way0 multi-bits non-correction error NMI interrupt */
    SYSCFG_INT_ICACHE_WAY0_ECCSE      = SYSCFG_REGIDX_BIT(SYSCFG_ECCCFG2_REG_OFFSET, 1U),  /*!< ICACHE way0 single bit correction error interrupt */
    SYSCFG_INT_ICACHE_WAY1_ECCME      = SYSCFG_REGIDX_BIT(SYSCFG_ECCCFG3_REG_OFFSET, 0U),  /*!< ICACHE way1 multi-bits non-correction error NMI interrupt */
    SYSCFG_INT_ICACHE_WAY1_ECCSE      = SYSCFG_REGIDX_BIT(SYSCFG_ECCCFG3_REG_OFFSET, 1U),  /*!< ICACHE way1 single bit correction error NMI interrupt */
    SYSCFG_INT_DCACHE_WAY0_ECCME      = SYSCFG_REGIDX_BIT(SYSCFG_ECCCFG4_REG_OFFSET, 0U),  /*!< DCACHE way0 multi-bits non-correction error NMI interrupt */
    SYSCFG_INT_DCACHE_WAY0_ECCSE      = SYSCFG_REGIDX_BIT(SYSCFG_ECCCFG4_REG_OFFSET, 1U),  /*!< DCACHE way0 single bit correction error interrupt */
    SYSCFG_INT_DCACHE_WAY1_ECCME      = SYSCFG_REGIDX_BIT(SYSCFG_ECCCFG5_REG_OFFSET, 0U),  /*!< DCACHE way1 multi-bits non-correction error NMI interrupt */
    SYSCFG_INT_DCACHE_WAY1_ECCSE      = SYSCFG_REGIDX_BIT(SYSCFG_ECCCFG5_REG_OFFSET, 1U)   /*!< DCACHE way1 single bit correction error interrupt */
} syscfg_interrupt_enum;

/* SYSCFG ECC interrupt flags */
typedef enum {
    /* interrupt flags: REGIDX_BIT2(ie_reg_offset, ie_bitpos, flag_reg_offset, flag_bitpos) */
    SYSCFG_INT_FLAG_SRAM0_ECCME       = SYSCFG_REGIDX_BIT2(SYSCFG_ECCCFG0_REG_OFFSET, 3U, SYSCFG_ECCS1_REG_OFFSET, 0U),   /*!< SRAM0 multi-bits non-correction error interrupt flag */
    SYSCFG_INT_FLAG_SRAM0_ECCSE       = SYSCFG_REGIDX_BIT2(SYSCFG_ECCCFG0_REG_OFFSET, 4U, SYSCFG_ECCS1_REG_OFFSET, 1U),   /*!< SRAM0 single bit correction error interrupt flag */
    SYSCFG_INT_FLAG_BKPSRAM_ECCME     = SYSCFG_REGIDX_BIT2(SYSCFG_ECCCFG1_REG_OFFSET, 3U, SYSCFG_ECCS1_REG_OFFSET, 2U),   /*!< BKPSRAM multi-bits non-correction error interrupt flag */
    SYSCFG_INT_FLAG_BKPSRAM_ECCSE     = SYSCFG_REGIDX_BIT2(SYSCFG_ECCCFG1_REG_OFFSET, 4U, SYSCFG_ECCS1_REG_OFFSET, 3U),   /*!< BKPSRAM single-bit correction event interrupt flag */
    SYSCFG_INT_FLAG_ICACHE_WAY0_ECCME = SYSCFG_REGIDX_BIT2(SYSCFG_ECCCFG2_REG_OFFSET, 0U, SYSCFG_ECCS1_REG_OFFSET, 4U),   /*!< ICACHE way0 multi-bits non-correction error interrupt flag */
    SYSCFG_INT_FLAG_ICACHE_WAY0_ECCSE = SYSCFG_REGIDX_BIT2(SYSCFG_ECCCFG2_REG_OFFSET, 1U, SYSCFG_ECCS1_REG_OFFSET, 5U),   /*!< ICACHE way0 single-bit correction event interrupt flag */
    SYSCFG_INT_FLAG_DCACHE_WAY0_ECCME = SYSCFG_REGIDX_BIT2(SYSCFG_ECCCFG4_REG_OFFSET, 0U, SYSCFG_ECCS1_REG_OFFSET, 6U),   /*!< DCACHE way0 multi-bits non-correction error interrupt flag */
    SYSCFG_INT_FLAG_DCACHE_WAY0_ECCSE = SYSCFG_REGIDX_BIT2(SYSCFG_ECCCFG4_REG_OFFSET, 1U, SYSCFG_ECCS1_REG_OFFSET, 7U),   /*!< DCACHE way0 single-bit correction event interrupt flag */
    SYSCFG_INT_FLAG_ICACHE_WAY1_ECCME = SYSCFG_REGIDX_BIT2(SYSCFG_ECCCFG3_REG_OFFSET, 0U, SYSCFG_ECCS1_REG_OFFSET, 8U),   /*!< ICACHE way1 multi-bits non-correction error interrupt flag */
    SYSCFG_INT_FLAG_ICACHE_WAY1_ECCSE = SYSCFG_REGIDX_BIT2(SYSCFG_ECCCFG3_REG_OFFSET, 1U, SYSCFG_ECCS1_REG_OFFSET, 9U),   /*!< ICACHE way1 single-bit correction event interrupt flag */
    SYSCFG_INT_FLAG_DCACHE_WAY1_ECCME = SYSCFG_REGIDX_BIT2(SYSCFG_ECCCFG5_REG_OFFSET, 0U, SYSCFG_ECCS1_REG_OFFSET, 10U),  /*!< DCACHE way1 multi-bits non-correction error interrupt flag */
    SYSCFG_INT_FLAG_DCACHE_WAY1_ECCSE = SYSCFG_REGIDX_BIT2(SYSCFG_ECCCFG5_REG_OFFSET, 1U, SYSCFG_ECCS1_REG_OFFSET, 11U)   /*!< DCACHE way1 single-bit correction event interrupt flag */
} syscfg_interrupt_flag_enum;

/* TIMER trigger source selection */
#define SYSCFG_TIMER_TSCFG_DISABLE        ((uint32_t)0x00000000U)              /*!< trigger source disable */
#define SYSCFG_TIMER_TSCFG_ITI0           ((uint32_t)0x00000001U)              /*!< internal trigger input 0 (ITI0) */
#define SYSCFG_TIMER_TSCFG_ITI1           ((uint32_t)0x00000002U)              /*!< internal trigger input 1 (ITI1) */
#define SYSCFG_TIMER_TSCFG_ITI2           ((uint32_t)0x00000003U)              /*!< internal trigger input 2 (ITI2) */
#define SYSCFG_TIMER_TSCFG_ITI3           ((uint32_t)0x00000004U)              /*!< internal trigger input 3 (ITI3) */
#define SYSCFG_TIMER_TSCFG_CI0F_ED        ((uint32_t)0x00000005U)              /*!< CI0 edge flag (CI0F_ED) */
#define SYSCFG_TIMER_TSCFG_CI0FE0         ((uint32_t)0x00000006U)              /*!< the filtered output of channel 0 input (CI0FE0) */
#define SYSCFG_TIMER_TSCFG_CI1FE1         ((uint32_t)0x00000007U)              /*!< the filtered output of channel 1 input (CI1FE1) */
#define SYSCFG_TIMER_TSCFG_ETIFP          ((uint32_t)0x00000008U)              /*!< the filtered output of external trigger input (ETIFP) */
#define SYSCFG_TIMER_TSCFG_CI2FE2         ((uint32_t)0x00000009U)              /*!< the filtered output of channel 2 input (CI2FE2) */
#define SYSCFG_TIMER_TSCFG_CI3FE3         ((uint32_t)0x0000000AU)              /*!< the filtered output of channel 3 input (CI3FE3) */
#define SYSCFG_TIMER_TSCFG_MCI0FEM0       ((uint32_t)0x0000000BU)              /*!< the filtered output of multi mode channel 0 input (MCI0FEM0) */
#define SYSCFG_TIMER_TSCFG_ITI14          ((uint32_t)0x00000013U)              /*!< internal trigger input 14 (ITI14) */

/* cache way selection */
#define SYSCFG_CACHE_ICACHE_WAY0          SYSCFG_ECCS0_IWAY0ECCERRBITS         /*!< ICACHE way0 */
#define SYSCFG_CACHE_ICACHE_WAY1          SYSCFG_ECCS0_IWAY1ECCERRBITS         /*!< ICACHE way1 */
#define SYSCFG_CACHE_DCACHE_WAY0          SYSCFG_ECCS0_DWAY0ECCERRBITS         /*!< DCACHE way0 */
#define SYSCFG_CACHE_DCACHE_WAY1          SYSCFG_ECCS0_DWAY1ECCERRBITS         /*!< DCACHE way1 */

/* function declarations */
/* reset the SYSCFG registers */
void syscfg_deinit(void);
/* get boot mode */
uint32_t syscfg_bootmode_get(void);
/* enable I2C Fm+ mode */
void syscfg_i2c_fast_mode_plus_enable(uint32_t i2c_fmp);
/* disable I2C Fm+ mode */
void syscfg_i2c_fast_mode_plus_disable(uint32_t i2c_fmp);
/* enable lockup */
void syscfg_lockup_enable(uint32_t lockup);
/* enable bus timeout */
void syscfg_bus_timeout_enable(uint32_t bus_timeout);
/* disable bus timeout */
void syscfg_bus_timeout_disable(uint32_t bus_timeout);
/* get cache ECC error bits */
uint32_t syscfg_cache_ecc_error_bits_get(uint32_t cache_way);
/* enable FPU interrupt */
void syscfg_fpu_interrupt_enable(uint32_t fpu_int);
/* disable FPU interrupt */
void syscfg_fpu_interrupt_disable(uint32_t fpu_int);
/* enable SRAM page 0-31 write protection */
void syscfg_sram_page0_writeprotect_enable(uint32_t sram_page);
/* enable SRAM page 32-63 write protection */
void syscfg_sram_page1_writeprotect_enable(uint32_t sram_page);
/* get SRAM page write protection status */
uint32_t syscfg_sram_page_writeprotect_status_get(uint32_t register_num);

/* get SRAM0 ECC error address */
uint32_t syscfg_sram0_ecc_error_address_get(void);
/* get SRAM0 ECC error bits */
uint32_t syscfg_sram0_ecc_error_bits_get(void);
/* get BKPSRAM ECC error address */
uint32_t syscfg_bkpsram_ecc_error_address_get(void);
/* get BKPSRAM ECC error bits */
uint32_t syscfg_bkpsram_ecc_error_bits_get(void);
/* get ICACHE way0 ECC error address */
uint32_t syscfg_icache_way0_ecc_error_address_get(void);
/* get ICACHE way1 ECC error address */
uint32_t syscfg_icache_way1_ecc_error_address_get(void);
/* get DCACHE way0 ECC error address */
uint32_t syscfg_dcache_way0_ecc_error_address_get(void);
/* get DCACHE way1 ECC error address */
uint32_t syscfg_dcache_way1_ecc_error_address_get(void);

/* flag and interrupt functions */
/* get SYSCFG ECC flag */
FlagStatus syscfg_flag_get(uint32_t flag);
/* clear SYSCFG ECC flag */
void syscfg_flag_clear(uint32_t flag);
/* get SYSCFG bus timeout flag */
FlagStatus syscfg_bus_timeout_flag_get(uint32_t flag);
/* clear SYSCFG bus timeout flag */
void syscfg_bus_timeout_flag_clear(uint32_t flag);
/* enable SYSCFG ECC interrupt */
void syscfg_ecc_interrupt_enable(syscfg_interrupt_enum interrupt);
/* disable SYSCFG ECC interrupt */
void syscfg_ecc_interrupt_disable(syscfg_interrupt_enum interrupt);
/* get SYSCFG interrupt flag status */
FlagStatus syscfg_interrupt_flag_get(syscfg_interrupt_flag_enum int_flag);
/* clear SYSCFG interrupt flag */
void syscfg_interrupt_flag_clear(syscfg_interrupt_flag_enum int_flag);

#endif /* GD32E53X_SYSCFG_H */
