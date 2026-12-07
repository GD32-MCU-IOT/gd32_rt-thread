;/*!
;    \file    startup_gd32e53x.s
;    \brief   start up file
;
;    \version 2026-11-17, V1.0.0, firmware for GD32E53x
;*/
;
;/*
; * Copyright (c) 2009-2021 Arm Limited. All rights reserved.
; * Copyright (c) 2026, GigaDevice Semiconductor Inc.
; *
; * SPDX-License-Identifier: Apache-2.0
; *
; * Licensed under the Apache License, Version 2.0 (the License); you may
; * not use this file except in compliance with the License.
; * You may obtain a copy of the License at
; *
; * www.apache.org/licenses/LICENSE-2.0
; *
; * Unless required by applicable law or agreed to in writing, software
; * distributed under the License is distributed on an AS IS BASIS, WITHOUT
; * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
; * See the License for the specific language governing permissions and
; * limitations under the License.
; */
;/* This file refers the CMSIS standard, some adjustments are made according to GigaDevice chips */


        MODULE  ?cstartup

        ;; Forward declaration of sections.
        SECTION CSTACK:DATA:NOROOT(3)

        SECTION .intvec:CODE:NOROOT(2)

        EXTERN  __iar_program_start
        EXTERN  SystemInit
        PUBLIC  __vector_table
        DATA
__vector_table
        DCD     sfe(CSTACK)                             ; Top of Stack
        DCD     Reset_Handler                           ; Reset Handler
        DCD     NMI_Handler                             ; NMI Handler
        DCD     HardFault_Handler                       ; Hard Fault Handler
        DCD     MemManage_Handler                       ; MPU Fault Handler
        DCD     BusFault_Handler                        ; Bus Fault Handler
        DCD     UsageFault_Handler                      ; Usage Fault Handler
        DCD     0                                       ; Reserved
        DCD     0                                       ; Reserved
        DCD     0                                       ; Reserved
        DCD     0                                       ; Reserved
        DCD     SVC_Handler                             ; SVCall Handler
        DCD     DebugMon_Handler                        ; Debug Monitor Handler
        DCD     0                                       ; Reserved
        DCD     PendSV_Handler                          ; PendSV Handler
        DCD     SysTick_Handler                         ; SysTick Handler

;               /* External interrupts handler */
        DCD     WWDGT_IRQHandler                        ; 16:Window Watchdog Timer
        DCD     LVD_IRQHandler                          ; 17:LVD through EXTI Line detect
        DCD     TAMPER_STAMP_IRQHandler                 ; 18:RTC Tamper and TimeStamp through EXTI Line detect
        DCD     RTC_WKUP_IRQHandler                     ; 19:RTC Wakeup from EXTI interrupt
        DCD     FMC_IRQHandler                          ; 20:FMC
        DCD     RCU_CTC_IRQHandler                      ; 21:RCU and CTC
        DCD     EXTI0_IRQHandler                        ; 22:EXTI Line 0
        DCD     EXTI1_IRQHandler                        ; 23:EXTI Line 1
        DCD     EXTI2_IRQHandler                        ; 24:EXTI Line 2
        DCD     EXTI3_IRQHandler                        ; 25:EXTI Line 3
        DCD     EXTI4_IRQHandler                        ; 26:EXTI Line 4
        DCD     DMA0_Channel0_IRQHandler                ; 27:DMA0 Channel0
        DCD     DMA0_Channel1_IRQHandler                ; 28:DMA0 Channel1
        DCD     DMA0_Channel2_IRQHandler                ; 29:DMA0 Channel2
        DCD     DMA0_Channel3_IRQHandler                ; 30:DMA0 Channel3
        DCD     DMA0_Channel4_IRQHandler                ; 31:DMA0 Channel4
        DCD     DMA0_Channel5_IRQHandler                ; 32:DMA0 Channel5
        DCD     DMA0_Channel6_IRQHandler                ; 33:DMA0 Channel6
        DCD     ADC0_1_IRQHandler                       ; 34:ADC0 and ADC1
        DCD     CAN0_TX_IRQHandler                      ; 35:CAN0 TX
        DCD     CAN0_RX0_IRQHandler                     ; 36:CAN0 RX0
        DCD     CAN0_RX1_IRQHandler                     ; 37:CAN0 RX1
        DCD     CAN0_EWMC_IRQHandler                    ; 38:CAN0 EWMC
        DCD     EXTI5_9_IRQHandler                      ; 39:EXTI5 to EXTI9
        DCD     TIMER0_BRK_TIMER14_IRQHandler           ; 40:TIMER0 Break and  TIMER14
        DCD     TIMER0_UP_TIMER9_IRQHandler             ; 41:TIMER0 Update and TIMER9
        DCD     TIMER0_TRG_CMT_TIMER10_IRQHandler       ; 42:TIMER0 Trigger and Commutation and TIMER10
        DCD     TIMER0_Channel_IRQHandler               ; 43:TIMER0 Channel Capture Compare
        DCD     TIMER1_IRQHandler                       ; 44:TIMER1
        DCD     TIMER2_IRQHandler                       ; 45:TIMER2
        DCD     TIMER3_IRQHandler                       ; 46:TIMER3
        DCD     I2C0_EV_IRQHandler                      ; 47:I2C0 Event
        DCD     I2C0_ER_IRQHandler                      ; 48:I2C0 Error
        DCD     I2C1_EV_IRQHandler                      ; 49:I2C1 Event
        DCD     I2C1_ER_IRQHandler                      ; 50:I2C1 Error
        DCD     SPI0_IRQHandler                         ; 51:SPI0
        DCD     SPI1_I2S1ADD_IRQHandler                 ; 52:SPI1 or I2S1ADD
        DCD     USART0_IRQHandler                       ; 53:USART0
        DCD     USART1_IRQHandler                       ; 54:USART1
        DCD     USART2_IRQHandler                       ; 55:USART2
        DCD     EXTI10_15_IRQHandler                    ; 56:EXTI10 to EXTI15
        DCD     RTC_Alarm_IRQHandler                    ; 57:RTC Alarm
        DCD     USBFS_WKUP_IRQHandler                   ; 58:USBFS Wakeup
        DCD     TIMER7_BRK_IRQHandler                   ; 59:TIMER7 Break
        DCD     TIMER7_UP_TIMER12_IRQHandler            ; 60:TIMER7 Update and TIMER12
        DCD     TIMER7_TRG_CMT_TIMER13_IRQHandler       ; 61:TIMER7 Trigger and Commutation and TIMER13
        DCD     TIMER7_Channel_IRQHandler               ; 62:TIMER7 Channel Capture Compare
        DCD     ADC2_IRQHandler                         ; 63:ADC2
        DCD     0                                       ; 64:Reserved
        DCD     SDIO_IRQHandler                         ; 65:SDIO
        DCD     TIMER4_IRQHandler                       ; 66:TIMER4
        DCD     SPI2_I2S2ADD_IRQHandler                 ; 67:SPI2 or I2S2ADD
        DCD     UART3_IRQHandler                        ; 68:UART3
        DCD     UART4_IRQHandler                        ; 69:UART4
        DCD     TIMER5_DAC_IRQHandler                   ; 70:TIMER5 or DAC
        DCD     TIMER6_IRQHandler                       ; 71:TIMER6
        DCD     DMA1_Channel0_IRQHandler                ; 72:DMA1 Channel0
        DCD     DMA1_Channel1_IRQHandler                ; 73:DMA1 Channel1
        DCD     DMA1_Channel2_IRQHandler                ; 74:DMA1 Channel2
        DCD     DMA1_Channel3_IRQHandler                ; 75:DMA1 Channel3
        DCD     DMA1_Channel4_IRQHandler                ; 76:DMA1 Channel4
        DCD     DMAMUX_IRQHandler                       ; 77:DMAMUX
        DCD     0                                       ; 78:Reserved
        DCD     CAN1_TX_IRQHandler                      ; 79:CAN1 TX
        DCD     CAN1_RX0_IRQHandler                     ; 80:CAN1 RX0
        DCD     CAN1_RX1_IRQHandler                     ; 81:CAN1 RX1
        DCD     CAN1_EWMC_IRQHandler                    ; 82:CAN1 EWMC
        DCD     USBFS_IRQHandler                        ; 83:USBFS
        DCD     0                                       ; 84:Reserved
        DCD     0                                       ; 85:Reserved
        DCD     0                                       ; 86:Reserved
        DCD     0                                       ; 87:Reserved
        DCD     0                                       ; 88:Reserved
        DCD     0                                       ; 89:Reserved
        DCD     0                                       ; 90:Reserved
        DCD     0                                       ; 91:Reserved
        DCD     0                                       ; 92:Reserved
        DCD     0                                       ; 93:Reserved
        DCD     CAN2_TX_IRQHandler                      ; 94:CAN2 TX
        DCD     CAN2_RX0_IRQHandler                     ; 95:CAN2 RX0
        DCD     CAN2_RX1_IRQHandler                     ; 96:CAN2 RX1
        DCD     CAN2_EWMC_IRQHandler                    ; 97:CAN2 EWMC
        DCD     I2C2_EV_IRQHandler                      ; 98:I2C2 Event
        DCD     I2C2_ER_IRQHandler                      ; 99:I2C2 Error
        DCD     USART5_IRQHandler                       ; 100:USART5
        DCD     I2C2_WKUP_IRQHandler                    ; 101:I2C2 Wakeup
        DCD     USART5_WKUP_IRQHandler                  ; 102:USART5 Wakeup
        DCD     FPU_IRQHandler                          ; 103:CPU FPU
        DCD     TRNG_IRQHandler                         ; 104:TRNG
        DCD     CAU_IRQHandler                          ; 105:CAU
        DCD     TIMER40_IRQHandler                      ; 106:TIMER40
        DCD     TIMER41_IRQHandler                      ; 107:TIMER41
        DCD     TIMER42_IRQHandler                      ; 108:TIMER42
        DCD     TIMER43_IRQHandler                      ; 109:TIMER43
        DCD     TIMER44_IRQHandler                      ; 110:TIMER44
        DCD     TIMER50_IRQHandler                      ; 111:TIMER50
        DCD     TIMER51_IRQHandler                      ; 112:TIMER51
        DCD     ICACHE_IRQHandler                       ; 113:ICACHE
        DCD     DCACHE_IRQHandler                       ; 114:DCACHE
        DCD     HAU_IRQHandler                          ; 115:HAU
        DCD     OSPI_IRQHandler                         ; 116:OSPI
        DCD     SPI3_IRQHandler                         ; 117:SPI3
        DCD     OVD_UVD_IRQHandler                      ; 118:OVD and UVD
        DCD     TIMER0_Channel_BRK_IRQHandler           ; 119:TIMER0 Channel break
        DCD     TIMER7_Channel_BRK_IRQHandler           ; 120:TIMER7 Channel break
        DCD     SYSCFG_IRQHandler                       ; 121:SYSCFG
        DCD     RCU_2_IRQHandler                        ; 122:RCU 2
        DCD     TIMER19_BRK_IRQHandler                  ; 123:TIMER19 Break
        DCD     TIMER19_UP_IRQHandler                   ; 124:TIMER19 Up
        DCD     TIMER19_TRG_CMT_IRQHandler              ; 125:TIMER19 Trigger and Commutation
        DCD     TIMER19_Channel_IRQHandler              ; 126:TIMER19 Channel Capture Compare
        DCD     TIMER19_Channel_BRK_IRQHandler          ; 127:TIMER19 Channel break
        DCD     CMP_IRQHandler                          ; 128:CMP
        DCD     CMP0_EXTI_IRQHandler                    ; 129:CMP0 WAKEUP
        DCD     CMP1_EXTI_IRQHandler                    ; 130:CMP1 WAKEUP

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; Default interrupt handlers.
;;
        THUMB

        PUBWEAK Reset_Handler
        SECTION .text:CODE:NOROOT:REORDER(2)
Reset_Handler

                 LDR     R0, =0x20000000
                 ADD     R1, R0, #0x8000
                 LDR     R2, =0x0
MEM_INIT         STRD    R2, R2, [ R0 ] , #8
                 CMP     R0, R1
                 BNE     MEM_INIT

SYSTEM_INIT
                 LDR     R0, =SystemInit
                 BLX     R0
                 LDR     R0, =__iar_program_start
                 BX      R0

        PUBWEAK NMI_Handler
        SECTION .text:CODE:NOROOT:REORDER(1)
NMI_Handler
        B NMI_Handler

        PUBWEAK HardFault_Handler
        SECTION .text:CODE:NOROOT:REORDER(1)
HardFault_Handler
        B HardFault_Handler

        PUBWEAK MemManage_Handler
        SECTION .text:CODE:NOROOT:REORDER(1)
MemManage_Handler
        B MemManage_Handler

        PUBWEAK BusFault_Handler
        SECTION .text:CODE:NOROOT:REORDER(1)
BusFault_Handler
        B BusFault_Handler

        PUBWEAK UsageFault_Handler
        SECTION .text:CODE:NOROOT:REORDER(1)
UsageFault_Handler
        B UsageFault_Handler

        PUBWEAK SVC_Handler
        SECTION .text:CODE:NOROOT:REORDER(1)
SVC_Handler
        B SVC_Handler

        PUBWEAK DebugMon_Handler
        SECTION .text:CODE:NOROOT:REORDER(1)
DebugMon_Handler
        B DebugMon_Handler

        PUBWEAK PendSV_Handler
        SECTION .text:CODE:NOROOT:REORDER(1)
PendSV_Handler
        B PendSV_Handler

        PUBWEAK SysTick_Handler
        SECTION .text:CODE:NOROOT:REORDER(1)
SysTick_Handler
        B SysTick_Handler

        PUBWEAK WWDGT_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
WWDGT_IRQHandler
        B WWDGT_IRQHandler

        PUBWEAK LVD_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
LVD_IRQHandler
        B LVD_IRQHandler

        PUBWEAK TAMPER_STAMP_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TAMPER_STAMP_IRQHandler
        B TAMPER_STAMP_IRQHandler

        PUBWEAK RTC_WKUP_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
RTC_WKUP_IRQHandler
        B RTC_WKUP_IRQHandler

        PUBWEAK FMC_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
FMC_IRQHandler
        B FMC_IRQHandler

        PUBWEAK RCU_CTC_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
RCU_CTC_IRQHandler
        B RCU_CTC_IRQHandler

        PUBWEAK EXTI0_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
EXTI0_IRQHandler
        B EXTI0_IRQHandler

        PUBWEAK EXTI1_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
EXTI1_IRQHandler
        B EXTI1_IRQHandler

        PUBWEAK EXTI2_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
EXTI2_IRQHandler
        B EXTI2_IRQHandler

        PUBWEAK EXTI3_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
EXTI3_IRQHandler
        B EXTI3_IRQHandler

        PUBWEAK EXTI4_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
EXTI4_IRQHandler
        B EXTI4_IRQHandler

        PUBWEAK DMA0_Channel0_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DMA0_Channel0_IRQHandler
        B DMA0_Channel0_IRQHandler

        PUBWEAK DMA0_Channel1_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DMA0_Channel1_IRQHandler
        B DMA0_Channel1_IRQHandler

        PUBWEAK DMA0_Channel2_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DMA0_Channel2_IRQHandler
        B DMA0_Channel2_IRQHandler

        PUBWEAK DMA0_Channel3_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DMA0_Channel3_IRQHandler
        B DMA0_Channel3_IRQHandler

        PUBWEAK DMA0_Channel4_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DMA0_Channel4_IRQHandler
        B DMA0_Channel4_IRQHandler

        PUBWEAK DMA0_Channel5_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DMA0_Channel5_IRQHandler
        B DMA0_Channel5_IRQHandler

        PUBWEAK DMA0_Channel6_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DMA0_Channel6_IRQHandler
        B DMA0_Channel6_IRQHandler

        PUBWEAK ADC0_1_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
ADC0_1_IRQHandler
        B ADC0_1_IRQHandler

        PUBWEAK CAN0_TX_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CAN0_TX_IRQHandler
        B CAN0_TX_IRQHandler

        PUBWEAK CAN0_RX0_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CAN0_RX0_IRQHandler
        B CAN0_RX0_IRQHandler

        PUBWEAK CAN0_RX1_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CAN0_RX1_IRQHandler
        B CAN0_RX1_IRQHandler

        PUBWEAK CAN0_EWMC_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CAN0_EWMC_IRQHandler
        B CAN0_EWMC_IRQHandler

        PUBWEAK EXTI5_9_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
EXTI5_9_IRQHandler
        B EXTI5_9_IRQHandler

        PUBWEAK TIMER0_BRK_TIMER14_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER0_BRK_TIMER14_IRQHandler
        B TIMER0_BRK_TIMER14_IRQHandler

        PUBWEAK TIMER0_UP_TIMER9_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER0_UP_TIMER9_IRQHandler
        B TIMER0_UP_TIMER9_IRQHandler

        PUBWEAK TIMER0_TRG_CMT_TIMER10_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER0_TRG_CMT_TIMER10_IRQHandler
        B TIMER0_TRG_CMT_TIMER10_IRQHandler

        PUBWEAK TIMER0_Channel_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER0_Channel_IRQHandler
        B TIMER0_Channel_IRQHandler

        PUBWEAK TIMER1_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER1_IRQHandler
        B TIMER1_IRQHandler

        PUBWEAK TIMER2_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER2_IRQHandler
        B TIMER2_IRQHandler

        PUBWEAK TIMER3_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER3_IRQHandler
        B TIMER3_IRQHandler

        PUBWEAK I2C0_EV_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
I2C0_EV_IRQHandler
        B I2C0_EV_IRQHandler

        PUBWEAK I2C0_ER_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
I2C0_ER_IRQHandler
        B I2C0_ER_IRQHandler

        PUBWEAK I2C1_EV_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
I2C1_EV_IRQHandler
        B I2C1_EV_IRQHandler

        PUBWEAK I2C1_ER_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
I2C1_ER_IRQHandler
        B I2C1_ER_IRQHandler

        PUBWEAK SPI0_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
SPI0_IRQHandler
        B SPI0_IRQHandler

        PUBWEAK SPI1_I2S1ADD_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
SPI1_I2S1ADD_IRQHandler
        B SPI1_I2S1ADD_IRQHandler

        PUBWEAK USART0_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
USART0_IRQHandler
        B USART0_IRQHandler

        PUBWEAK USART1_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
USART1_IRQHandler
        B USART1_IRQHandler

        PUBWEAK USART2_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
USART2_IRQHandler
        B USART2_IRQHandler

        PUBWEAK EXTI10_15_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
EXTI10_15_IRQHandler
        B EXTI10_15_IRQHandler

        PUBWEAK RTC_Alarm_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
RTC_Alarm_IRQHandler
        B RTC_Alarm_IRQHandler

        PUBWEAK USBFS_WKUP_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
USBFS_WKUP_IRQHandler
        B USBFS_WKUP_IRQHandler

        PUBWEAK TIMER7_BRK_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER7_BRK_IRQHandler
        B TIMER7_BRK_IRQHandler

        PUBWEAK TIMER7_UP_TIMER12_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER7_UP_TIMER12_IRQHandler
        B TIMER7_UP_TIMER12_IRQHandler

        PUBWEAK TIMER7_TRG_CMT_TIMER13_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER7_TRG_CMT_TIMER13_IRQHandler
        B TIMER7_TRG_CMT_TIMER13_IRQHandler

        PUBWEAK TIMER7_Channel_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER7_Channel_IRQHandler
        B TIMER7_Channel_IRQHandler

        PUBWEAK ADC2_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
ADC2_IRQHandler
        B ADC2_IRQHandler

        PUBWEAK SDIO_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
SDIO_IRQHandler
        B SDIO_IRQHandler

        PUBWEAK TIMER4_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER4_IRQHandler
        B TIMER4_IRQHandler

        PUBWEAK SPI2_I2S2ADD_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
SPI2_I2S2ADD_IRQHandler
        B SPI2_I2S2ADD_IRQHandler

        PUBWEAK UART3_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
UART3_IRQHandler
        B UART3_IRQHandler

        PUBWEAK UART4_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
UART4_IRQHandler
        B UART4_IRQHandler

        PUBWEAK TIMER5_DAC_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER5_DAC_IRQHandler
        B TIMER5_DAC_IRQHandler

        PUBWEAK TIMER6_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER6_IRQHandler
        B TIMER6_IRQHandler

        PUBWEAK DMA1_Channel0_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DMA1_Channel0_IRQHandler
        B DMA1_Channel0_IRQHandler

        PUBWEAK DMA1_Channel1_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DMA1_Channel1_IRQHandler
        B DMA1_Channel1_IRQHandler

        PUBWEAK DMA1_Channel2_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DMA1_Channel2_IRQHandler
        B DMA1_Channel2_IRQHandler

        PUBWEAK DMA1_Channel3_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DMA1_Channel3_IRQHandler
        B DMA1_Channel3_IRQHandler

        PUBWEAK DMA1_Channel4_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DMA1_Channel4_IRQHandler
        B DMA1_Channel4_IRQHandler

        PUBWEAK DMAMUX_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DMAMUX_IRQHandler
        B DMAMUX_IRQHandler

        PUBWEAK CAN1_TX_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CAN1_TX_IRQHandler
        B CAN1_TX_IRQHandler

        PUBWEAK CAN1_RX0_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CAN1_RX0_IRQHandler
        B CAN1_RX0_IRQHandler

        PUBWEAK CAN1_RX1_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CAN1_RX1_IRQHandler
        B CAN1_RX1_IRQHandler

        PUBWEAK CAN1_EWMC_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CAN1_EWMC_IRQHandler
        B CAN1_EWMC_IRQHandler

        PUBWEAK USBFS_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
USBFS_IRQHandler
        B USBFS_IRQHandler

        PUBWEAK CAN2_TX_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CAN2_TX_IRQHandler
        B CAN2_TX_IRQHandler

        PUBWEAK CAN2_RX0_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CAN2_RX0_IRQHandler
        B CAN2_RX0_IRQHandler

        PUBWEAK CAN2_RX1_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CAN2_RX1_IRQHandler
        B CAN2_RX1_IRQHandler

        PUBWEAK CAN2_EWMC_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CAN2_EWMC_IRQHandler
        B CAN2_EWMC_IRQHandler

        PUBWEAK I2C2_EV_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
I2C2_EV_IRQHandler
        B I2C2_EV_IRQHandler

        PUBWEAK I2C2_ER_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
I2C2_ER_IRQHandler
        B I2C2_ER_IRQHandler

        PUBWEAK USART5_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
USART5_IRQHandler
        B USART5_IRQHandler

        PUBWEAK I2C2_WKUP_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
I2C2_WKUP_IRQHandler
        B I2C2_WKUP_IRQHandler

        PUBWEAK USART5_WKUP_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
USART5_WKUP_IRQHandler
        B USART5_WKUP_IRQHandler

        PUBWEAK FPU_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
FPU_IRQHandler
        B FPU_IRQHandler

        PUBWEAK TRNG_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TRNG_IRQHandler
        B TRNG_IRQHandler

        PUBWEAK CAU_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CAU_IRQHandler
        B CAU_IRQHandler

        PUBWEAK TIMER40_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER40_IRQHandler
        B TIMER40_IRQHandler

        PUBWEAK TIMER41_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER41_IRQHandler
        B TIMER41_IRQHandler

        PUBWEAK TIMER42_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER42_IRQHandler
        B TIMER42_IRQHandler

        PUBWEAK TIMER43_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER43_IRQHandler
        B TIMER43_IRQHandler

        PUBWEAK TIMER44_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER44_IRQHandler
        B TIMER44_IRQHandler

        PUBWEAK TIMER50_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER50_IRQHandler
        B TIMER50_IRQHandler

        PUBWEAK TIMER51_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER51_IRQHandler
        B TIMER51_IRQHandler

        PUBWEAK ICACHE_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
ICACHE_IRQHandler
        B ICACHE_IRQHandler

        PUBWEAK DCACHE_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
DCACHE_IRQHandler
        B DCACHE_IRQHandler

        PUBWEAK HAU_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
HAU_IRQHandler
        B HAU_IRQHandler

        PUBWEAK OSPI_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
OSPI_IRQHandler
        B OSPI_IRQHandler

        PUBWEAK SPI3_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
SPI3_IRQHandler
        B SPI3_IRQHandler

        PUBWEAK OVD_UVD_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
OVD_UVD_IRQHandler
        B OVD_UVD_IRQHandler

        PUBWEAK TIMER0_Channel_BRK_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER0_Channel_BRK_IRQHandler
        B TIMER0_Channel_BRK_IRQHandler

        PUBWEAK TIMER7_Channel_BRK_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER7_Channel_BRK_IRQHandler
        B TIMER7_Channel_BRK_IRQHandler

        PUBWEAK SYSCFG_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
SYSCFG_IRQHandler
        B SYSCFG_IRQHandler

        PUBWEAK RCU_2_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
RCU_2_IRQHandler
        B RCU_2_IRQHandler

        PUBWEAK TIMER19_BRK_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER19_BRK_IRQHandler
        B TIMER19_BRK_IRQHandler

        PUBWEAK TIMER19_UP_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER19_UP_IRQHandler
        B TIMER19_UP_IRQHandler

        PUBWEAK TIMER19_TRG_CMT_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER19_TRG_CMT_IRQHandler
        B TIMER19_TRG_CMT_IRQHandler

        PUBWEAK TIMER19_Channel_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER19_Channel_IRQHandler
        B TIMER19_Channel_IRQHandler

        PUBWEAK TIMER19_Channel_BRK_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
TIMER19_Channel_BRK_IRQHandler
        B TIMER19_Channel_BRK_IRQHandler

        PUBWEAK CMP_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CMP_IRQHandler
        B CMP_IRQHandler

        PUBWEAK CMP0_EXTI_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CMP0_EXTI_IRQHandler
        B CMP0_EXTI_IRQHandler

        PUBWEAK CMP1_EXTI_IRQHandler
        SECTION .text:CODE:NOROOT:REORDER(1)
CMP1_EXTI_IRQHandler
        B CMP1_EXTI_IRQHandler

        END
