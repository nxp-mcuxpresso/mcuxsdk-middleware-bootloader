; -------------------------------------------------------------------------
;  @file:    startup_MIMXRT2661.s
;  @purpose: CMSIS Cortex-M85 Core Device Startup File
;            MIMXRT2661
;  @version: 1.0
;  @date:    2024-11-5
;  @build:   b250710
; -------------------------------------------------------------------------
;
; Copyright 1997-2016 Freescale Semiconductor, Inc.
; Copyright 2016-2025 NXP
; SPDX-License-Identifier: BSD-3-Clause
;
; The modules in this file are included in the libraries, and may be replaced
; by any user-defined modules that define the PUBLIC symbol _program_start or
; a user defined start symbol.
; To override the cstartup defined in the library, simply add your modified
; version to the workbench project.
;
; The vector table is normally located at address 0.
; When debugging in RAM, it can be located in RAM, aligned to at least 2^6.
; The name "__vector_table" has special meaning for C-SPY:
; it is where the SP start value is found, and the NVIC vector
; table register (VTOR) is initialized to this address if != 0.
;
; Cortex-M version
;

        MODULE  ?cstartup

        ;; Forward declaration of sections.
        SECTION CSTACK:DATA:NOROOT(3)

        SECTION .intvec:CODE:NOROOT(2)

        EXTERN  __iar_program_start
        EXTERN  SystemInit
        PUBLIC  __vector_table
        PUBLIC  __vector_table_0x1c
        PUBLIC  __Vectors
        PUBLIC  __Vectors_End
        PUBLIC  __Vectors_Size

        DATA

__iar_init$$done:              ; The vector table is not needed
                      ; until after copy initialization is done

__vector_table
        DCD     sfe(CSTACK)
        DCD     Reset_Handler

        DCD     NMI_Handler                                   ;NMI Handler
        DCD     HardFault_Handler                             ;Hard Fault Handler
        DCD     MemManage_Handler                             ;MPU Fault Handler
        DCD     BusFault_Handler                              ;Bus Fault Handler
        DCD     UsageFault_Handler                            ;Usage Fault Handler
__vector_table_0x1c
        DCD     0                                             ;Reserved
        DCD     0                                             ;Reserved
        DCD     0                                             ;Reserved
        DCD     0                                             ;Reserved
        DCD     SVC_Handler                                   ;SVCall Handler
        DCD     DebugMon_Handler                              ;Debug Monitor Handler
        DCD     0                                             ;Reserved
        DCD     PendSV_Handler                                ;PendSV Handler
        DCD     SysTick_Handler                               ;SysTick Handler

                                                              ;External Interrupts
        DCD     CM85_CTI_IRQHandler                           ;CM85: Cti Interrupt Request 0/Cti Interrupt Request 1
        DCD     Reserved17_IRQHandler                         ;Reserved interrupt 17
        DCD     Reserved18_IRQHandler                         ;Reserved interrupt 18
        DCD     CM85_ECC_ERROR_IRQHandler                     ;CM85: Single / Multi Bit Ecc Error From L1$ Or Tcm
        DCD     Reserved20_IRQHandler                         ;Reserved interrupt 20
        DCD     Reserved21_IRQHandler                         ;Reserved interrupt 21
        DCD     CMPT_MCM_IRQHandler                           ;CMPT MCM: Interrupt request
        DCD     CMPT_TRDC_IRQHandler                          ;CMPT TRDC: Interrupt request
        DCD     CMPT_NPU_IRQHandler                           ;CMPT NPU: Interrupt request
        DCD     CMPT_SRAMCTL_0_IRQHandler                     ;CMPT SRAMCTL0: Interrupt request
        DCD     CMPT_SRAMCTL_1_IRQHandler                     ;CMPT SRAMCTL1: Interrupt request
        DCD     CMPT_SRAMCTL_2_IRQHandler                     ;CMPT SRAMCTL2: Interrupt request
        DCD     Reserved28_IRQHandler                         ;Reserved interrupt
        DCD     Reserved29_IRQHandler                         ;xxx Interrupt 29
        DCD     Reserved30_IRQHandler                         ;xxx Interrupt 30
        DCD     Reserved31_IRQHandler                         ;xxx Interrupt 31
        DCD     CMPT_FREQME_IRQHandler                        ;CMPT FREQME: Interrupt request
        DCD     Reserved33_IRQHandler                         ;xxx Interrupt 33
        DCD     Reserved34_IRQHandler                         ;xxx Interrupt 34
        DCD     Reserved35_IRQHandler                         ;xxx Interrupt 35
        DCD     CMPT_LLC_IRQHandler                           ;CMPT LLC: Interrupt request
        DCD     Reserved37_IRQHandler                         ;xxx Interrupt 37
        DCD     Reserved38_IRQHandler                         ;xxx Interrupt 38
        DCD     Reserved39_IRQHandler                         ;xxx Interrupt 39
        DCD     CMPT_DAP_IRQHandler                           ;CMPT DAP: Interrupt request
        DCD     MAIN_TRDC_IRQHandler                          ;MAIN TRDC: Interrupt request
        DCD     XHB500_INT0_IRQHandler                        ;XHB500: Interrupt On Error Response for a Buffered Or Early Terminated Write
        DCD     Reserved43_IRQHandler                         ;xxx Interrupt 43
        DCD     MMU_IRQHandler                                ;MMU: Interrupt request
        DCD     MAIN_EDMA3_CH0_IRQHandler                     ;MAIN EDMA3: Channel 0 interrupt
        DCD     MAIN_EDMA3_CH1_IRQHandler                     ;MAIN EDMA3: Channel 1 interrupt
        DCD     MAIN_EDMA3_CH2_IRQHandler                     ;MAIN EDMA3: Channel 2 interrupt
        DCD     MAIN_EDMA3_CH3_IRQHandler                     ;MAIN EDMA3: Channel 3 interrupt
        DCD     MAIN_EDMA3_CH4_IRQHandler                     ;MAIN EDMA3: Channel 4 interrupt
        DCD     MAIN_EDMA3_CH5_IRQHandler                     ;MAIN EDMA3: Channel 5 interrupt
        DCD     MAIN_EDMA3_CH6_IRQHandler                     ;MAIN EDMA3: Channel 6 interrupt
        DCD     MAIN_EDMA3_CH7_IRQHandler                     ;MAIN EDMA3: Channel 7 interrupt
        DCD     MAIN_EDMA3_CH8_IRQHandler                     ;MAIN EDMA3: Channel 8 interrupt
        DCD     MAIN_EDMA3_CH9_IRQHandler                     ;MAIN EDMA3: Channel 9 interrupt
        DCD     MAIN_EDMA3_CH10_IRQHandler                    ;MAIN EDMA3: Channel 10 interrupt
        DCD     MAIN_EDMA3_CH11_IRQHandler                    ;MAIN EDMA3: Channel 11 interrupt
        DCD     MAIN_EDMA3_CH12_IRQHandler                    ;MAIN EDMA3: Channel 12 interrupt
        DCD     MAIN_EDMA3_CH13_IRQHandler                    ;MAIN EDMA3: Channel 13 interrupt
        DCD     MAIN_EDMA3_CH14_IRQHandler                    ;MAIN EDMA3: Channel 14 interrupt
        DCD     MAIN_EDMA3_CH15_IRQHandler                    ;MAIN EDMA3: Channel 15 interrupt
        DCD     MAIN_EDMA3_CH16_IRQHandler                    ;MAIN EDMA3: Channel 16 interrupt
        DCD     MAIN_EDMA3_CH17_IRQHandler                    ;MAIN EDMA3: Channel 17 interrupt
        DCD     MAIN_EDMA3_CH18_IRQHandler                    ;MAIN EDMA3: Channel 18 interrupt
        DCD     MAIN_EDMA3_CH19_IRQHandler                    ;MAIN EDMA3: Channel 19 interrupt
        DCD     MAIN_EDMA3_CH20_IRQHandler                    ;MAIN EDMA3: Channel 20 interrupt
        DCD     MAIN_EDMA3_CH21_IRQHandler                    ;MAIN EDMA3: Channel 21 interrupt
        DCD     MAIN_EDMA3_CH22_IRQHandler                    ;MAIN EDMA3: Channel 22 interrupt
        DCD     MAIN_EDMA3_CH23_IRQHandler                    ;MAIN EDMA3: Channel 23 interrupt
        DCD     MAIN_EDMA3_CH24_IRQHandler                    ;MAIN EDMA3: Channel 24 interrupt
        DCD     MAIN_EDMA3_CH25_IRQHandler                    ;MAIN EDMA3: Channel 25 interrupt
        DCD     MAIN_EDMA3_CH26_IRQHandler                    ;MAIN EDMA3: Channel 26 interrupt
        DCD     MAIN_EDMA3_CH27_IRQHandler                    ;MAIN EDMA3: Channel 27 interrupt
        DCD     MAIN_EDMA3_CH28_IRQHandler                    ;MAIN EDMA3: Channel 28 interrupt
        DCD     MAIN_EDMA3_CH29_IRQHandler                    ;MAIN EDMA3: Channel 29 interrupt
        DCD     MAIN_EDMA3_CH30_IRQHandler                    ;MAIN EDMA3: Channel 30 interrupt
        DCD     MAIN_EDMA3_CH31_IRQHandler                    ;MAIN EDMA3: Channel 31 interrupt
        DCD     MAIN_EDMA5_CH0_IRQHandler                     ;MAIN EDMA5: Channel 0 interrupt
        DCD     MAIN_EDMA5_CH1_IRQHandler                     ;MAIN EDMA5: Channel 1 interrupt
        DCD     MAIN_EDMA5_CH2_IRQHandler                     ;MAIN EDMA5: Channel 2 interrupt
        DCD     MAIN_EDMA5_CH3_IRQHandler                     ;MAIN EDMA5: Channel 3 interrupt
        DCD     MAIN_EDMA5_CH4_IRQHandler                     ;MAIN EDMA5: Channel 4 interrupt
        DCD     MAIN_EDMA5_CH5_IRQHandler                     ;MAIN EDMA5: Channel 5 interrupt
        DCD     MAIN_EDMA5_CH6_IRQHandler                     ;MAIN EDMA5: Channel 6 interrupt
        DCD     MAIN_EDMA5_CH7_IRQHandler                     ;MAIN EDMA5: Channel 7 interrupt
        DCD     MAIN_EDMA5_CH8_IRQHandler                     ;MAIN EDMA5: Channel 8 interrupt
        DCD     MAIN_EDMA5_CH9_IRQHandler                     ;MAIN EDMA5: Channel 9 interrupt
        DCD     MAIN_EDMA5_CH10_IRQHandler                    ;MAIN EDMA5: Channel 10 interrupt
        DCD     MAIN_EDMA5_CH11_IRQHandler                    ;MAIN EDMA5: Channel 11 interrupt
        DCD     MAIN_EDMA5_CH12_IRQHandler                    ;MAIN EDMA5: Channel 12 interrupt
        DCD     MAIN_EDMA5_CH13_IRQHandler                    ;MAIN EDMA5: Channel 13 interrupt
        DCD     MAIN_EDMA5_CH14_IRQHandler                    ;MAIN EDMA5: Channel 14 interrupt
        DCD     MAIN_EDMA5_CH15_IRQHandler                    ;MAIN EDMA5: Channel 15 interrupt
        DCD     MAIN_FREQME_IRQHandler                        ;MAIN FREQME: interrupt request
        DCD     HSP_STM_IRQHandler                            ;HSP STM: Interrupt request
        DCD     Reserved95_IRQHandler                         ;xxx Interrupt 95
        DCD     Reserved96_IRQHandler                         ;xxx Interrupt 96
        DCD     Reserved97_IRQHandler                         ;xxx Interrupt 97
        DCD     MAIN_XSPI0_IRQHandler                         ;MAIN XSPI0: interrupt request
        DCD     MAIN_XSPI1_IRQHandler                         ;MAIN XSPI1: interrupt request
        DCD     Reserved100_IRQHandler                        ;xxx Interrupt 100
        DCD     Reserved101_IRQHandler                        ;xxx Interrupt 101
        DCD     CGU_INT0_IRQHandler                           ;CGU: Vdda 0V8 Status Interrupt
        DCD     CGU_INT1_IRQHandler                           ;CGU: Audiopll Dnum Update Done Interrupt
        DCD     CGU_INT2_IRQHandler                           ;CGU: Videopll Dnum Update Done Interrupt
        DCD     CSSI_INT0_IRQHandler                          ;CSSI:Status/Error Interrupt/Active Interrupt
        DCD     CSSI_INT1_IRQHandler                          ;CSSI_MU: MU0A Ored Tx Interrupt To Mua
        DCD     CSSI_INT2_IRQHandler                          ;CSSI_MU: Mu1A Ored Tx Interrupt To Mua
        DCD     Reserved108_IRQHandler                        ;xxx Interrupt 108
        DCD     PMU_INT0_IRQHandler                           ;PMU: Ored All Sensor And Monitor Interrupts
        DCD     PMU_INT1_IRQHandler                           ;PMU: Body Bias Interrupt
        DCD     SYSCON_RESETCON_IRQHandler                    ;SYSCON RESETCON: Interrupt request
        DCD     SYSCON_FREQME_IRQHandler                      ;SYSCON FREQME: Interrupt request
        DCD     Reserved113_IRQHandler                        ;xxx Interrupt 113
        DCD     Reserved114_IRQHandler                        ;xxx Interrupt 114
        DCD     Reserved115_IRQHandler                        ;xxx Interrupt 115
        DCD     HSP_XBAR0_CH0_IRQHandler                      ;HSP XBAR0 Channel 0 interrupt
        DCD     HSP_XBAR0_CH1_IRQHandler                      ;HSP XBAR0 Channel 1 interrupt
        DCD     HSP_XBAR0_CH2_IRQHandler                      ;HSP XBAR0 Channel 2 interrupt
        DCD     HSP_XBAR0_CH3_IRQHandler                      ;HSP XBAR0 Channel 3 interrupt
        DCD     HSP_XBAR0_CH4_IRQHandler                      ;HSP XBAR0 Channel 4 interrupt
        DCD     HSP_XBAR0_CH5_IRQHandler                      ;HSP XBAR0 Channel 5 interrupt
        DCD     HSP_XBAR0_CH6_IRQHandler                      ;HSP XBAR0 Channel 6 interrupt
        DCD     HSP_XBAR0_CH7_IRQHandler                      ;HSP XBAR0 Channel 7 interrupt
        DCD     Reserved124_IRQHandler                        ;xxx Interrupt 124
        DCD     Reserved125_IRQHandler                        ;xxx Interrupt 125
        DCD     Reserved126_IRQHandler                        ;xxx Interrupt 126
        DCD     Reserved127_IRQHandler                        ;xxx Interrupt 127
        DCD     HSP_ADC0_IRQHandler                           ;HSP ADC0 interrupt
        DCD     HSP_ADC1_IRQHandler                           ;HSP ADC1 interrupt
        DCD     HSP_DAC_IRQHandler                            ;HSP DAC interrupt
        DCD     HSP_LPIT0_IRQHandler                          ;HSP LPIT0 interrupt
        DCD     HSP_LPIT1_IRQHandler                          ;HSP LPIT1 interrupt
        DCD     HSP_EFLEXPWM0_CH0_IRQHandler                  ;HSP EFLEXPWM0 channel 0 interrupt
        DCD     HSP_EFLEXPWM0_CH1_IRQHandler                  ;HSP EFLEXPWM0 channel 1 interrupt
        DCD     HSP_EFLEXPWM0_CH2_IRQHandler                  ;HSP EFLEXPWM0 channel 2 interrupt
        DCD     HSP_EFLEXPWM0_CH3_IRQHandler                  ;HSP EFLEXPWM0 channel 3 interrupt
        DCD     HSP_EFLEXPWM0_ERROR_IRQHandler                ;HSP EFLEXPWM0 fault interrupt
        DCD     HSP_EFLEXPWM1_CH0_IRQHandler                  ;HSP EFLEXPWM1 channel 0 interrupt
        DCD     HSP_EFLEXPWM1_CH1_IRQHandler                  ;HSP EFLEXPWM1 channel 1 interrupt
        DCD     HSP_EFLEXPWM1_CH2_IRQHandler                  ;HSP EFLEXPWM1 channel 2 interrupt
        DCD     HSP_EFLEXPWM1_CH3_IRQHandler                  ;HSP EFLEXPWM1 channel 3 interrupt
        DCD     HSP_EFLEXPWM1_ERROR_IRQHandler                ;HSP EFLEXPWM1 fault interrupt
        DCD     HSP_EFLEXPWM2_CH0_IRQHandler                  ;HSP EFLEXPWM2 channel 0 interrupt
        DCD     HSP_EFLEXPWM2_CH1_IRQHandler                  ;HSP EFLEXPWM2 channel 1 interrupt
        DCD     HSP_EFLEXPWM2_CH2_IRQHandler                  ;HSP EFLEXPWM2 channel 2 interrupt
        DCD     HSP_EFLEXPWM2_CH3_IRQHandler                  ;HSP EFLEXPWM2 channel 3 interrupt
        DCD     HSP_EFLEXPWM2_ERROR_IRQHandler                ;HSP EFLEXPWM2 fault interrupt
        DCD     HSP_EFLEXPWM3_CH0_IRQHandler                  ;HSP EFLEXPWM3 channel 0 interrupt
        DCD     HSP_EFLEXPWM3_CH1_IRQHandler                  ;HSP EFLEXPWM3 channel 1 interrupt
        DCD     HSP_EFLEXPWM3_CH2_IRQHandler                  ;HSP EFLEXPWM3 channel 2 interrupt
        DCD     HSP_EFLEXPWM3_CH3_IRQHandler                  ;HSP EFLEXPWM3 channel 3 interrupt
        DCD     HSP_EFLEXPWM3_ERROR_IRQHandler                ;HSP EFLEXPWM3 fault interrupt
        DCD     HSP_QTPM0_CH0_IRQHandler                      ;HSP QUADTPM0 channel 0 interrupt
        DCD     HSP_QTPM0_CH1_IRQHandler                      ;HSP QUADTPM0 channel 1 interrupt
        DCD     HSP_QTPM0_CH2_IRQHandler                      ;HSP QUADTPM0 channel 2 interrupt
        DCD     HSP_QTPM0_CH3_IRQHandler                      ;HSP QUADTPM0 channel 3 interrupt
        DCD     Reserved157_IRQHandler                        ;xxx Interrupt 157
        DCD     Reserved158_IRQHandler                        ;xxx Interrupt 158
        DCD     Reserved159_IRQHandler                        ;xxx Interrupt 159
        DCD     Reserved160_IRQHandler                        ;xxx Interrupt 160
        DCD     Reserved161_IRQHandler                        ;xxx Interrupt 161
        DCD     Reserved162_IRQHandler                        ;xxx Interrupt 162
        DCD     Reserved163_IRQHandler                        ;xxx Interrupt 163
        DCD     Reserved164_IRQHandler                        ;xxx Interrupt 164
        DCD     HSP_QTMR0_IRQHandler                          ;HSP QUADTMR0 interrupt
        DCD     HSP_QTMR1_IRQHandler                          ;HSP QUADTMR1 interrupt
        DCD     HSP_QTMR2_IRQHandler                          ;HSP QUADTMR2 interrupt
        DCD     HSP_QTMR3_IRQHandler                          ;HSP QUADTMR3 interrupt
        DCD     HSP_EQDC0_IRQHandler                          ;HSP EQDC0 interrupt
        DCD     HSP_EQDC1_IRQHandler                          ;HSP EQDC1 interrupt
        DCD     HSP_EQDC2_IRQHandler                          ;HSP EQDC2 interrupt
        DCD     HSP_EQDC3_IRQHandler                          ;HSP EQDC3 interrupt
        DCD     HSP_SINC0_CH0_IRQHandler                      ;HSP SINC0 channel 0 interrupt
        DCD     HSP_SINC0_CH1_IRQHandler                      ;HSP SINC0 channel 1 interrupt
        DCD     HSP_SINC0_CH2_IRQHandler                      ;HSP SINC0 channel 2 interrupt
        DCD     HSP_SINC0_CH3_IRQHandler                      ;HSP SINC0 channel 3 interrupt
        DCD     HSP_SINC1_CH0_IRQHandler                      ;HSP SINC1 channel 0 interrupt
        DCD     HSP_SINC1_CH1_IRQHandler                      ;HSP SINC1 channel 1 interrupt
        DCD     HSP_SINC1_CH2_IRQHandler                      ;HSP SINC1 channel 2 interrupt
        DCD     HSP_SINC1_CH3_IRQHandler                      ;HSP SINC1 channel 3 interrupt
        DCD     HSP_FLEXCAN0_IRQHandler                       ;HSP FLEXCAN0 interrupt
        DCD     HSP_FLEXCAN0_ERROR_IRQHandler                 ;HSP FLEXCAN0 error interrupt
        DCD     HSP_FLEXCAN1_IRQHandler                       ;HSP FLEXCAN1 interrupt
        DCD     HSP_FLEXCAN1_ERROR_IRQHandler                 ;HSP FLEXCAN1 error interrupt
        DCD     HSP_FLEXCAN2_IRQHandler                       ;HSP FLEXCAN2 interrupt
        DCD     HSP_FLEXCAN2_ERROR_IRQHandler                 ;HSP FLEXCAN2 error interrupt
        DCD     HSP_FLEXIO0_IRQHandler                        ;HSP FLEXIO0 interrupt
        DCD     HSP_FLEXIO1_IRQHandler                        ;HSP FLEXIO1 interrupt
        DCD     HSP_FLEXIO2_IRQHandler                        ;HSP FLEXIO2 interrupt
        DCD     HSP_I3C_IRQHandler                            ;HSP I3C interrupt
        DCD     HSP_LPI2C0_IRQHandler                         ;HSP LPI2C0 interrupt
        DCD     HSP_LPI2C1_IRQHandler                         ;HSP LPI2C1 interrupt
        DCD     Reserved193_IRQHandler                        ;Reserved interrupt
        DCD     Reserved194_IRQHandler                        ;Reserved interrupt
        DCD     HSP_LPSPI0_IRQHandler                         ;HSP LPSPI0 interrupt
        DCD     HSP_LPSPI1_IRQHandler                         ;HSP LPSPI1 interrupt
        DCD     HSP_LPSPI2_IRQHandler                         ;HSP LPSPI2 interrupt
        DCD     HSP_LPSPI3_IRQHandler                         ;HSP LPSPI3 interrupt
        DCD     HSP_LPSPI4_IRQHandler                         ;HSP LPSPI4 interrupt
        DCD     LPUART0_IRQHandler                            ;HSP LPUART0 interrupt
        DCD     HSP_LPUART1_IRQHandler                        ;HSP LPUART1 interrupt
        DCD     HSP_LPUART2_IRQHandler                        ;HSP LPUART2 interrupt
        DCD     HSP_LPUART3_IRQHandler                        ;HSP LPUART3 interrupt
        DCD     HSP_LPUART4_IRQHandler                        ;HSP LPUART4 interrupt
        DCD     HSP_LPUART5_IRQHandler                        ;HSP LPUART5 interrupt
        DCD     HSP_RGPIO0_CH0_IRQHandler                     ;HSP RGPIO0 channel 0 interrupt
        DCD     HSP_RGPIO0_CH1_IRQHandler                     ;HSP RGPIO0 channel 1 interrupt
        DCD     HSP_RGPIO1_CH0_IRQHandler                     ;HSP RGPIO1 channel 0 interrupt
        DCD     HSP_RGPIO1_CH1_IRQHandler                     ;HSP RGPIO1 channel 1 interrupt
        DCD     HSP_RGPIO2_CH0_IRQHandler                     ;HSP RGPIO2 channel 0 interrupt
        DCD     HSP_RGPIO2_CH1_IRQHandler                     ;HSP RGPIO2 channel 1 interrupt
        DCD     HSP_RGPIO3_CH0_IRQHandler                     ;HSP RGPIO3 channel 0 interrupt
        DCD     HSP_RGPIO3_CH1_IRQHandler                     ;HSP RGPIO3 channel 1 interrupt
        DCD     HSP_RGPIO4_CH0_IRQHandler                     ;HSP RGPIO4 channel 0 interrupt
        DCD     HSP_RGPIO4_CH1_IRQHandler                     ;HSP RGPIO4 channel 1 interrupt
        DCD     Reserved216_IRQHandler                        ;Reserved interrupt
        DCD     Reserved217_IRQHandler                        ;Reserved interrupt
        DCD     Reserved218_IRQHandler                        ;Reserved interrupt
        DCD     Reserved219_IRQHandler                        ;Reserved interrupt
        DCD     Reserved220_IRQHandler                        ;xxx Interrupt 220
        DCD     WAKE_TRDC_IRQHandler                          ;WAKE TRDC interrupt
        DCD     WAKE_XBAR_CH0_IRQHandler                      ;WAKE XBAR channel 0 interrupt
        DCD     WAKE_XBAR_CH1_IRQHandler                      ;WAKE XBAR channel 1 interrupt
        DCD     WAKE_EDMA3_CH0_IRQHandler                     ;WAKE EDMA3: Channel 0 interrupt
        DCD     WAKE_EDMA3_CH1_IRQHandler                     ;WAKE EDMA3: Channel 1 interrupt
        DCD     WAKE_EDMA3_CH2_IRQHandler                     ;WAKE EDMA3: Channel 2 interrupt
        DCD     WAKE_EDMA3_CH3_IRQHandler                     ;WAKE EDMA3: Channel 3 interrupt
        DCD     WAKE_EDMA3_CH4_IRQHandler                     ;WAKE EDMA3: Channel 4 interrupt
        DCD     WAKE_EDMA3_CH5_IRQHandler                     ;WAKE EDMA3: Channel 5 interrupt
        DCD     WAKE_EDMA3_CH6_IRQHandler                     ;WAKE EDMA3: Channel 6 interrupt
        DCD     WAKE_EDMA3_CH7_IRQHandler                     ;WAKE EDMA3: Channel 7 interrupt
        DCD     WAKE_ACMP0_IRQHandler                         ;WAKE CMP0 interrupt
        DCD     WAKE_ACMP1_IRQHandler                         ;WAKE CMP1 interrupt
        DCD     WAKE_ACMP2_IRQHandler                         ;WAKE CMP2 interrupt
        DCD     WAKE_ACMP3_IRQHandler                         ;WAKE CMP3 interrupt
        DCD     WAKE_EWM_IRQHandler                           ;WAKE EWM interrupt
        DCD     WAKE_FREQME_IRQHandler                        ;WAKE FREQME interrupt
        DCD     WAKE_LPTMR0_IRQHandler                        ;WAKE LPTMR0 interrupt
        DCD     WAKE_LPTMR1_IRQHandler                        ;WAKE LPTMR1 interrupt
        DCD     WAKE_QTPM_CH0_IRQHandler                      ;WAKE QTPM channel 0 interrupt
        DCD     WAKE_QTPM_CH1_IRQHandler                      ;WAKE QTPM channel 1 interrupt
        DCD     WAKE_QTPM_CH2_IRQHandler                      ;WAKE QTPM channel 2 interrupt
        DCD     WAKE_QTPM_CH3_IRQHandler                      ;WAKE QTPM channel 3 interrupt
        DCD     WAKE_SWT0_IRQHandler                          ;WAKE SWT0 interrupt
        DCD     WAKE_SWT1_IRQHandler                          ;WAKE SWT1 interrupt
        DCD     Reserved246_IRQHandler                        ;Reserved interrupt
        DCD     Reserved247_IRQHandler                        ;Reserved interrupt
        DCD     Reserved248_IRQHandler                        ;xxx Interrupt 248
        DCD     Reserved249_IRQHandler                        ;xxx Interrupt 249
        DCD     WAKE_I3C_IRQHandler                           ;WAKE I3C interrupt
        DCD     WAKE_LPI2C0_IRQHandler                        ;WAKE LPI2C0 interrupt
        DCD     WAKE_LPI2C1_IRQHandler                        ;WAKE LPI2C1 interrupt
        DCD     WAKE_LPSPI_IRQHandler                         ;WAKE LPSPI interrupt
        DCD     WAKE_LPUART0_IRQHandler                       ;WAKE LPUART0 interrupt
        DCD     WAKE_LPUART1_IRQHandler                       ;WAKE LPUART1 interrupt
        DCD     WAKE_RGPIO_CH0_IRQHandler                     ;WAKE RGPIO channel 0 interrupt
        DCD     WAKE_RGPIO_CH1_IRQHandler                     ;WAKE RGPIO channel 1 interrupt
        DCD     WAKE_MICFIL_FIFO_IRQHandler                   ;WAKE MICIFL  Filter Results Available (Fifo) Interrupt/
        DCD     WAKE_MICFIL_ERROR_IRQHandler                  ;WAKE MICIFL Error interrupt
        DCD     WAKE_MICFIL_HWVAD_ACT_IRQHandler              ;WAKE MICIFL Hwvad Activation interrupt
        DCD     WAKE_MICFIL_HWVAD_EXC_IRQHandler              ;WAKE MICIFL Hwvad Exception Interrupt
        DCD     Reserved262_IRQHandler                        ;xxx Interrupt 262
        DCD     BBSM_INT0_IRQHandler                          ;BBSM: Alarm interrupt0
        DCD     BBSM_INT1_IRQHandler                          ;BBSM: Alarm interrupt1
        DCD     VBAT_TDET_IRQHandler                          ;VBAT TDET interrupt
        DCD     VBAT_LPTMR_IRQHandler                         ;VBAT LPTMR interrupt
        DCD     VBAT_RTC_IRQHandler                           ;VBAT RTC interrupt
        DCD     VBAT_RGPIO_CH0_IRQHandler                     ;VBAT RGPIO channel 0 interrupt
        DCD     VBAT_RGPIO_CH1_IRQHandler                     ;VBAT RGPIO channel 1 interrupt
        DCD     VBATCON_IRQHandler                            ;vabtcon Interrupt Request
        DCD     AUDIO_TRDC_IRQHandler                         ;AUDIO TRDC interrupt
        DCD     AUDIO_SAI0_IRQHandler                         ;AUDIO SAI0 interrupt
        DCD     AUDIO_SAI1_IRQHandler                         ;AUDIO SAI1 interrupt
        DCD     AUDIO_SAI2_IRQHandler                         ;AUDIO SAI2 interrupt
        DCD     Reserved275_IRQHandler                        ;xxx Interrupt 275
        DCD     Reserved276_IRQHandler                        ;xxx Interrupt 276
        DCD     Reserved277_IRQHandler                        ;xxx Interrupt 277
        DCD     AUDIO_MICFIL_FIFO_IRQHandler                  ;AUDIO MICDIL Filter Results Available (Fifo) Interrupt
        DCD     AUDIO_MICFIL_ERROR_IRQHandler                 ;AUDIO MICDIL Error interrupt
        DCD     Reserved280_IRQHandler                        ;xxx Interrupt 280
        DCD     Reserved281_IRQHandler                        ;xxx Interrupt 281
        DCD     Reserved282_IRQHandler                        ;xxx Interrupt 282
        DCD     Reserved283_IRQHandler                        ;xxx Interrupt 283
        DCD     Reserved284_IRQHandler                        ;xxx Interrupt 284
        DCD     Reserved285_IRQHandler                        ;xxx Interrupt 285
        DCD     AUDIO_SPDIF_IRQHandler                        ;AUDIO SPDIF interrupt
        DCD     AUDIO_EDMA3_CH0_IRQHandler                    ;AUDIO EDMA3: Channel 0 interrupt
        DCD     AUDIO_EDMA3_CH1_IRQHandler                    ;AUDIO EDMA3: Channel 1 interrupt
        DCD     AUDIO_EDMA3_CH2_IRQHandler                    ;AUDIO EDMA3: Channel 2 interrupt
        DCD     AUDIO_EDMA3_CH3_IRQHandler                    ;AUDIO EDMA3: Channel 3 interrupt
        DCD     AUDIO_EDMA3_CH4_IRQHandler                    ;AUDIO EDMA3: Channel 4 interrupt
        DCD     AUDIO_EDMA3_CH5_IRQHandler                    ;AUDIO EDMA3: Channel 5 interrupt
        DCD     AUDIO_EDMA3_CH6_IRQHandler                    ;AUDIO EDMA3: Channel 6 interrupt
        DCD     AUDIO_EDMA3_CH7_IRQHandler                    ;AUDIO EDMA3: Channel 7 interrupt
        DCD     Reserved295_IRQHandler                        ;xxx Interrupt 295
        DCD     Reserved296_IRQHandler                        ;xxx Interrupt 296
        DCD     Reserved297_IRQHandler                        ;xxx Interrupt 297
        DCD     Reserved298_IRQHandler                        ;xxx Interrupt 298
        DCD     Reserved299_IRQHandler                        ;xxx Interrupt 299
        DCD     Reserved300_IRQHandler                        ;xxx Interrupt 300
        DCD     Reserved301_IRQHandler                        ;xxx Interrupt 301
        DCD     Reserved302_IRQHandler                        ;xxx Interrupt 302
        DCD     Reserved303_IRQHandler                        ;xxx Interrupt 303
        DCD     AUDIO_ASRC_IRQHandler                         ;AUDIO ASRC interrupt
        DCD     AUDIO_FREQME_IRQHandler                       ;AUDIO FREQME interrupt
        DCD     Reserved306_IRQHandler                        ;xxx Interrupt 306
        DCD     Reserved307_IRQHandler                        ;xxx Interrupt 307
        DCD     Reserved308_IRQHandler                        ;xxx Interrupt 308
        DCD     Reserved309_IRQHandler                        ;xxx Interrupt 309
        DCD     Reserved310_IRQHandler                        ;xxx Interrupt 310
        DCD     COMM_TRDC_IRQHandler                          ;COMM TRDC interrupt
        DCD     COMM_ENET_QOS_IRQHandler                      ;COMM ENET_QOS interrupt
        DCD     COMM_ENET_QOS_TX_IRQHandler                   ;ENET_QOS: Per Channel Transmit Interrupt Signal To Host System
        DCD     COMM_ENET_QOS_RX_IRQHandler                   ;ENET_QOS: Per Channel Receive Interrupt Signal To Host System
        DCD     COMM_ENET_TX_IRQHandler                       ;COMM ENET RX interrupt
        DCD     COMM_ENET_RX_IRQHandler                       ;COMM ENET TX interrupt
        DCD     COMM_ENET_OTHER_IRQHandler                    ;ENET_1G_MAC: ETH OTHER_INT0_17
        DCD     COMM_ENET_1588_IRQHandler                     ;ENET_1G_MAC: IEEE-1588 Timer Interrupt
        DCD     COMM_FlexSPI_IRQHandler                       ;COMM FlexSPI interrupt
        DCD     COMM_USB0_IRQHandler                          ;COMM USB0 interrupt
        DCD     COMM_USBPHY_IRQHandler                        ;COMM USBPHY interrupt
        DCD     COMM_USB1_IRQHandler                          ;COMM USB1 interrupt
        DCD     COMM_USDHC0_IRQHandler                        ;COMM USDHC0 interrupt
        DCD     COMM_USDHC1_IRQHandler                        ;COMM USDHC1 interrupt
        DCD     Reserved325_IRQHandler                        ;xxx Interrupt 325
        DCD     XENO_PHY0_IRQHandler                          ;XENO_PHY0:Functional IRQ1 interrupt request
        DCD     Reserved327_IRQHandler                        ;xxx Interrupt 327
        DCD     XENO_PHY1_IRQHandler                          ;XENO_PHY1:Functional IRQ1 interrupt request
        DCD     Reserved329_IRQHandler                        ;xxx Interrupt 329
        DCD     COMM_FREQME_IRQHandler                        ;COMM FREQME interrupt
        DCD     MEDIA_TRDC_IRQHandler                         ;MEDIA TRDC interrupt
        DCD     XHB500_INT1_IRQHandler                        ;XHB500: Interrupt On Error Response for a Buffered Or Early Terminated Write
        DCD     MEDIA_DCIF_CH0_IRQHandler                     ;MEDIA DCIF channel 0 interrupt
        DCD     MEDIA_DCIF_CH1_IRQHandler                     ;MEDIA DCIF channel 1 interrupt
        DCD     MEDIA_DCIF_CH2_IRQHandler                     ;MEDIA DCIF channel 2 interrupt
        DCD     MEDIA_DCIF_CH3_IRQHandler                     ;MEDIA DCIF channel 3 interrupt
        DCD     MEDIA_DCIF_CH4_IRQHandler                     ;MEDIA DCIF channel 4 interrupt
        DCD     MEDIA_DCIF_CH5_IRQHandler                     ;MEDIA DCIF channel 5 interrupt
        DCD     MEDIA_DCIF_CH6_IRQHandler                     ;MEDIA DCIF channel 6 interrupt
        DCD     MEDIA_DCIF_CH7_IRQHandler                     ;MEDIA DCIF channel 7 interrupt
        DCD     MEDIA_DCIF_CH8_IRQHandler                     ;MEDIA DCIF channel 8 interrupt
        DCD     CSI_IRQHandler                                ;CSI:CSI Interrupt Request
        DCD     MEDIA_REFORMATTER_IRQHandler                  ;MEDIA REFORMATTER interrupt
        DCD     MEDIA_ISI_IRQHandler                          ;MEDIA ISI interrupt
        DCD     MEDIA_TINGPU_IRQHandler                       ;MEDIA TINGPU interrupt
        DCD     MEDIA_JPEGDEC_IRQHandler                      ;MEDIA JPEGDEC interrupt
        DCD     MIPI_CSI_IRQHandler                           ;MIPI_CSI: Interrupt Request
        DCD     MIPI_DSI_IRQHandler                           ;MIPI_DSI: Interrupt Request
        DCD     MEDIA_FREQME_IRQHandler                       ;MEDIA FREQME interrupt
__Vectors_End

__Vectors       EQU   __vector_table
__Vectors_Size  EQU   __Vectors_End - __Vectors


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; Default interrupt handlers.
;;
        THUMB

        PUBWEAK Reset_Handler
        SECTION .text:CODE:REORDER:NOROOT(2)
Reset_Handler
        CPSID   I               ; Mask interrupts
        LDR     R0, =0xE000ED08
        LDR     R1, =__vector_table
        STR     R1, [R0]
        LDR     R2, [R1]
        MSR     MSP, R2
        LDR     R0, =sfb(CSTACK)
        MSR     MSPLIM, R0
        LDR     R0, =SystemInit
        BLX     R0
        CPSIE   I               ; Unmask interrupts
        LDR     R0, =__iar_program_start
        BX      R0

        PUBWEAK NMI_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
NMI_Handler
        B .

        PUBWEAK HardFault_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
HardFault_Handler
        B .

        PUBWEAK MemManage_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
MemManage_Handler
        B .

        PUBWEAK BusFault_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
BusFault_Handler
        B .

        PUBWEAK UsageFault_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
UsageFault_Handler
        B .

        PUBWEAK SVC_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
SVC_Handler
        B .

        PUBWEAK DebugMon_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
DebugMon_Handler
        B .

        PUBWEAK PendSV_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
PendSV_Handler
        B .

        PUBWEAK SysTick_Handler
        SECTION .text:CODE:REORDER:NOROOT(1)
SysTick_Handler
        B .

        PUBWEAK CM85_CTI_IRQHandler
        PUBWEAK Reserved17_IRQHandler
        PUBWEAK Reserved18_IRQHandler
        PUBWEAK CM85_ECC_ERROR_IRQHandler
        PUBWEAK Reserved20_IRQHandler
        PUBWEAK Reserved21_IRQHandler
        PUBWEAK CMPT_MCM_IRQHandler
        PUBWEAK CMPT_TRDC_IRQHandler
        PUBWEAK CMPT_TRDC_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
CMPT_TRDC_IRQHandler
        LDR     R0, =CMPT_TRDC_DriverIRQHandler
        BX      R0

        PUBWEAK CMPT_NPU_IRQHandler
        PUBWEAK CMPT_SRAMCTL_0_IRQHandler
        PUBWEAK CMPT_SRAMCTL_0_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
CMPT_SRAMCTL_0_IRQHandler
        LDR     R0, =CMPT_SRAMCTL_0_DriverIRQHandler
        BX      R0

        PUBWEAK CMPT_SRAMCTL_1_IRQHandler
        PUBWEAK CMPT_SRAMCTL_1_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
CMPT_SRAMCTL_1_IRQHandler
        LDR     R0, =CMPT_SRAMCTL_1_DriverIRQHandler
        BX      R0

        PUBWEAK CMPT_SRAMCTL_2_IRQHandler
        PUBWEAK CMPT_SRAMCTL_2_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
CMPT_SRAMCTL_2_IRQHandler
        LDR     R0, =CMPT_SRAMCTL_2_DriverIRQHandler
        BX      R0

        PUBWEAK Reserved28_IRQHandler
        PUBWEAK Reserved29_IRQHandler
        PUBWEAK Reserved30_IRQHandler
        PUBWEAK Reserved31_IRQHandler
        PUBWEAK CMPT_FREQME_IRQHandler
        PUBWEAK CMPT_FREQME_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
CMPT_FREQME_IRQHandler
        LDR     R0, =CMPT_FREQME_DriverIRQHandler
        BX      R0

        PUBWEAK Reserved33_IRQHandler
        PUBWEAK Reserved34_IRQHandler
        PUBWEAK Reserved35_IRQHandler
        PUBWEAK CMPT_LLC_IRQHandler
        PUBWEAK CMPT_LLC_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
CMPT_LLC_IRQHandler
        LDR     R0, =CMPT_LLC_DriverIRQHandler
        BX      R0

        PUBWEAK Reserved37_IRQHandler
        PUBWEAK Reserved38_IRQHandler
        PUBWEAK Reserved39_IRQHandler
        PUBWEAK CMPT_DAP_IRQHandler
        PUBWEAK MAIN_TRDC_IRQHandler
        PUBWEAK MAIN_TRDC_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_TRDC_IRQHandler
        LDR     R0, =MAIN_TRDC_DriverIRQHandler
        BX      R0

        PUBWEAK XHB500_INT0_IRQHandler
        PUBWEAK Reserved43_IRQHandler
        PUBWEAK MMU_IRQHandler
        PUBWEAK MAIN_EDMA3_CH0_IRQHandler
        PUBWEAK MAIN_EDMA3_CH0_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH0_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH0_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH1_IRQHandler
        PUBWEAK MAIN_EDMA3_CH1_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH1_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH1_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH2_IRQHandler
        PUBWEAK MAIN_EDMA3_CH2_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH2_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH2_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH3_IRQHandler
        PUBWEAK MAIN_EDMA3_CH3_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH3_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH3_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH4_IRQHandler
        PUBWEAK MAIN_EDMA3_CH4_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH4_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH4_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH5_IRQHandler
        PUBWEAK MAIN_EDMA3_CH5_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH5_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH5_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH6_IRQHandler
        PUBWEAK MAIN_EDMA3_CH6_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH6_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH6_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH7_IRQHandler
        PUBWEAK MAIN_EDMA3_CH7_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH7_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH7_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH8_IRQHandler
        PUBWEAK MAIN_EDMA3_CH8_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH8_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH8_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH9_IRQHandler
        PUBWEAK MAIN_EDMA3_CH9_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH9_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH9_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH10_IRQHandler
        PUBWEAK MAIN_EDMA3_CH10_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH10_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH10_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH11_IRQHandler
        PUBWEAK MAIN_EDMA3_CH11_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH11_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH11_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH12_IRQHandler
        PUBWEAK MAIN_EDMA3_CH12_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH12_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH12_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH13_IRQHandler
        PUBWEAK MAIN_EDMA3_CH13_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH13_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH13_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH14_IRQHandler
        PUBWEAK MAIN_EDMA3_CH14_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH14_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH14_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH15_IRQHandler
        PUBWEAK MAIN_EDMA3_CH15_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH15_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH15_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH16_IRQHandler
        PUBWEAK MAIN_EDMA3_CH16_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH16_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH16_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH17_IRQHandler
        PUBWEAK MAIN_EDMA3_CH17_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH17_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH17_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH18_IRQHandler
        PUBWEAK MAIN_EDMA3_CH18_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH18_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH18_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH19_IRQHandler
        PUBWEAK MAIN_EDMA3_CH19_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH19_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH19_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH20_IRQHandler
        PUBWEAK MAIN_EDMA3_CH20_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH20_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH20_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH21_IRQHandler
        PUBWEAK MAIN_EDMA3_CH21_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH21_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH21_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH22_IRQHandler
        PUBWEAK MAIN_EDMA3_CH22_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH22_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH22_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH23_IRQHandler
        PUBWEAK MAIN_EDMA3_CH23_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH23_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH23_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH24_IRQHandler
        PUBWEAK MAIN_EDMA3_CH24_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH24_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH24_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH25_IRQHandler
        PUBWEAK MAIN_EDMA3_CH25_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH25_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH25_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH26_IRQHandler
        PUBWEAK MAIN_EDMA3_CH26_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH26_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH26_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH27_IRQHandler
        PUBWEAK MAIN_EDMA3_CH27_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH27_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH27_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH28_IRQHandler
        PUBWEAK MAIN_EDMA3_CH28_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH28_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH28_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH29_IRQHandler
        PUBWEAK MAIN_EDMA3_CH29_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH29_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH29_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH30_IRQHandler
        PUBWEAK MAIN_EDMA3_CH30_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH30_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH30_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA3_CH31_IRQHandler
        PUBWEAK MAIN_EDMA3_CH31_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA3_CH31_IRQHandler
        LDR     R0, =MAIN_EDMA3_CH31_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH0_IRQHandler
        PUBWEAK MAIN_EDMA5_CH0_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH0_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH0_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH1_IRQHandler
        PUBWEAK MAIN_EDMA5_CH1_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH1_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH1_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH2_IRQHandler
        PUBWEAK MAIN_EDMA5_CH2_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH2_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH2_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH3_IRQHandler
        PUBWEAK MAIN_EDMA5_CH3_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH3_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH3_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH4_IRQHandler
        PUBWEAK MAIN_EDMA5_CH4_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH4_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH4_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH5_IRQHandler
        PUBWEAK MAIN_EDMA5_CH5_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH5_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH5_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH6_IRQHandler
        PUBWEAK MAIN_EDMA5_CH6_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH6_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH6_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH7_IRQHandler
        PUBWEAK MAIN_EDMA5_CH7_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH7_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH7_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH8_IRQHandler
        PUBWEAK MAIN_EDMA5_CH8_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH8_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH8_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH9_IRQHandler
        PUBWEAK MAIN_EDMA5_CH9_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH9_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH9_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH10_IRQHandler
        PUBWEAK MAIN_EDMA5_CH10_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH10_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH10_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH11_IRQHandler
        PUBWEAK MAIN_EDMA5_CH11_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH11_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH11_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH12_IRQHandler
        PUBWEAK MAIN_EDMA5_CH12_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH12_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH12_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH13_IRQHandler
        PUBWEAK MAIN_EDMA5_CH13_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH13_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH13_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH14_IRQHandler
        PUBWEAK MAIN_EDMA5_CH14_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH14_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH14_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_EDMA5_CH15_IRQHandler
        PUBWEAK MAIN_EDMA5_CH15_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_EDMA5_CH15_IRQHandler
        LDR     R0, =MAIN_EDMA5_CH15_DriverIRQHandler
        BX      R0

        PUBWEAK MAIN_FREQME_IRQHandler
        PUBWEAK MAIN_FREQME_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
MAIN_FREQME_IRQHandler
        LDR     R0, =MAIN_FREQME_DriverIRQHandler
        BX      R0

        PUBWEAK HSP_STM_IRQHandler
        PUBWEAK Reserved95_IRQHandler
        PUBWEAK Reserved96_IRQHandler
        PUBWEAK Reserved97_IRQHandler
        PUBWEAK MAIN_XSPI0_IRQHandler
        PUBWEAK MAIN_XSPI1_IRQHandler
        PUBWEAK Reserved100_IRQHandler
        PUBWEAK Reserved101_IRQHandler
        PUBWEAK CGU_INT0_IRQHandler
        PUBWEAK CGU_INT1_IRQHandler
        PUBWEAK CGU_INT2_IRQHandler
        PUBWEAK CSSI_INT0_IRQHandler
        PUBWEAK CSSI_INT1_IRQHandler
        PUBWEAK CSSI_INT2_IRQHandler
        PUBWEAK Reserved108_IRQHandler
        PUBWEAK PMU_INT0_IRQHandler
        PUBWEAK PMU_INT1_IRQHandler
        PUBWEAK SYSCON_RESETCON_IRQHandler
        PUBWEAK SYSCON_FREQME_IRQHandler
        PUBWEAK Reserved113_IRQHandler
        PUBWEAK Reserved114_IRQHandler
        PUBWEAK Reserved115_IRQHandler
        PUBWEAK HSP_XBAR0_CH0_IRQHandler
        PUBWEAK HSP_XBAR0_CH1_IRQHandler
        PUBWEAK HSP_XBAR0_CH2_IRQHandler
        PUBWEAK HSP_XBAR0_CH3_IRQHandler
        PUBWEAK HSP_XBAR0_CH4_IRQHandler
        PUBWEAK HSP_XBAR0_CH5_IRQHandler
        PUBWEAK HSP_XBAR0_CH6_IRQHandler
        PUBWEAK HSP_XBAR0_CH7_IRQHandler
        PUBWEAK Reserved124_IRQHandler
        PUBWEAK Reserved125_IRQHandler
        PUBWEAK Reserved126_IRQHandler
        PUBWEAK Reserved127_IRQHandler
        PUBWEAK HSP_ADC0_IRQHandler
        PUBWEAK HSP_ADC1_IRQHandler
        PUBWEAK HSP_DAC_IRQHandler
        PUBWEAK HSP_LPIT0_IRQHandler
        PUBWEAK HSP_LPIT1_IRQHandler
        PUBWEAK HSP_EFLEXPWM0_CH0_IRQHandler
        PUBWEAK HSP_EFLEXPWM0_CH1_IRQHandler
        PUBWEAK HSP_EFLEXPWM0_CH2_IRQHandler
        PUBWEAK HSP_EFLEXPWM0_CH3_IRQHandler
        PUBWEAK HSP_EFLEXPWM0_ERROR_IRQHandler
        PUBWEAK HSP_EFLEXPWM1_CH0_IRQHandler
        PUBWEAK HSP_EFLEXPWM1_CH1_IRQHandler
        PUBWEAK HSP_EFLEXPWM1_CH2_IRQHandler
        PUBWEAK HSP_EFLEXPWM1_CH3_IRQHandler
        PUBWEAK HSP_EFLEXPWM1_ERROR_IRQHandler
        PUBWEAK HSP_EFLEXPWM2_CH0_IRQHandler
        PUBWEAK HSP_EFLEXPWM2_CH1_IRQHandler
        PUBWEAK HSP_EFLEXPWM2_CH2_IRQHandler
        PUBWEAK HSP_EFLEXPWM2_CH3_IRQHandler
        PUBWEAK HSP_EFLEXPWM2_ERROR_IRQHandler
        PUBWEAK HSP_EFLEXPWM3_CH0_IRQHandler
        PUBWEAK HSP_EFLEXPWM3_CH1_IRQHandler
        PUBWEAK HSP_EFLEXPWM3_CH2_IRQHandler
        PUBWEAK HSP_EFLEXPWM3_CH3_IRQHandler
        PUBWEAK HSP_EFLEXPWM3_ERROR_IRQHandler
        PUBWEAK HSP_QTPM0_CH0_IRQHandler
        PUBWEAK HSP_QTPM0_CH1_IRQHandler
        PUBWEAK HSP_QTPM0_CH2_IRQHandler
        PUBWEAK HSP_QTPM0_CH3_IRQHandler
        PUBWEAK Reserved157_IRQHandler
        PUBWEAK Reserved158_IRQHandler
        PUBWEAK Reserved159_IRQHandler
        PUBWEAK Reserved160_IRQHandler
        PUBWEAK Reserved161_IRQHandler
        PUBWEAK Reserved162_IRQHandler
        PUBWEAK Reserved163_IRQHandler
        PUBWEAK Reserved164_IRQHandler
        PUBWEAK HSP_QTMR0_IRQHandler
        PUBWEAK HSP_QTMR1_IRQHandler
        PUBWEAK HSP_QTMR2_IRQHandler
        PUBWEAK HSP_QTMR3_IRQHandler
        PUBWEAK HSP_EQDC0_IRQHandler
        PUBWEAK HSP_EQDC1_IRQHandler
        PUBWEAK HSP_EQDC2_IRQHandler
        PUBWEAK HSP_EQDC3_IRQHandler
        PUBWEAK HSP_SINC0_CH0_IRQHandler
        PUBWEAK HSP_SINC0_CH1_IRQHandler
        PUBWEAK HSP_SINC0_CH2_IRQHandler
        PUBWEAK HSP_SINC0_CH3_IRQHandler
        PUBWEAK HSP_SINC1_CH0_IRQHandler
        PUBWEAK HSP_SINC1_CH1_IRQHandler
        PUBWEAK HSP_SINC1_CH2_IRQHandler
        PUBWEAK HSP_SINC1_CH3_IRQHandler
        PUBWEAK HSP_FLEXCAN0_IRQHandler
        PUBWEAK HSP_FLEXCAN0_ERROR_IRQHandler
        PUBWEAK HSP_FLEXCAN1_IRQHandler
        PUBWEAK HSP_FLEXCAN1_ERROR_IRQHandler
        PUBWEAK HSP_FLEXCAN2_IRQHandler
        PUBWEAK HSP_FLEXCAN2_ERROR_IRQHandler
        PUBWEAK HSP_FLEXIO0_IRQHandler
        PUBWEAK HSP_FLEXIO1_IRQHandler
        PUBWEAK HSP_FLEXIO2_IRQHandler
        PUBWEAK HSP_I3C_IRQHandler
        PUBWEAK HSP_LPI2C0_IRQHandler
        PUBWEAK HSP_LPI2C1_IRQHandler
        PUBWEAK Reserved193_IRQHandler
        PUBWEAK Reserved194_IRQHandler
        PUBWEAK HSP_LPSPI0_IRQHandler
        PUBWEAK HSP_LPSPI1_IRQHandler
        PUBWEAK HSP_LPSPI2_IRQHandler
        PUBWEAK HSP_LPSPI3_IRQHandler
        PUBWEAK HSP_LPSPI4_IRQHandler
        PUBWEAK LPUART0_IRQHandler
        PUBWEAK HSP_LPUART1_IRQHandler
        PUBWEAK HSP_LPUART2_IRQHandler
        PUBWEAK HSP_LPUART3_IRQHandler
        PUBWEAK HSP_LPUART4_IRQHandler
        PUBWEAK HSP_LPUART5_IRQHandler
        PUBWEAK HSP_RGPIO0_CH0_IRQHandler
        PUBWEAK HSP_RGPIO0_CH1_IRQHandler
        PUBWEAK HSP_RGPIO1_CH0_IRQHandler
        PUBWEAK HSP_RGPIO1_CH1_IRQHandler
        PUBWEAK HSP_RGPIO2_CH0_IRQHandler
        PUBWEAK HSP_RGPIO2_CH1_IRQHandler
        PUBWEAK HSP_RGPIO3_CH0_IRQHandler
        PUBWEAK HSP_RGPIO3_CH1_IRQHandler
        PUBWEAK HSP_RGPIO4_CH0_IRQHandler
        PUBWEAK HSP_RGPIO4_CH1_IRQHandler
        PUBWEAK Reserved216_IRQHandler
        PUBWEAK Reserved217_IRQHandler
        PUBWEAK Reserved218_IRQHandler
        PUBWEAK Reserved219_IRQHandler
        PUBWEAK Reserved220_IRQHandler
        PUBWEAK WAKE_TRDC_IRQHandler
        PUBWEAK WAKE_XBAR_CH0_IRQHandler
        PUBWEAK WAKE_XBAR_CH1_IRQHandler
        PUBWEAK WAKE_EDMA3_CH0_IRQHandler
        PUBWEAK WAKE_EDMA3_CH0_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
WAKE_EDMA3_CH0_IRQHandler
        LDR     R0, =WAKE_EDMA3_CH0_DriverIRQHandler
        BX      R0

        PUBWEAK WAKE_EDMA3_CH1_IRQHandler
        PUBWEAK WAKE_EDMA3_CH1_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
WAKE_EDMA3_CH1_IRQHandler
        LDR     R0, =WAKE_EDMA3_CH1_DriverIRQHandler
        BX      R0

        PUBWEAK WAKE_EDMA3_CH2_IRQHandler
        PUBWEAK WAKE_EDMA3_CH2_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
WAKE_EDMA3_CH2_IRQHandler
        LDR     R0, =WAKE_EDMA3_CH2_DriverIRQHandler
        BX      R0

        PUBWEAK WAKE_EDMA3_CH3_IRQHandler
        PUBWEAK WAKE_EDMA3_CH3_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
WAKE_EDMA3_CH3_IRQHandler
        LDR     R0, =WAKE_EDMA3_CH3_DriverIRQHandler
        BX      R0

        PUBWEAK WAKE_EDMA3_CH4_IRQHandler
        PUBWEAK WAKE_EDMA3_CH4_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
WAKE_EDMA3_CH4_IRQHandler
        LDR     R0, =WAKE_EDMA3_CH4_DriverIRQHandler
        BX      R0

        PUBWEAK WAKE_EDMA3_CH5_IRQHandler
        PUBWEAK WAKE_EDMA3_CH5_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
WAKE_EDMA3_CH5_IRQHandler
        LDR     R0, =WAKE_EDMA3_CH5_DriverIRQHandler
        BX      R0

        PUBWEAK WAKE_EDMA3_CH6_IRQHandler
        PUBWEAK WAKE_EDMA3_CH6_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
WAKE_EDMA3_CH6_IRQHandler
        LDR     R0, =WAKE_EDMA3_CH6_DriverIRQHandler
        BX      R0

        PUBWEAK WAKE_EDMA3_CH7_IRQHandler
        PUBWEAK WAKE_EDMA3_CH7_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
WAKE_EDMA3_CH7_IRQHandler
        LDR     R0, =WAKE_EDMA3_CH7_DriverIRQHandler
        BX      R0

        PUBWEAK WAKE_ACMP0_IRQHandler
        PUBWEAK WAKE_ACMP1_IRQHandler
        PUBWEAK WAKE_ACMP2_IRQHandler
        PUBWEAK WAKE_ACMP3_IRQHandler
        PUBWEAK WAKE_EWM_IRQHandler
        PUBWEAK WAKE_FREQME_IRQHandler
        PUBWEAK WAKE_LPTMR0_IRQHandler
        PUBWEAK WAKE_LPTMR1_IRQHandler
        PUBWEAK WAKE_QTPM_CH0_IRQHandler
        PUBWEAK WAKE_QTPM_CH1_IRQHandler
        PUBWEAK WAKE_QTPM_CH2_IRQHandler
        PUBWEAK WAKE_QTPM_CH3_IRQHandler
        PUBWEAK WAKE_SWT0_IRQHandler
        PUBWEAK WAKE_SWT1_IRQHandler
        PUBWEAK Reserved246_IRQHandler
        PUBWEAK Reserved247_IRQHandler
        PUBWEAK Reserved248_IRQHandler
        PUBWEAK Reserved249_IRQHandler
        PUBWEAK WAKE_I3C_IRQHandler
        PUBWEAK WAKE_LPI2C0_IRQHandler
        PUBWEAK WAKE_LPI2C1_IRQHandler
        PUBWEAK WAKE_LPSPI_IRQHandler
        PUBWEAK WAKE_LPUART0_IRQHandler
        PUBWEAK WAKE_LPUART1_IRQHandler
        PUBWEAK WAKE_RGPIO_CH0_IRQHandler
        PUBWEAK WAKE_RGPIO_CH1_IRQHandler
        PUBWEAK WAKE_MICFIL_FIFO_IRQHandler
        PUBWEAK WAKE_MICFIL_ERROR_IRQHandler
        PUBWEAK WAKE_MICFIL_HWVAD_ACT_IRQHandler
        PUBWEAK WAKE_MICFIL_HWVAD_EXC_IRQHandler
        PUBWEAK Reserved262_IRQHandler
        PUBWEAK BBSM_INT0_IRQHandler
        PUBWEAK BBSM_INT1_IRQHandler
        PUBWEAK VBAT_TDET_IRQHandler
        PUBWEAK VBAT_LPTMR_IRQHandler
        PUBWEAK VBAT_RTC_IRQHandler
        PUBWEAK VBAT_RGPIO_CH0_IRQHandler
        PUBWEAK VBAT_RGPIO_CH1_IRQHandler
        PUBWEAK VBATCON_IRQHandler
        PUBWEAK AUDIO_TRDC_IRQHandler
        PUBWEAK AUDIO_SAI0_IRQHandler
        PUBWEAK AUDIO_SAI1_IRQHandler
        PUBWEAK AUDIO_SAI2_IRQHandler
        PUBWEAK Reserved275_IRQHandler
        PUBWEAK Reserved276_IRQHandler
        PUBWEAK Reserved277_IRQHandler
        PUBWEAK AUDIO_MICFIL_FIFO_IRQHandler
        PUBWEAK AUDIO_MICFIL_ERROR_IRQHandler
        PUBWEAK Reserved280_IRQHandler
        PUBWEAK Reserved281_IRQHandler
        PUBWEAK Reserved282_IRQHandler
        PUBWEAK Reserved283_IRQHandler
        PUBWEAK Reserved284_IRQHandler
        PUBWEAK Reserved285_IRQHandler
        PUBWEAK AUDIO_SPDIF_IRQHandler
        PUBWEAK AUDIO_EDMA3_CH0_IRQHandler
        PUBWEAK AUDIO_EDMA3_CH0_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
AUDIO_EDMA3_CH0_IRQHandler
        LDR     R0, =AUDIO_EDMA3_CH0_DriverIRQHandler
        BX      R0

        PUBWEAK AUDIO_EDMA3_CH1_IRQHandler
        PUBWEAK AUDIO_EDMA3_CH1_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
AUDIO_EDMA3_CH1_IRQHandler
        LDR     R0, =AUDIO_EDMA3_CH1_DriverIRQHandler
        BX      R0

        PUBWEAK AUDIO_EDMA3_CH2_IRQHandler
        PUBWEAK AUDIO_EDMA3_CH2_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
AUDIO_EDMA3_CH2_IRQHandler
        LDR     R0, =AUDIO_EDMA3_CH2_DriverIRQHandler
        BX      R0

        PUBWEAK AUDIO_EDMA3_CH3_IRQHandler
        PUBWEAK AUDIO_EDMA3_CH3_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
AUDIO_EDMA3_CH3_IRQHandler
        LDR     R0, =AUDIO_EDMA3_CH3_DriverIRQHandler
        BX      R0

        PUBWEAK AUDIO_EDMA3_CH4_IRQHandler
        PUBWEAK AUDIO_EDMA3_CH4_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
AUDIO_EDMA3_CH4_IRQHandler
        LDR     R0, =AUDIO_EDMA3_CH4_DriverIRQHandler
        BX      R0

        PUBWEAK AUDIO_EDMA3_CH5_IRQHandler
        PUBWEAK AUDIO_EDMA3_CH5_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
AUDIO_EDMA3_CH5_IRQHandler
        LDR     R0, =AUDIO_EDMA3_CH5_DriverIRQHandler
        BX      R0

        PUBWEAK AUDIO_EDMA3_CH6_IRQHandler
        PUBWEAK AUDIO_EDMA3_CH6_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
AUDIO_EDMA3_CH6_IRQHandler
        LDR     R0, =AUDIO_EDMA3_CH6_DriverIRQHandler
        BX      R0

        PUBWEAK AUDIO_EDMA3_CH7_IRQHandler
        PUBWEAK AUDIO_EDMA3_CH7_DriverIRQHandler
        SECTION .text:CODE:REORDER:NOROOT(2)
AUDIO_EDMA3_CH7_IRQHandler
        LDR     R0, =AUDIO_EDMA3_CH7_DriverIRQHandler
        BX      R0

        PUBWEAK Reserved295_IRQHandler
        PUBWEAK Reserved296_IRQHandler
        PUBWEAK Reserved297_IRQHandler
        PUBWEAK Reserved298_IRQHandler
        PUBWEAK Reserved299_IRQHandler
        PUBWEAK Reserved300_IRQHandler
        PUBWEAK Reserved301_IRQHandler
        PUBWEAK Reserved302_IRQHandler
        PUBWEAK Reserved303_IRQHandler
        PUBWEAK AUDIO_ASRC_IRQHandler
        PUBWEAK AUDIO_FREQME_IRQHandler
        PUBWEAK Reserved306_IRQHandler
        PUBWEAK Reserved307_IRQHandler
        PUBWEAK Reserved308_IRQHandler
        PUBWEAK Reserved309_IRQHandler
        PUBWEAK Reserved310_IRQHandler
        PUBWEAK COMM_TRDC_IRQHandler
        PUBWEAK COMM_ENET_QOS_IRQHandler
        PUBWEAK COMM_ENET_QOS_TX_IRQHandler
        PUBWEAK COMM_ENET_QOS_RX_IRQHandler
        PUBWEAK COMM_ENET_TX_IRQHandler
        PUBWEAK COMM_ENET_RX_IRQHandler
        PUBWEAK COMM_ENET_OTHER_IRQHandler
        PUBWEAK COMM_ENET_1588_IRQHandler
        PUBWEAK COMM_FlexSPI_IRQHandler
        PUBWEAK COMM_USB0_IRQHandler
        PUBWEAK COMM_USBPHY_IRQHandler
        PUBWEAK COMM_USB1_IRQHandler
        PUBWEAK COMM_USDHC0_IRQHandler
        PUBWEAK COMM_USDHC1_IRQHandler
        PUBWEAK Reserved325_IRQHandler
        PUBWEAK XENO_PHY0_IRQHandler
        PUBWEAK Reserved327_IRQHandler
        PUBWEAK XENO_PHY1_IRQHandler
        PUBWEAK Reserved329_IRQHandler
        PUBWEAK COMM_FREQME_IRQHandler
        PUBWEAK MEDIA_TRDC_IRQHandler
        PUBWEAK XHB500_INT1_IRQHandler
        PUBWEAK MEDIA_DCIF_CH0_IRQHandler
        PUBWEAK MEDIA_DCIF_CH1_IRQHandler
        PUBWEAK MEDIA_DCIF_CH2_IRQHandler
        PUBWEAK MEDIA_DCIF_CH3_IRQHandler
        PUBWEAK MEDIA_DCIF_CH4_IRQHandler
        PUBWEAK MEDIA_DCIF_CH5_IRQHandler
        PUBWEAK MEDIA_DCIF_CH6_IRQHandler
        PUBWEAK MEDIA_DCIF_CH7_IRQHandler
        PUBWEAK MEDIA_DCIF_CH8_IRQHandler
        PUBWEAK CSI_IRQHandler
        PUBWEAK MEDIA_REFORMATTER_IRQHandler
        PUBWEAK MEDIA_ISI_IRQHandler
        PUBWEAK MEDIA_TINGPU_IRQHandler
        PUBWEAK MEDIA_JPEGDEC_IRQHandler
        PUBWEAK MIPI_CSI_IRQHandler
        PUBWEAK MIPI_DSI_IRQHandler
        PUBWEAK MEDIA_FREQME_IRQHandler
        PUBWEAK DefaultISR
        SECTION .text:CODE:REORDER:NOROOT(1)
CM85_CTI_IRQHandler
Reserved17_IRQHandler
Reserved18_IRQHandler
CM85_ECC_ERROR_IRQHandler
Reserved20_IRQHandler
Reserved21_IRQHandler
CMPT_MCM_IRQHandler
CMPT_TRDC_DriverIRQHandler
CMPT_NPU_IRQHandler
CMPT_SRAMCTL_0_DriverIRQHandler
CMPT_SRAMCTL_1_DriverIRQHandler
CMPT_SRAMCTL_2_DriverIRQHandler
Reserved28_IRQHandler
Reserved29_IRQHandler
Reserved30_IRQHandler
Reserved31_IRQHandler
CMPT_FREQME_DriverIRQHandler
Reserved33_IRQHandler
Reserved34_IRQHandler
Reserved35_IRQHandler
CMPT_LLC_DriverIRQHandler
Reserved37_IRQHandler
Reserved38_IRQHandler
Reserved39_IRQHandler
CMPT_DAP_IRQHandler
MAIN_TRDC_DriverIRQHandler
XHB500_INT0_IRQHandler
Reserved43_IRQHandler
MMU_IRQHandler
MAIN_EDMA3_CH0_DriverIRQHandler
MAIN_EDMA3_CH1_DriverIRQHandler
MAIN_EDMA3_CH2_DriverIRQHandler
MAIN_EDMA3_CH3_DriverIRQHandler
MAIN_EDMA3_CH4_DriverIRQHandler
MAIN_EDMA3_CH5_DriverIRQHandler
MAIN_EDMA3_CH6_DriverIRQHandler
MAIN_EDMA3_CH7_DriverIRQHandler
MAIN_EDMA3_CH8_DriverIRQHandler
MAIN_EDMA3_CH9_DriverIRQHandler
MAIN_EDMA3_CH10_DriverIRQHandler
MAIN_EDMA3_CH11_DriverIRQHandler
MAIN_EDMA3_CH12_DriverIRQHandler
MAIN_EDMA3_CH13_DriverIRQHandler
MAIN_EDMA3_CH14_DriverIRQHandler
MAIN_EDMA3_CH15_DriverIRQHandler
MAIN_EDMA3_CH16_DriverIRQHandler
MAIN_EDMA3_CH17_DriverIRQHandler
MAIN_EDMA3_CH18_DriverIRQHandler
MAIN_EDMA3_CH19_DriverIRQHandler
MAIN_EDMA3_CH20_DriverIRQHandler
MAIN_EDMA3_CH21_DriverIRQHandler
MAIN_EDMA3_CH22_DriverIRQHandler
MAIN_EDMA3_CH23_DriverIRQHandler
MAIN_EDMA3_CH24_DriverIRQHandler
MAIN_EDMA3_CH25_DriverIRQHandler
MAIN_EDMA3_CH26_DriverIRQHandler
MAIN_EDMA3_CH27_DriverIRQHandler
MAIN_EDMA3_CH28_DriverIRQHandler
MAIN_EDMA3_CH29_DriverIRQHandler
MAIN_EDMA3_CH30_DriverIRQHandler
MAIN_EDMA3_CH31_DriverIRQHandler
MAIN_EDMA5_CH0_DriverIRQHandler
MAIN_EDMA5_CH1_DriverIRQHandler
MAIN_EDMA5_CH2_DriverIRQHandler
MAIN_EDMA5_CH3_DriverIRQHandler
MAIN_EDMA5_CH4_DriverIRQHandler
MAIN_EDMA5_CH5_DriverIRQHandler
MAIN_EDMA5_CH6_DriverIRQHandler
MAIN_EDMA5_CH7_DriverIRQHandler
MAIN_EDMA5_CH8_DriverIRQHandler
MAIN_EDMA5_CH9_DriverIRQHandler
MAIN_EDMA5_CH10_DriverIRQHandler
MAIN_EDMA5_CH11_DriverIRQHandler
MAIN_EDMA5_CH12_DriverIRQHandler
MAIN_EDMA5_CH13_DriverIRQHandler
MAIN_EDMA5_CH14_DriverIRQHandler
MAIN_EDMA5_CH15_DriverIRQHandler
MAIN_FREQME_DriverIRQHandler
HSP_STM_IRQHandler
Reserved95_IRQHandler
Reserved96_IRQHandler
Reserved97_IRQHandler
MAIN_XSPI0_IRQHandler
MAIN_XSPI1_IRQHandler
Reserved100_IRQHandler
Reserved101_IRQHandler
CGU_INT0_IRQHandler
CGU_INT1_IRQHandler
CGU_INT2_IRQHandler
CSSI_INT0_IRQHandler
CSSI_INT1_IRQHandler
CSSI_INT2_IRQHandler
Reserved108_IRQHandler
PMU_INT0_IRQHandler
PMU_INT1_IRQHandler
SYSCON_RESETCON_IRQHandler
SYSCON_FREQME_IRQHandler
Reserved113_IRQHandler
Reserved114_IRQHandler
Reserved115_IRQHandler
HSP_XBAR0_CH0_IRQHandler
HSP_XBAR0_CH1_IRQHandler
HSP_XBAR0_CH2_IRQHandler
HSP_XBAR0_CH3_IRQHandler
HSP_XBAR0_CH4_IRQHandler
HSP_XBAR0_CH5_IRQHandler
HSP_XBAR0_CH6_IRQHandler
HSP_XBAR0_CH7_IRQHandler
Reserved124_IRQHandler
Reserved125_IRQHandler
Reserved126_IRQHandler
Reserved127_IRQHandler
HSP_ADC0_IRQHandler
HSP_ADC1_IRQHandler
HSP_DAC_IRQHandler
HSP_LPIT0_IRQHandler
HSP_LPIT1_IRQHandler
HSP_EFLEXPWM0_CH0_IRQHandler
HSP_EFLEXPWM0_CH1_IRQHandler
HSP_EFLEXPWM0_CH2_IRQHandler
HSP_EFLEXPWM0_CH3_IRQHandler
HSP_EFLEXPWM0_ERROR_IRQHandler
HSP_EFLEXPWM1_CH0_IRQHandler
HSP_EFLEXPWM1_CH1_IRQHandler
HSP_EFLEXPWM1_CH2_IRQHandler
HSP_EFLEXPWM1_CH3_IRQHandler
HSP_EFLEXPWM1_ERROR_IRQHandler
HSP_EFLEXPWM2_CH0_IRQHandler
HSP_EFLEXPWM2_CH1_IRQHandler
HSP_EFLEXPWM2_CH2_IRQHandler
HSP_EFLEXPWM2_CH3_IRQHandler
HSP_EFLEXPWM2_ERROR_IRQHandler
HSP_EFLEXPWM3_CH0_IRQHandler
HSP_EFLEXPWM3_CH1_IRQHandler
HSP_EFLEXPWM3_CH2_IRQHandler
HSP_EFLEXPWM3_CH3_IRQHandler
HSP_EFLEXPWM3_ERROR_IRQHandler
HSP_QTPM0_CH0_IRQHandler
HSP_QTPM0_CH1_IRQHandler
HSP_QTPM0_CH2_IRQHandler
HSP_QTPM0_CH3_IRQHandler
Reserved157_IRQHandler
Reserved158_IRQHandler
Reserved159_IRQHandler
Reserved160_IRQHandler
Reserved161_IRQHandler
Reserved162_IRQHandler
Reserved163_IRQHandler
Reserved164_IRQHandler
HSP_QTMR0_IRQHandler
HSP_QTMR1_IRQHandler
HSP_QTMR2_IRQHandler
HSP_QTMR3_IRQHandler
HSP_EQDC0_IRQHandler
HSP_EQDC1_IRQHandler
HSP_EQDC2_IRQHandler
HSP_EQDC3_IRQHandler
HSP_SINC0_CH0_IRQHandler
HSP_SINC0_CH1_IRQHandler
HSP_SINC0_CH2_IRQHandler
HSP_SINC0_CH3_IRQHandler
HSP_SINC1_CH0_IRQHandler
HSP_SINC1_CH1_IRQHandler
HSP_SINC1_CH2_IRQHandler
HSP_SINC1_CH3_IRQHandler
HSP_FLEXCAN0_IRQHandler
HSP_FLEXCAN0_ERROR_IRQHandler
HSP_FLEXCAN1_IRQHandler
HSP_FLEXCAN1_ERROR_IRQHandler
HSP_FLEXCAN2_IRQHandler
HSP_FLEXCAN2_ERROR_IRQHandler
HSP_FLEXIO0_IRQHandler
HSP_FLEXIO1_IRQHandler
HSP_FLEXIO2_IRQHandler
HSP_I3C_IRQHandler
HSP_LPI2C0_IRQHandler
HSP_LPI2C1_IRQHandler
Reserved193_IRQHandler
Reserved194_IRQHandler
HSP_LPSPI0_IRQHandler
HSP_LPSPI1_IRQHandler
HSP_LPSPI2_IRQHandler
HSP_LPSPI3_IRQHandler
HSP_LPSPI4_IRQHandler
LPUART0_IRQHandler
HSP_LPUART1_IRQHandler
HSP_LPUART2_IRQHandler
HSP_LPUART3_IRQHandler
HSP_LPUART4_IRQHandler
HSP_LPUART5_IRQHandler
HSP_RGPIO0_CH0_IRQHandler
HSP_RGPIO0_CH1_IRQHandler
HSP_RGPIO1_CH0_IRQHandler
HSP_RGPIO1_CH1_IRQHandler
HSP_RGPIO2_CH0_IRQHandler
HSP_RGPIO2_CH1_IRQHandler
HSP_RGPIO3_CH0_IRQHandler
HSP_RGPIO3_CH1_IRQHandler
HSP_RGPIO4_CH0_IRQHandler
HSP_RGPIO4_CH1_IRQHandler
Reserved216_IRQHandler
Reserved217_IRQHandler
Reserved218_IRQHandler
Reserved219_IRQHandler
Reserved220_IRQHandler
WAKE_TRDC_IRQHandler
WAKE_XBAR_CH0_IRQHandler
WAKE_XBAR_CH1_IRQHandler
WAKE_EDMA3_CH0_DriverIRQHandler
WAKE_EDMA3_CH1_DriverIRQHandler
WAKE_EDMA3_CH2_DriverIRQHandler
WAKE_EDMA3_CH3_DriverIRQHandler
WAKE_EDMA3_CH4_DriverIRQHandler
WAKE_EDMA3_CH5_DriverIRQHandler
WAKE_EDMA3_CH6_DriverIRQHandler
WAKE_EDMA3_CH7_DriverIRQHandler
WAKE_ACMP0_IRQHandler
WAKE_ACMP1_IRQHandler
WAKE_ACMP2_IRQHandler
WAKE_ACMP3_IRQHandler
WAKE_EWM_IRQHandler
WAKE_FREQME_IRQHandler
WAKE_LPTMR0_IRQHandler
WAKE_LPTMR1_IRQHandler
WAKE_QTPM_CH0_IRQHandler
WAKE_QTPM_CH1_IRQHandler
WAKE_QTPM_CH2_IRQHandler
WAKE_QTPM_CH3_IRQHandler
WAKE_SWT0_IRQHandler
WAKE_SWT1_IRQHandler
Reserved246_IRQHandler
Reserved247_IRQHandler
Reserved248_IRQHandler
Reserved249_IRQHandler
WAKE_I3C_IRQHandler
WAKE_LPI2C0_IRQHandler
WAKE_LPI2C1_IRQHandler
WAKE_LPSPI_IRQHandler
WAKE_LPUART0_IRQHandler
WAKE_LPUART1_IRQHandler
WAKE_RGPIO_CH0_IRQHandler
WAKE_RGPIO_CH1_IRQHandler
WAKE_MICFIL_FIFO_IRQHandler
WAKE_MICFIL_ERROR_IRQHandler
WAKE_MICFIL_HWVAD_ACT_IRQHandler
WAKE_MICFIL_HWVAD_EXC_IRQHandler
Reserved262_IRQHandler
BBSM_INT0_IRQHandler
BBSM_INT1_IRQHandler
VBAT_TDET_IRQHandler
VBAT_LPTMR_IRQHandler
VBAT_RTC_IRQHandler
VBAT_RGPIO_CH0_IRQHandler
VBAT_RGPIO_CH1_IRQHandler
VBATCON_IRQHandler
AUDIO_TRDC_IRQHandler
AUDIO_SAI0_IRQHandler
AUDIO_SAI1_IRQHandler
AUDIO_SAI2_IRQHandler
Reserved275_IRQHandler
Reserved276_IRQHandler
Reserved277_IRQHandler
AUDIO_MICFIL_FIFO_IRQHandler
AUDIO_MICFIL_ERROR_IRQHandler
Reserved280_IRQHandler
Reserved281_IRQHandler
Reserved282_IRQHandler
Reserved283_IRQHandler
Reserved284_IRQHandler
Reserved285_IRQHandler
AUDIO_SPDIF_IRQHandler
AUDIO_EDMA3_CH0_DriverIRQHandler
AUDIO_EDMA3_CH1_DriverIRQHandler
AUDIO_EDMA3_CH2_DriverIRQHandler
AUDIO_EDMA3_CH3_DriverIRQHandler
AUDIO_EDMA3_CH4_DriverIRQHandler
AUDIO_EDMA3_CH5_DriverIRQHandler
AUDIO_EDMA3_CH6_DriverIRQHandler
AUDIO_EDMA3_CH7_DriverIRQHandler
Reserved295_IRQHandler
Reserved296_IRQHandler
Reserved297_IRQHandler
Reserved298_IRQHandler
Reserved299_IRQHandler
Reserved300_IRQHandler
Reserved301_IRQHandler
Reserved302_IRQHandler
Reserved303_IRQHandler
AUDIO_ASRC_IRQHandler
AUDIO_FREQME_IRQHandler
Reserved306_IRQHandler
Reserved307_IRQHandler
Reserved308_IRQHandler
Reserved309_IRQHandler
Reserved310_IRQHandler
COMM_TRDC_IRQHandler
COMM_ENET_QOS_IRQHandler
COMM_ENET_QOS_TX_IRQHandler
COMM_ENET_QOS_RX_IRQHandler
COMM_ENET_TX_IRQHandler
COMM_ENET_RX_IRQHandler
COMM_ENET_OTHER_IRQHandler
COMM_ENET_1588_IRQHandler
COMM_FlexSPI_IRQHandler
COMM_USB0_IRQHandler
COMM_USBPHY_IRQHandler
COMM_USB1_IRQHandler
COMM_USDHC0_IRQHandler
COMM_USDHC1_IRQHandler
Reserved325_IRQHandler
XENO_PHY0_IRQHandler
Reserved327_IRQHandler
XENO_PHY1_IRQHandler
Reserved329_IRQHandler
COMM_FREQME_IRQHandler
MEDIA_TRDC_IRQHandler
XHB500_INT1_IRQHandler
MEDIA_DCIF_CH0_IRQHandler
MEDIA_DCIF_CH1_IRQHandler
MEDIA_DCIF_CH2_IRQHandler
MEDIA_DCIF_CH3_IRQHandler
MEDIA_DCIF_CH4_IRQHandler
MEDIA_DCIF_CH5_IRQHandler
MEDIA_DCIF_CH6_IRQHandler
MEDIA_DCIF_CH7_IRQHandler
MEDIA_DCIF_CH8_IRQHandler
CSI_IRQHandler
MEDIA_REFORMATTER_IRQHandler
MEDIA_ISI_IRQHandler
MEDIA_TINGPU_IRQHandler
MEDIA_JPEGDEC_IRQHandler
MIPI_CSI_IRQHandler
MIPI_DSI_IRQHandler
MEDIA_FREQME_IRQHandler
DefaultISR
        B DefaultISR

        END
