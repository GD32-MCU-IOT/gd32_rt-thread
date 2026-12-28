/*!
    \file  system_gd32e53x.c
    \brief CMSIS Cortex-M33 Device Peripheral Access Layer Source File for
           GD32E53x Device Series
*/

/*
 * Copyright (c) 2009-2021 Arm Limited. All rights reserved.
 * Copyright (c) 2026, GigaDevice Semiconductor Inc.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/* This file refers the CMSIS standard, some adjustments are made according to GigaDevice chips */

#include "gd32e53x.h"

/* system frequency define */
#define __IRC8M           (IRC8M_VALUE)            /* internal 8 MHz RC oscillator frequency */
#define __IRC48M          (IRC48M_VALUE)           /* internal 48 MHz RC oscillator frequency */
#define __HXTAL           (HXTAL_VALUE)            /* high speed crystal oscillator frequency */
#define __SYS_OSC_CLK     (__IRC8M)                /* main oscillator frequency */

#define VECT_TAB_OFFSET  (uint32_t)0x00            /* vector table base offset */

/* select a system clock by uncommenting the following line */
#if defined(GD32E533)
//#define __SYSTEM_CLOCK_IRC8M                    (uint32_t)(__IRC8M) 
//#define __SYSTEM_CLOCK_HXTAL                    (uint32_t)(__HXTAL)
//#define __SYSTEM_CLOCK_200M_PLL_IRC8M           (uint32_t)(200000000)
//#define __SYSTEM_CLOCK_200M_PLL_IRC48M          (uint32_t)(200000000)
#define __SYSTEM_CLOCK_200M_PLL_HXTAL           (uint32_t)(200000000)
#endif /* GD32E533 */

#if (defined(GD32E535) || defined(GD32E53P))
//#define __SYSTEM_CLOCK_IRC8M                    (uint32_t)(__IRC8M) 
//#define __SYSTEM_CLOCK_HXTAL                    (uint32_t)(__HXTAL)
//#define __SYSTEM_CLOCK_200M_PLL_IRC8M           (uint32_t)(200000000)
//#define __SYSTEM_CLOCK_200M_PLL_IRC48M          (uint32_t)(200000000)
//#define __SYSTEM_CLOCK_200M_PLL_HXTAL           (uint32_t)(200000000)
//#define __SYSTEM_CLOCK_252M_PLL_IRC8M           (uint32_t)(252000000)
//#define __SYSTEM_CLOCK_252M_PLL_IRC48M          (uint32_t)(252000000)
#define __SYSTEM_CLOCK_252M_PLL_HXTAL           (uint32_t)(252000000)
#endif /* GD32E535 || GD32E53P */

#if (defined(GD32E537))
//#define __SYSTEM_CLOCK_IRC8M                    (uint32_t)(__IRC8M) 
//#define __SYSTEM_CLOCK_HXTAL                    (uint32_t)(__HXTAL)
//#define __SYSTEM_CLOCK_200M_PLL_IRC8M           (uint32_t)(200000000)
//#define __SYSTEM_CLOCK_200M_PLL_IRC48M          (uint32_t)(200000000)
//#define __SYSTEM_CLOCK_200M_PLL_HXTAL           (uint32_t)(200000000)
//#define __SYSTEM_CLOCK_252M_PLL_IRC8M           (uint32_t)(252000000)
//#define __SYSTEM_CLOCK_252M_PLL_IRC48M          (uint32_t)(252000000)
//#define __SYSTEM_CLOCK_280M_PLL_IRC8M           (uint32_t)(280000000)
//#define __SYSTEM_CLOCK_280M_PLL_IRC48M          (uint32_t)(280000000)
#define __SYSTEM_CLOCK_280M_PLL_HXTAL           (uint32_t)(280000000)
#endif /* GD32E537 */

/* The following is to prevent Vcore fluctuations caused by frequency switching. 
   It is strongly recommended to include it to avoid issues caused by self-removal. */
#define RCU_MODIFY_DE_2(__delay)   do{                                    \
                                    volatile uint32_t i, reg;             \
                                    if(0U != (__delay)){                  \
                                        /* Insert a software delay */     \
                                        for(i=0U; i<(__delay); i++){      \
                                        }                                 \
                                        reg = RCU_CFG0;                   \
                                        reg &= ~(RCU_CFG0_AHBPSC);        \
                                        reg |= RCU_AHB_CKSYS_DIV2;        \
                                        /* AHB = SYSCLK/2 */              \
                                        RCU_CFG0 = reg;                   \
                                        /* Insert a software delay */     \
                                        for(i=0U; i<(__delay); i++){      \
                                        }                                 \
                                        reg = RCU_CFG0;                   \
                                        reg &= ~(RCU_CFG0_AHBPSC);        \
                                        reg |= RCU_AHB_CKSYS_DIV4;        \
                                        /* AHB = SYSCLK/4 */              \
                                        RCU_CFG0 = reg;                   \
                                        /* Insert a software delay */     \
                                        for(i=0U; i<(__delay); i++){      \
                                        }                                 \
                                    }                                     \
                                }while(0U)

/* The following is to prevent Vcore fluctuations caused by frequency switching.
   It is strongly recommended to include it to avoid issues caused by self-removal. */
#define RCU_MODIFY_UP_2(__delay)  do{                                     \
                                      volatile uint32_t i,reg;            \
                                      if(0U != (__delay)){                \
                                          for(i=0U; i<(__delay); i++){    \
                                          }                               \
                                          reg = RCU_CFG0;                 \
                                          reg &= ~(RCU_CFG0_AHBPSC);      \
                                          reg |= RCU_AHB_CKSYS_DIV2;      \
                                          RCU_CFG0 = reg;                 \
                                          /* Insert a software delay */   \
                                          for(i=0U; i<(__delay); i++){    \
                                          }                               \
                                          reg = RCU_CFG0;                 \
                                          reg &= ~(RCU_CFG0_AHBPSC);      \
                                          reg |= RCU_AHB_CKSYS_DIV1;      \
                                          RCU_CFG0 = reg;                 \
                                          /* Insert a software delay */   \
                                          for(i=0U; i<(__delay); i++){    \
                                          }                               \
                                      }                                   \
                                  }while(0U)

#define HXTALSTB_DELAY          {                                 \
                                   volatile uint32_t i;           \
                                   for(i=0U; i<0x1000U; i++){     \
                                   }                              \
                                }

#define SEL_IRC8M       0x00
#define SEL_HXTAL       0x01
#define SEL_PLL0P       0x02

/* set the system clock frequency and declare the system clock configuration function */
#ifdef __SYSTEM_CLOCK_IRC8M
uint32_t SystemCoreClock = __SYSTEM_CLOCK_IRC8M;
static void system_clock_8m_irc8m(void);
#elif defined (__SYSTEM_CLOCK_200M_PLL_IRC8M)
uint32_t SystemCoreClock = __SYSTEM_CLOCK_200M_PLL_IRC8M;
static void system_clock_200m_irc8m(void);
#elif defined (__SYSTEM_CLOCK_252M_PLL_IRC8M)
uint32_t SystemCoreClock = __SYSTEM_CLOCK_252M_PLL_IRC8M;
static void system_clock_252m_irc8m(void);
#elif defined (__SYSTEM_CLOCK_280M_PLL_IRC8M)
uint32_t SystemCoreClock = __SYSTEM_CLOCK_280M_PLL_IRC8M;
static void system_clock_280m_irc8m(void);
#elif defined (__SYSTEM_CLOCK_200M_PLL_IRC48M)
uint32_t SystemCoreClock = __SYSTEM_CLOCK_200M_PLL_IRC48M;
static void system_clock_200m_irc48m(void);
#elif defined (__SYSTEM_CLOCK_252M_PLL_IRC48M)
uint32_t SystemCoreClock = __SYSTEM_CLOCK_252M_PLL_IRC48M;
static void system_clock_252m_irc48m(void);
#elif defined (__SYSTEM_CLOCK_280M_PLL_IRC48M)
uint32_t SystemCoreClock = __SYSTEM_CLOCK_280M_PLL_IRC48M;
static void system_clock_280m_irc48m(void);
#elif defined (__SYSTEM_CLOCK_HXTAL)
uint32_t SystemCoreClock = __SYSTEM_CLOCK_HXTAL;
void system_clock_hxtal(void);
#elif defined (__SYSTEM_CLOCK_200M_PLL_HXTAL)
uint32_t SystemCoreClock = __SYSTEM_CLOCK_200M_PLL_HXTAL;
static void system_clock_200m_hxtal(void);
#elif defined (__SYSTEM_CLOCK_252M_PLL_HXTAL)
uint32_t SystemCoreClock = __SYSTEM_CLOCK_252M_PLL_HXTAL;
static void system_clock_252m_hxtal(void);
#elif defined (__SYSTEM_CLOCK_280M_PLL_HXTAL)
uint32_t SystemCoreClock = __SYSTEM_CLOCK_280M_PLL_HXTAL;
static void system_clock_280m_hxtal(void);
#endif /* __SYSTEM_CLOCK_IRC8M */

/* configure the system clock */
static void system_clock_config(void);
static void _soft_delay_(uint32_t time);

/* software delay to prevent the impact of Vcore fluctuations.
   It is strongly recommended to include it to avoid issues caused by self-removal. */
static void _soft_delay_(uint32_t time)
{
    __IO uint32_t i;
    for(i=0U; i<time*10U; i++){
    }
}
/*!
    \brief      setup the micro-controller system, initialize the system
    \param[in]  none
    \param[out] none
    \retval     none
*/
void SystemInit (void)
{
  /* FPU settings */
#if (__FPU_PRESENT == 1) && (__FPU_USED == 1U)
    SCB->CPACR |= ((3UL << 10*2)|(3UL << 11*2));  /* set CP10 and CP11 full access */
#endif
    /* reset the RCU clock configuration to the default reset state */
    /* Set IRC8MEN bit */
    RCU_CTL |= RCU_CTL_IRC8MEN;
    while(0U == (RCU_CTL & RCU_CTL_IRC8MSTB)){
    }
    if(((RCU_CFG0 & RCU_CFG0_SCSS) == RCU_SCSS_PLL0P)){
        RCU_MODIFY_DE_2(0x50U);
    }
    RCU_CFG0 &= ~RCU_CFG0_SCS;
    _soft_delay_(100U);
    /* reset HXTALEN, CKMEN and PLLEN bits */
    RCU_CTL &= ~(RCU_CTL_PLL0EN | RCU_CTL_CKMEN | RCU_CTL_HXTALEN);
    /* disable all interrupts */
    RCU_INT = 0x009f0000U;

    /* reset CFG0 and CFG1 registers */
    RCU_CFG0 = 0x00000000U;
    RCU_CFG1 = 0x00000000U;
    /* reset HXTALBPS bit */
    RCU_CTL &= ~(RCU_CTL_HXTALBPS);

    /* configure the system clock source, PLL multiplier, AHB/APBx prescalers and flash settings */
    system_clock_config();
    
#if defined(GD32E53P)
    /* enable dcache */
    DCACHE_CTL |= DCACHE_CTL_DCACHEEN;
#endif
    /* enable icache */
    ICACHE_CTL |= ICACHE_CTL_EN;
    
#ifdef VECT_TAB_SRAM
    nvic_vector_table_set(NVIC_VECTTAB_RAM,VECT_TAB_OFFSET);
#else
    nvic_vector_table_set(NVIC_VECTTAB_FLASH,VECT_TAB_OFFSET);
#endif
}

/*!
    \brief      configure the system clock
    \param[in]  none
    \param[out] none
    \retval     none
*/
static void system_clock_config(void)
{
#ifdef __SYSTEM_CLOCK_IRC8M
    system_clock_8m_irc8m();
#elif defined (__SYSTEM_CLOCK_200M_PLL_IRC8M)
    system_clock_200m_irc8m();
#elif defined (__SYSTEM_CLOCK_252M_PLL_IRC8M)
    system_clock_252m_irc8m();
#elif defined (__SYSTEM_CLOCK_280M_PLL_IRC8M)
    system_clock_280m_irc8m();
#elif defined (__SYSTEM_CLOCK_200M_PLL_IRC48M)
    system_clock_200m_irc48m();
#elif defined (__SYSTEM_CLOCK_252M_PLL_IRC48M)
    system_clock_252m_irc48m();
#elif defined (__SYSTEM_CLOCK_280M_PLL_IRC48M)
    system_clock_280m_irc48m();
#elif defined (__SYSTEM_CLOCK_HXTAL)
    system_clock_hxtal();
#elif defined (__SYSTEM_CLOCK_200M_PLL_HXTAL)
    system_clock_200m_hxtal();
#elif defined (__SYSTEM_CLOCK_252M_PLL_HXTAL)
    system_clock_252m_hxtal();
#elif defined (__SYSTEM_CLOCK_280M_PLL_HXTAL)
    system_clock_280m_hxtal();
#endif /* __SYSTEM_CLOCK_IRC8M */
}

#ifdef __SYSTEM_CLOCK_IRC8M
/*!
    \brief      configure the system clock to 8M by IRC8M
    \param[in]  none
    \param[out] none
    \retval     none
*/
static void system_clock_8m_irc8m(void)
{
    uint32_t timeout = 0U;
    uint32_t stab_flag = 0U;
    __IO uint32_t reg_temp;
    
    /* enable IRC8M */
    RCU_CTL |= RCU_CTL_IRC8MEN;
    
    /* wait until IRC8M is stable or the startup time is longer than IRC8M_STARTUP_TIMEOUT */
    do{
        timeout++;
        stab_flag = (RCU_CTL & RCU_CTL_IRC8MSTB);
    } while((0U == stab_flag) && (IRC8M_STARTUP_TIMEOUT != timeout));
    
    /* if fail */
    if(0U == (RCU_CTL & RCU_CTL_IRC8MSTB)){
        while(1){
        }
    }
    
    /* AHB = SYSCLK */
    RCU_CFG0 |= RCU_AHB_CKSYS_DIV1;
    /* APB2 = AHB/1 */
    RCU_CFG0 |= RCU_APB2_CKAHB_DIV1;
    /* APB1 = AHB/1 */
    RCU_CFG0 |= RCU_APB1_CKAHB_DIV1;

    reg_temp = RCU_CFG0;
    /* select IRC8M as system clock */
    reg_temp &= ~RCU_CFG0_SCS;
    reg_temp |= RCU_CKSYSSRC_IRC8M;
    RCU_CFG0 = reg_temp;

    /* wait until IRC8M is selected as system clock */
    while(RCU_SCSS_IRC8M != (RCU_CFG0 & RCU_CFG0_SCSS)){
    }
}
#elif defined (__SYSTEM_CLOCK_200M_PLL_IRC8M)
/*!
    \brief      configure the system clock to 200M by PLL which selects IRC8M as its clock source
    \param[in]  none
    \param[out] none
    \retval     none
*/
static void system_clock_200m_irc8m(void)
{
    uint32_t timeout = 0U;
    uint32_t stab_flag = 0U;
    __IO uint32_t reg_temp;
    
    /* enable IRC8M */
    RCU_CTL |= RCU_CTL_IRC8MEN;
    
    /* wait until IRC8M is stable or the startup time is longer than IRC8M_STARTUP_TIMEOUT */
    do{
        timeout++;
        stab_flag = (RCU_CTL & RCU_CTL_IRC8MSTB);
    } while((0U == stab_flag) && (IRC8M_STARTUP_TIMEOUT != timeout));
    
    /* if fail */
    if(0U == (RCU_CTL & RCU_CTL_IRC8MSTB)){
        while(1){
        }
    }

    FMC_WS = (FMC_WS & (~FMC_WS_WSCNT)) | FMC_WAIT_STATE_5;

    /* LDO output voltage high mode */
    RCU_APB1EN |= RCU_APB1EN_PMUEN;

    /* AHB = SYSCLK/4 */
    RCU_CFG0 |= RCU_AHB_CKSYS_DIV4;
    /* APB2 = AHB/1 */
    RCU_CFG0 |= RCU_APB2_CKAHB_DIV1;
    /* APB1 = AHB/2 */
    RCU_CFG0 |= RCU_APB1_CKAHB_DIV2;

    /* CK_PLL0P = (CK_IRC8M/1) * 25 = 200 MHz */
    RCU_CFG0 &= ~(RCU_CFG0_PLL0MF_0_3 | RCU_CFG0_PLL0MF_4 | RCU_CFG0_PLL0MF_5_6 | RCU_CFG0_PLL1SEL);
    RCU_CFG1 &= ~(RCU_CFG1_PLL0SEL | RCU_CFG1_PLL1MF | RCU_CFG1_PREDIV1 | RCU_CFG1_PREDIV0 | RCU_CFG1_PLL0DIV);
    RCU_CFG1 |= RCU_PREDIV0_DIV1;
    RCU_CFG0 |= RCU_PLL0_MUL25;
    
    /* select IRC8M as pll sources */
    RCU_CFG1 |= RCU_PLL0SRC_IRC8M;  
    /* enable PLL */
    RCU_CTL |= RCU_CTL_PLL0EN;

    /* wait until PLL is stable */
    while(0U == (RCU_CTL & RCU_CTL_PLL0STB)){
    }
    reg_temp = RCU_CFG0;
    /* select PLL as system clock */
    reg_temp &= ~RCU_CFG0_SCS;
    reg_temp |= RCU_CKSYSSRC_PLL0P;
    RCU_CFG0 = reg_temp;

    /* wait until PLL is selected as system clock */
    while(RCU_SCSS_PLL0P != (RCU_CFG0 & RCU_CFG0_SCSS)){
    }

    /* modify AHB clock to SYSCLK */
    RCU_MODIFY_UP_2(0x50U);
}
#elif defined (__SYSTEM_CLOCK_252M_PLL_IRC8M)
/*!
    \brief      configure the system clock to 252M by PLL which selects IRC8M as its clock source
    \param[in]  none
    \param[out] none
    \retval     none
*/
static void system_clock_252m_irc8m(void)
{
    uint32_t timeout = 0U;
    uint32_t stab_flag = 0U;
    __IO uint32_t reg_temp;
    
    /* enable IRC8M */
    RCU_CTL |= RCU_CTL_IRC8MEN;
    
    /* wait until IRC8M is stable or the startup time is longer than IRC8M_STARTUP_TIMEOUT */
    do{
        timeout++;
        stab_flag = (RCU_CTL & RCU_CTL_IRC8MSTB);
    } while((0U == stab_flag) && (IRC8M_STARTUP_TIMEOUT != timeout));
    
    /* if fail */
    if(0U == (RCU_CTL & RCU_CTL_IRC8MSTB)){
        while(1){
        }
    }

    FMC_WS = (FMC_WS & (~FMC_WS_WSCNT)) | FMC_WAIT_STATE_6;

    /* LDO output voltage high mode */
    RCU_APB1EN |= RCU_APB1EN_PMUEN;

    /* AHB = SYSCLK/4 */
    RCU_CFG0 |= RCU_AHB_CKSYS_DIV4;
    /* APB2 = AHB/1 */
    RCU_CFG0 |= RCU_APB2_CKAHB_DIV1;
    /* APB1 = AHB/2 */
    RCU_CFG0 |= RCU_APB1_CKAHB_DIV2;

    /* CK_PLL0P = (CK_IRC8M/2) * 63 = 252 MHz */
    RCU_CFG0 &= ~(RCU_CFG0_PLL0MF_0_3 | RCU_CFG0_PLL0MF_4 | RCU_CFG0_PLL0MF_5_6 | RCU_CFG0_PLL1SEL);
    RCU_CFG1 &= ~(RCU_CFG1_PLL0SEL | RCU_CFG1_PLL1MF | RCU_CFG1_PREDIV1 | RCU_CFG1_PREDIV0 | RCU_CFG1_PLL0DIV);
    RCU_CFG1 |= RCU_PREDIV0_DIV2;
    RCU_CFG0 |= RCU_PLL0_MUL63;
    
    /* select IRC8M as pll sources */
    RCU_CFG1 |= RCU_PLL0SRC_IRC8M;  
    /* enable PLL */
    RCU_CTL |= RCU_CTL_PLL0EN;

    /* wait until PLL is stable */
    while(0U == (RCU_CTL & RCU_CTL_PLL0STB)){
    }
    reg_temp = RCU_CFG0;
    /* select PLL as system clock */
    reg_temp &= ~RCU_CFG0_SCS;
    reg_temp |= RCU_CKSYSSRC_PLL0P;
    RCU_CFG0 = reg_temp;

    /* wait until PLL is selected as system clock */
    while(RCU_SCSS_PLL0P != (RCU_CFG0 & RCU_CFG0_SCSS)){
    }

    /* modify AHB clock to SYSCLK */
    RCU_MODIFY_UP_2(0x50U);
}
#elif defined (__SYSTEM_CLOCK_280M_PLL_IRC8M)
/*!
    \brief      configure the system clock to 280M by PLL which selects IRC8M as its clock source
    \param[in]  none
    \param[out] none
    \retval     none
*/
static void system_clock_280m_irc8m(void)
{
    uint32_t timeout = 0U;
    uint32_t stab_flag = 0U;
    __IO uint32_t reg_temp;
    
    /* enable IRC8M */
    RCU_CTL |= RCU_CTL_IRC8MEN;
    
    /* wait until IRC8M is stable or the startup time is longer than IRC8M_STARTUP_TIMEOUT */
    do{
        timeout++;
        stab_flag = (RCU_CTL & RCU_CTL_IRC8MSTB);
    }
    while((0U == stab_flag) && (IRC8M_STARTUP_TIMEOUT != timeout));
    
    /* if fail */
    if(0U == (RCU_CTL & RCU_CTL_IRC8MSTB)){
        while(1){
        }
    }

    FMC_WS = (FMC_WS & (~FMC_WS_WSCNT)) | FMC_WAIT_STATE_7;

    /* LDO output voltage high mode */
    RCU_APB1EN |= RCU_APB1EN_PMUEN;

    /* AHB = SYSCLK/4 */
    RCU_CFG0 |= RCU_AHB_CKSYS_DIV4;
    /* APB2 = AHB/1 */
    RCU_CFG0 |= RCU_APB2_CKAHB_DIV1;
    /* APB1 = AHB/2 */
    RCU_CFG0 |= RCU_APB1_CKAHB_DIV2;

    /* CK_PLL0P = (CK_IRC8M) * 35 = 280 MHz */
    RCU_CFG0 &= ~(RCU_CFG0_PLL0MF_0_3 | RCU_CFG0_PLL0MF_4 | RCU_CFG0_PLL0MF_5_6 | RCU_CFG0_PLL1SEL);
    RCU_CFG1 &= ~(RCU_CFG1_PLL0SEL | RCU_CFG1_PLL1MF | RCU_CFG1_PREDIV1 | RCU_CFG1_PREDIV0 | RCU_CFG1_PLL0DIV);
    RCU_CFG1 |= RCU_PREDIV0_DIV1;
    RCU_CFG0 |= RCU_PLL0_MUL35;
    
    /* select IRC8M as pll sources */
    RCU_CFG1 |= RCU_PLL0SRC_IRC8M;  
    /* enable PLL */
    RCU_CTL |= RCU_CTL_PLL0EN;

    /* wait until PLL is stable */
    while(0U == (RCU_CTL & RCU_CTL_PLL0STB)){
    }
    reg_temp = RCU_CFG0;
    /* select PLL as system clock */
    reg_temp &= ~RCU_CFG0_SCS;
    reg_temp |= RCU_CKSYSSRC_PLL0P;
    RCU_CFG0 = reg_temp;

    /* wait until PLL is selected as system clock */
    while(RCU_SCSS_PLL0P != (RCU_CFG0 & RCU_CFG0_SCSS)){
    }

    /* modify AHB clock to SYSCLK */
    RCU_MODIFY_UP_2(0x50U);
}
#elif defined (__SYSTEM_CLOCK_200M_PLL_IRC48M)
/*!
    \brief      configure the system clock to 200M by PLL which selects IRC48M as its clock source
    \param[in]  none
    \param[out] none
    \retval     none
*/
static void system_clock_200m_irc48m(void)
{
    uint32_t timeout = 0U;
    uint32_t stab_flag = 0U;
    __IO uint32_t reg_temp;

    /* enable IRC48M */
    RCU_ADDCTL |= RCU_ADDCTL_IRC48MEN;

    /* wait until IRC48M is stable or the startup time is longer than IRC48M_STARTUP_TIMEOUT */
    do{
        timeout++;
        stab_flag = (RCU_ADDCTL & RCU_ADDCTL_IRC48MSTB);
    } while((0U == stab_flag) && (IRC48M_STARTUP_TIMEOUT != timeout));

    /* if fail */
    if(0U == (RCU_ADDCTL & RCU_ADDCTL_IRC48MSTB)){
        while(1){
        }
    }

    FMC_WS = (FMC_WS & (~FMC_WS_WSCNT)) | FMC_WAIT_STATE_5;

    /* LDO output voltage high mode */
    RCU_APB1EN |= RCU_APB1EN_PMUEN;

    /* AHB = SYSCLK/4 */
    RCU_CFG0 |= RCU_AHB_CKSYS_DIV4;
    /* APB2 = AHB/1 */
    RCU_CFG0 |= RCU_APB2_CKAHB_DIV1;
    /* APB1 = AHB/2 */
    RCU_CFG0 |= RCU_APB1_CKAHB_DIV2;

    /* CK_PLL0P = (CK_IRC48M/6) * 25 = 200 MHz */
    RCU_CFG0 &= ~(RCU_CFG0_PLL0MF_0_3 | RCU_CFG0_PLL0MF_4 | RCU_CFG0_PLL0MF_5_6 | RCU_CFG0_PLL1SEL);
    RCU_CFG1 &= ~(RCU_CFG1_PLL0SEL | RCU_CFG1_PLL1MF | RCU_CFG1_PREDIV1 | RCU_CFG1_PREDIV0 | RCU_CFG1_PLL0DIV);
    RCU_CFG1 |= RCU_PREDIV0_DIV6;
    RCU_CFG0 |= RCU_PLL0_MUL25;

    /* select IRC48M as PLL0 clock source */
    RCU_CFG1 |= RCU_PLL0SRC_IRC48M;
    /* enable PLL */
    RCU_CTL |= RCU_CTL_PLL0EN;

    /* wait until PLL is stable */
    while(0U == (RCU_CTL & RCU_CTL_PLL0STB)){
    }
    reg_temp = RCU_CFG0;
    /* select PLL as system clock */
    reg_temp &= ~RCU_CFG0_SCS;
    reg_temp |= RCU_CKSYSSRC_PLL0P;
    RCU_CFG0 = reg_temp;

    /* wait until PLL is selected as system clock */
    while(RCU_SCSS_PLL0P != (RCU_CFG0 & RCU_CFG0_SCSS)){
    }

    /* modify AHB clock to SYSCLK */
    RCU_MODIFY_UP_2(0x50U);
}
#elif defined (__SYSTEM_CLOCK_252M_PLL_IRC48M)
/*!
    \brief      configure the system clock to 252M by PLL which selects IRC48M as its clock source
    \param[in]  none
    \param[out] none
    \retval     none
*/
static void system_clock_252m_irc48m(void)
{
    uint32_t timeout = 0U;
    uint32_t stab_flag = 0U;
    __IO uint32_t reg_temp;

    /* enable IRC48M */
    RCU_ADDCTL |= RCU_ADDCTL_IRC48MEN;

    /* wait until IRC48M is stable or the startup time is longer than IRC48M_STARTUP_TIMEOUT */
    do{
        timeout++;
        stab_flag = (RCU_ADDCTL & RCU_ADDCTL_IRC48MSTB);
    } while((0U == stab_flag) && (IRC48M_STARTUP_TIMEOUT != timeout));

    /* if fail */
    if(0U == (RCU_ADDCTL & RCU_ADDCTL_IRC48MSTB)){
        while(1){
        }
    }

    FMC_WS = (FMC_WS & (~FMC_WS_WSCNT)) | FMC_WAIT_STATE_6;

    /* LDO output voltage high mode */
    RCU_APB1EN |= RCU_APB1EN_PMUEN;

    /* AHB = SYSCLK/4 */
    RCU_CFG0 |= RCU_AHB_CKSYS_DIV4;
    /* APB2 = AHB/1 */
    RCU_CFG0 |= RCU_APB2_CKAHB_DIV1;
    /* APB1 = AHB/2 */
    RCU_CFG0 |= RCU_APB1_CKAHB_DIV2;

    /* CK_PLL0P = (CK_IRC48M/12) * 63 = 252 MHz */
    RCU_CFG0 &= ~(RCU_CFG0_PLL0MF_0_3 | RCU_CFG0_PLL0MF_4 | RCU_CFG0_PLL0MF_5_6 | RCU_CFG0_PLL1SEL);
    RCU_CFG1 &= ~(RCU_CFG1_PLL0SEL | RCU_CFG1_PLL1MF | RCU_CFG1_PREDIV1 | RCU_CFG1_PREDIV0 | RCU_CFG1_PLL0DIV);
    RCU_CFG1 |= RCU_PREDIV0_DIV12;
    RCU_CFG0 |= RCU_PLL0_MUL63;

    /* select IRC48M as PLL0 clock source */
    RCU_CFG1 |= RCU_PLL0SRC_IRC48M;
    /* enable PLL */
    RCU_CTL |= RCU_CTL_PLL0EN;

    /* wait until PLL is stable */
    while(0U == (RCU_CTL & RCU_CTL_PLL0STB)){
    }
    reg_temp = RCU_CFG0;
    /* select PLL as system clock */
    reg_temp &= ~RCU_CFG0_SCS;
    reg_temp |= RCU_CKSYSSRC_PLL0P;
    RCU_CFG0 = reg_temp;

    /* wait until PLL is selected as system clock */
    while(RCU_SCSS_PLL0P != (RCU_CFG0 & RCU_CFG0_SCSS)){
    }

    /* modify AHB clock to SYSCLK */
    RCU_MODIFY_UP_2(0x50U);
}
#elif defined (__SYSTEM_CLOCK_280M_PLL_IRC48M)
/*!
    \brief      configure the system clock to 280M by PLL which selects IRC48M as its clock source
    \param[in]  none
    \param[out] none
    \retval     none
*/
static void system_clock_280m_irc48m(void)
{
    uint32_t timeout = 0U;
    uint32_t stab_flag = 0U;
    __IO uint32_t reg_temp;

    /* enable IRC48M */
    RCU_ADDCTL |= RCU_ADDCTL_IRC48MEN;

    /* wait until IRC48M is stable or the startup time is longer than IRC48M_STARTUP_TIMEOUT */
    do{
        timeout++;
        stab_flag = (RCU_ADDCTL & RCU_ADDCTL_IRC48MSTB);
    } while((0U == stab_flag) && (IRC48M_STARTUP_TIMEOUT != timeout));

    /* if fail */
    if(0U == (RCU_ADDCTL & RCU_ADDCTL_IRC48MSTB)){
        while(1){
        }
    }

    FMC_WS = (FMC_WS & (~FMC_WS_WSCNT)) | FMC_WAIT_STATE_7;

    /* LDO output voltage high mode */
    RCU_APB1EN |= RCU_APB1EN_PMUEN;

    /* AHB = SYSCLK/4 */
    RCU_CFG0 |= RCU_AHB_CKSYS_DIV4;
    /* APB2 = AHB/1 */
    RCU_CFG0 |= RCU_APB2_CKAHB_DIV1;
    /* APB1 = AHB/2 */
    RCU_CFG0 |= RCU_APB1_CKAHB_DIV2;

    /* CK_PLL0P = (CK_IRC48M/6) * 35 = 280 MHz */
    RCU_CFG0 &= ~(RCU_CFG0_PLL0MF_0_3 | RCU_CFG0_PLL0MF_4 | RCU_CFG0_PLL0MF_5_6 | RCU_CFG0_PLL1SEL);
    RCU_CFG1 &= ~(RCU_CFG1_PLL0SEL | RCU_CFG1_PLL1MF | RCU_CFG1_PREDIV1 | RCU_CFG1_PREDIV0 | RCU_CFG1_PLL0DIV);
    RCU_CFG1 |= RCU_PREDIV0_DIV6;
    RCU_CFG0 |= RCU_PLL0_MUL35;

    /* select IRC48M as PLL0 clock source */
    RCU_CFG1 |= RCU_PLL0SRC_IRC48M;
    /* enable PLL */
    RCU_CTL |= RCU_CTL_PLL0EN;

    /* wait until PLL is stable */
    while(0U == (RCU_CTL & RCU_CTL_PLL0STB)){
    }
    reg_temp = RCU_CFG0;
    /* select PLL as system clock */
    reg_temp &= ~RCU_CFG0_SCS;
    reg_temp |= RCU_CKSYSSRC_PLL0P;
    RCU_CFG0 = reg_temp;

    /* wait until PLL is selected as system clock */
    while(RCU_SCSS_PLL0P != (RCU_CFG0 & RCU_CFG0_SCSS)){
    }

    /* modify AHB clock to SYSCLK */
    RCU_MODIFY_UP_2(0x50U);
}
#elif defined (__SYSTEM_CLOCK_HXTAL)
/*!
    \brief      configure the system clock to HXTAL
    \param[in]  none
    \param[out] none
    \retval     none
*/
void system_clock_hxtal(void)
{
    uint32_t timeout = 0U;
    uint32_t stab_flag = 0U;
    __IO uint32_t reg_temp;
    /* enable HXTAL */
    RCU_CTL |= RCU_CTL_HXTALEN;

    /* wait until HXTAL is stable or the startup time is longer than HXTAL_STARTUP_TIMEOUT */
    do{
        timeout++;
        stab_flag = (RCU_CTL & RCU_CTL_HXTALSTB);
    }while((0U == stab_flag) && (HXTAL_STARTUP_TIMEOUT != timeout));
    
    /* if fail */
    if(0U == (RCU_CTL & RCU_CTL_HXTALSTB)){
        while(1){
        }
    }
    
    /* AHB = SYSCLK */
    RCU_CFG0 |= RCU_AHB_CKSYS_DIV1;
    /* APB2 = AHB/1 */
    RCU_CFG0 |= RCU_APB2_CKAHB_DIV1;
    /* APB1 = AHB/1 */
    RCU_CFG0 |= RCU_APB1_CKAHB_DIV1;
    
    reg_temp = RCU_CFG0;
    /* select HXTAL as system clock */
    reg_temp &= ~RCU_CFG0_SCS;
    reg_temp |= RCU_CKSYSSRC_HXTAL;
    RCU_CFG0 = reg_temp;
    
    /* wait until HXTAL is selected as system clock */
    while(RCU_SCSS_HXTAL != (RCU_CFG0 & RCU_CFG0_SCSS)){
    }
}
#elif defined (__SYSTEM_CLOCK_200M_PLL_HXTAL)
static void system_clock_200m_hxtal(void)
{
    uint32_t timeout = 0U;
    uint32_t stab_flag = 0U;
    __IO uint32_t reg_temp;

    /* enable HXTAL */
    RCU_CTL |= RCU_CTL_HXTALEN;

    /* wait until HXTAL is stable or the startup time is longer than HXTAL_STARTUP_TIMEOUT */
    do{
        timeout++;
        stab_flag = (RCU_CTL & RCU_CTL_HXTALSTB);
    }while((0U == stab_flag) && (HXTAL_STARTUP_TIMEOUT != timeout));

    /* if fail */
    if(0U == (RCU_CTL & RCU_CTL_HXTALSTB)){
        while(1){
        }
    }
    FMC_WS = (FMC_WS & (~FMC_WS_WSCNT)) | FMC_WAIT_STATE_5;

    RCU_APB1EN |= RCU_APB1EN_PMUEN;

    /* AHB = SYSCLK/4 */
    RCU_CFG0 |= RCU_AHB_CKSYS_DIV4;
    /* APB2 = AHB/1 */
    RCU_CFG0 |= RCU_APB2_CKAHB_DIV1;
    /* APB1 = AHB/2 */
    RCU_CFG0 |= RCU_APB1_CKAHB_DIV2;

    /* CK_PLL0P = (CK_PREDIV0) * 25 = 200 MHz */ 
    RCU_CFG0 &= ~(RCU_CFG0_PLL0MF_0_3 | RCU_CFG0_PLL0MF_4 | RCU_CFG0_PLL0MF_5_6 | RCU_CFG0_PLL1SEL);
    RCU_CFG0 |=  RCU_PLL0_MUL25;

    /* CK_PREDIV0 = (CK_HXTAL)/1 = 8 MHz */ 
    RCU_CFG1 &= ~(RCU_CFG1_PLL0SEL | RCU_CFG1_PLL1MF | RCU_CFG1_PREDIV1 | RCU_CFG1_PREDIV0);
    RCU_CFG1 |= (RCU_PLL0SRC_HXTAL | RCU_PREDIV0_DIV1);

    /* enable PLL */
    RCU_CTL |= RCU_CTL_PLL0EN;

    /* wait until PLL is stable */
    while(0U == (RCU_CTL & RCU_CTL_PLL0STB)){
    }
    reg_temp = RCU_CFG0;
    /* select PLL as system clock */
    reg_temp &= ~RCU_CFG0_SCS;
    reg_temp |= RCU_CKSYSSRC_PLL0P;
    RCU_CFG0 = reg_temp;

    /* wait until PLL is selected as system clock */
    while(RCU_SCSS_PLL0P != (RCU_CFG0 & RCU_CFG0_SCSS)){
    }

    /* modify AHB clock to SYSCLK */
    RCU_MODIFY_UP_2(0x50U);
}

#elif defined (__SYSTEM_CLOCK_252M_PLL_HXTAL)
/*!
    \brief      configure the system clock to 252M by PLL which selects HXTAL as its clock source
    \param[in]  none
    \param[out] none
    \retval     none
*/
static void system_clock_252m_hxtal(void)
{
    uint32_t timeout = 0U;
    uint32_t stab_flag = 0U;
    __IO uint32_t reg_temp;

    /* enable HXTAL */
    RCU_CTL |= RCU_CTL_HXTALEN;
    
    /* wait until HXTAL is stable or the startup time is longer than HXTAL_STARTUP_TIMEOUT */
    do{
        timeout++;
        stab_flag = (RCU_CTL & RCU_CTL_HXTALSTB);
    }while((0U == stab_flag) && (HXTAL_STARTUP_TIMEOUT != timeout));

    /* if fail */
    if(0U == (RCU_CTL & RCU_CTL_HXTALSTB)){
        while(1){
        }
    }

    FMC_WS = (FMC_WS & (~FMC_WS_WSCNT)) | FMC_WAIT_STATE_6;

    RCU_APB1EN |= RCU_APB1EN_PMUEN;

    /* AHB = SYSCLK/4 */
    RCU_CFG0 |= RCU_AHB_CKSYS_DIV4;
    /* APB2 = AHB/1 */
    RCU_CFG0 |= RCU_APB2_CKAHB_DIV1;
    /* APB1 = AHB/2 */
    RCU_CFG0 |= RCU_APB1_CKAHB_DIV2;

    /* CK_PLL0P = (CK_PREDIV0) * 63 = 252 MHz */ 
    RCU_CFG0 &= ~(RCU_CFG0_PLL0MF_0_3 | RCU_CFG0_PLL0MF_4 | RCU_CFG0_PLL0MF_5_6 | RCU_CFG0_PLL1SEL);
    RCU_CFG0 |=  RCU_PLL0_MUL63;

    /* CK_PREDIV0 = (CK_HXTAL)/2 = 4 MHz */ 
    RCU_CFG1 &= ~(RCU_CFG1_PLL0SEL | RCU_CFG1_PLL1MF | RCU_CFG1_PREDIV1 | RCU_CFG1_PREDIV0);
    RCU_CFG1 |= (RCU_PLL0SRC_HXTAL | RCU_PREDIV0_DIV2);

    /* enable PLL */
    RCU_CTL |= RCU_CTL_PLL0EN;

    /* wait until PLL is stable */
    while(0U == (RCU_CTL & RCU_CTL_PLL0STB)){
    }

    reg_temp = RCU_CFG0;
    /* select PLL as system clock */
    reg_temp &= ~RCU_CFG0_SCS;
    reg_temp |= RCU_CKSYSSRC_PLL0P;
    RCU_CFG0 = reg_temp;

    /* wait until PLL is selected as system clock */
    while(RCU_SCSS_PLL0P != (RCU_CFG0 & RCU_CFG0_SCSS)){
    }

    /* modify AHB clock to SYSCLK */
    RCU_MODIFY_UP_2(0x50U);
}

#elif defined (__SYSTEM_CLOCK_280M_PLL_HXTAL)
/*!
    \brief      configure the system clock to 280M by PLL which selects HXTAL as its clock source
    \param[in]  none
    \param[out] none
    \retval     none
*/
static void system_clock_280m_hxtal(void)
{
    uint32_t timeout = 0U;
    uint32_t stab_flag = 0U;
    __IO uint32_t reg_temp;

    /* enable HXTAL */
    RCU_CTL |= RCU_CTL_HXTALEN;
    
    /* wait until HXTAL is stable or the startup time is longer than HXTAL_STARTUP_TIMEOUT */
    do{
        timeout++;
        stab_flag = (RCU_CTL & RCU_CTL_HXTALSTB);
    }while((0U == stab_flag) && (HXTAL_STARTUP_TIMEOUT != timeout));

    /* if fail */
    if(0U == (RCU_CTL & RCU_CTL_HXTALSTB)){
        while(1){
        }
    }

    FMC_WS = (FMC_WS & (~FMC_WS_WSCNT)) | FMC_WAIT_STATE_7;

    RCU_APB1EN |= RCU_APB1EN_PMUEN;

    /* AHB = SYSCLK/4 */
    RCU_CFG0 |= RCU_AHB_CKSYS_DIV4;
    /* APB2 = AHB/1 */
    RCU_CFG0 |= RCU_APB2_CKAHB_DIV1;
    /* APB1 = AHB/2 */
    RCU_CFG0 |= RCU_APB1_CKAHB_DIV2;

    /* CK_PLL0P = (CK_PREDIV0) * 35 = 280 MHz */ 
    RCU_CFG0 &= ~(RCU_CFG0_PLL0MF_0_3 | RCU_CFG0_PLL0MF_4 | RCU_CFG0_PLL0MF_5_6 | RCU_CFG0_PLL1SEL);
    RCU_CFG0 |=  RCU_PLL0_MUL35;

    /* CK_PREDIV0 = (CK_HXTAL)/1 = 8 MHz */ 
    RCU_CFG1 &= ~(RCU_CFG1_PLL0SEL | RCU_CFG1_PLL1MF | RCU_CFG1_PREDIV1 | RCU_CFG1_PREDIV0);
    RCU_CFG1 |= (RCU_PLL0SRC_HXTAL | RCU_PREDIV0_DIV1);

    /* enable PLL */
    RCU_CTL |= RCU_CTL_PLL0EN;

    /* wait until PLL is stable */
    while(0U == (RCU_CTL & RCU_CTL_PLL0STB)){
    }

    reg_temp = RCU_CFG0;
    /* select PLL as system clock */
    reg_temp &= ~RCU_CFG0_SCS;
    reg_temp |= RCU_CKSYSSRC_PLL0P;
    RCU_CFG0 = reg_temp;

    /* wait until PLL is selected as system clock */
    while(RCU_SCSS_PLL0P != (RCU_CFG0 & RCU_CFG0_SCSS)){
    }

    /* modify AHB clock to SYSCLK */
    RCU_MODIFY_UP_2(0x50U);
}

#endif /* __SYSTEM_CLOCK_IRC8M */

/*!
    \brief      update the SystemCoreClock with current core clock retrieved from CPU registers
    \param[in]  none
    \param[out] none
    \retval     none
*/
void SystemCoreClockUpdate (void)
{
    uint32_t sws;
    uint32_t cksys_freq = 0U;
    uint32_t idx, clk_exp;
    uint32_t pll0sel, pll0mf, ck_src, prediv0, prediv1, pll1mf, pll0div;

    /* exponent of AHB clock divider */
    uint8_t ahb_exp[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 6, 7, 8, 9};

    sws = GET_BITS(RCU_CFG0, 2, 3);
    switch(sws){
    /* IRC8M is selected as CK_SYS */
    case SEL_IRC8M:
        cksys_freq = IRC8M_VALUE;
        break;
    /* HXTAL is selected as CK_SYS */
    case SEL_HXTAL:
        cksys_freq = HXTAL_VALUE;
        break;
    /* PLL is selected as CK_SYS */
    case SEL_PLL0P:
        /* get PLL0 clock source selection */
        pll0sel = GET_BITS(RCU_CFG1, 30, 31);
        switch(pll0sel){
        case 0U:
            ck_src = IRC8M_VALUE;
            break;
        case 1U:
            ck_src = IRC48M_VALUE;
            break;
        case 2U:
            ck_src = HXTAL_VALUE;
            break;
        case 3U:
            if(0U != (RCU_CFG0 & RCU_CFG0_PLL1SEL)){
                ck_src = IRC48M_VALUE;
            } else {
                ck_src = HXTAL_VALUE;
            }
            prediv1 = GET_BITS(RCU_CFG1, 4, 7) + 1U;
            ck_src /= prediv1;
            pll1mf = GET_BITS(RCU_CFG1, 8, 13);
            if(pll1mf < 4U){
                pll1mf = 4U;
            } else {
                pll1mf = pll1mf + 1U;
            }
            ck_src *= pll1mf;
            break;
        default:
            ck_src = IRC8M_VALUE;
            break;
        }

        prediv0 = GET_BITS(RCU_CFG1, 0, 3) + 1U;
        ck_src /= prediv0;

        pll0mf = GET_BITS(RCU_CFG0, 18, 21);
        if(0U != (RCU_CFG0 & RCU_CFG0_PLL0MF_4)){
            pll0mf |= 0x10U;
        }
        /* Get bits 5-6 of PLL0MF from bits 29-30 of CFG0 */
        pll0mf |= (GET_BITS(RCU_CFG0, 29, 30) << 5U);

        if(pll0mf < 5U){
            pll0mf = 5U;
        } else {
            pll0mf = pll0mf + 1U;
        }

        ck_src *= pll0mf;

        pll0div = GET_BITS(RCU_CFG1, 19, 22) + 1U;
        cksys_freq = ck_src / pll0div;
        break;
    default:
        cksys_freq = IRC8M_VALUE;
        break;
    }

    /* calculate HCLK (AHB) frequency */
    idx = GET_BITS(RCU_CFG0, 4, 7);
    clk_exp = ahb_exp[idx];
    SystemCoreClock = cksys_freq >> clk_exp;
}

#ifdef __FIRMWARE_VERSION_DEFINE
/*!
    \brief      get firmware version
    \param[in]  none
    \param[out] none
    \retval     firmware version
*/
uint32_t gd32e53x_firmware_version_get(void)
{
    return __GD32E53X_STDPERIPH_VERSION;
}
#endif /* __FIRMWARE_VERSION_DEFINE */
