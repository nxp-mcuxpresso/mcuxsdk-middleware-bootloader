/*
 * Copyright 2021-2022, 2024-2025 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _FSL_CLOCK_H_
#define _FSL_CLOCK_H_

#include "fsl_common.h"

/*! @addtogroup clock */
/*! @{ */

/*! @file */

/*******************************************************************************
 * Configurations
 ******************************************************************************/

/*! @brief Configure whether driver controls clock
 *
 * When set to 0, peripheral drivers will enable clock in initialize function
 * and disable clock in de-initialize function. When set to 1, peripheral
 * driver will not control the clock, application could control the clock out of
 * the driver.
 *
 * @note All drivers share this feature switcher. If it is set to 1, application
 * should handle clock enable and disable for all drivers.
 */
#if !(defined(FSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL))
#define FSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL 0
#endif

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*! @name Driver version */
/*@{*/
/*! @brief CLOCK driver version. */
#define FSL_CLOCK_DRIVER_VERSION (MAKE_VERSION(2, 1, 0))

/* Definition for delay API in clock driver, users can redefine it to the real application. */
#ifndef SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY
#if __CORTEX_M == 7
#define SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY (800000000UL)
#else
#define SDK_DEVICE_MAXIMUM_CPU_CLOCK_FREQUENCY (240000000UL)
#endif
#endif

/*@}*/

/*!
 * @brief CCM registers offset.
 */
#define CCSR_OFFSET 0x0C
#define CBCDR_OFFSET 0x14
#define CBCMR_OFFSET 0x18
#define CSCMR1_OFFSET 0x1C
#define CSCMR2_OFFSET 0x20
#define CSCDR1_OFFSET 0x24
#define CDCDR_OFFSET 0x30
#define CSCDR2_OFFSET 0x38
#define CSCDR3_OFFSET 0x3C
#define CACRR_OFFSET 0x10
#define CS1CDR_OFFSET 0x28
#define CS2CDR_OFFSET 0x2C

/*!
 * @brief CCM Analog registers offset.
 */
#define ARM_PLL_OFFSET 0x00
#define PLL_SYS_OFFSET 0x30
#define PLL_USB1_OFFSET 0x10
#define PLL_AUDIO_OFFSET 0x70
#define PLL_VIDEO_OFFSET 0xA0
#define PLL_ENET_OFFSET 0xE0
#define PLL_USB2_OFFSET 0x20

#define CCM_TUPLE(reg, shift, mask, busyShift) \
    (int)((reg & 0xFFU) | ((shift) << 8U) | ((((mask) >> (shift)) & 0x1FFFU) << 13U) | ((busyShift) << 26U))
#define CCM_TUPLE_REG(base, tuple) (*((volatile uint32_t *)(((uint32_t)(base)) + ((tuple)&0xFFU))))
#define CCM_TUPLE_SHIFT(tuple) (((tuple) >> 8U) & 0x1FU)
#define CCM_TUPLE_MASK(tuple) ((uint32_t)((((tuple) >> 13U) & 0x1FFFU) << ((((tuple) >> 8U) & 0x1FU))))
#define CCM_TUPLE_BUSY_SHIFT(tuple) (((tuple) >> 26U) & 0x3FU)

#define CCM_BUSY_WAIT (0x20U)

/*!
 * @brief CCM ANALOG tuple macros to map corresponding registers and bit fields.
 */
#define CCM_ANALOG_TUPLE(reg, shift) (((reg & 0xFFFU) << 16U) | (shift))
#define CCM_ANALOG_TUPLE_SHIFT(tuple) (((uint32_t)tuple) & 0x1FU)
#define CCM_ANALOG_TUPLE_REG_OFF(base, tuple, off) \
    (*((volatile uint32_t *)((uint32_t)base + (((uint32_t)tuple >> 16U) & 0xFFFU) + off)))
#define CCM_ANALOG_TUPLE_REG(base, tuple) CCM_ANALOG_TUPLE_REG_OFF(base, tuple, 0U)

/*!
 * @brief SYS_PLL_FREQ frequency in Hz.
 */
#define PLL_SYS1_1G_FREQ (1000000000UL)
#define PLL_SYS2_528_MFI (22UL)
#define PLL_SYS2_528_FREQ (XTAL_FREQ * PLL_SYS2_528_MFI)
#define PLL_SYS3_480_MFI (20UL)
#define PLL_SYS3_480_FREQ (XTAL_FREQ * PLL_SYS3_480_MFI)
#define XTAL_FREQ (24000000UL)

/*! @brief Clock gate name array for LPADC. */
#define LPADC_CLOCKS                               \
    {                                              \
        kCLOCK_IpInvalid, kCLOCK_Adc1, kCLOCK_Adc2 \
    }

/*! @brief Clock gate name array for AOI. */
#define AOI_CLOCKS                                                           \
    {                                                                        \
        kCLOCK_IpInvalid, kCLOCK_Aoi1, kCLOCK_Aoi2, kCLOCK_Aoi3, kCLOCK_Aoi4 \
    }

/*! @brief Clock ip name array for ASRC. */
#define ASRC_CLOCKS \
    {               \
        kCLOCK_Asrc \
    }

/*! @brief Clock ip name array for CMP. */
#define CMP_CLOCKS                                                               \
    {                                                                            \
        kCLOCK_IpInvalid, kCLOCK_Acmp1, kCLOCK_Acmp2, kCLOCK_Acmp3, kCLOCK_Acmp4 \
    }

/*! @brief Clock ip name array for DAC. */
#define DAC_CLOCKS \
    {              \
        kCLOCK_Dac \
    }

/*! @brief Clock gate name array for DCDC. */
#define DCDC_CLOCKS \
    {               \
        kCLOCK_Dcdc \
    }

/*! @brief Clock ip name array for ECAT. */
#define ECAT_CLOCKS \
    {               \
        kCLOCK_ECAT \
    }

/*! @brief Clock gate name array for EDMA. */
#define EDMA_CLOCKS                                  \
    {                                                \
        kCLOCK_IpInvalid, kCLOCK_Edma1, kCLOCK_Edma2 \
    }

/*! @brief Clock ip name array for ENC. */
#define ENC_CLOCKS                                                           \
    {                                                                        \
        kCLOCK_IpInvalid, kCLOCK_Enc1, kCLOCK_Enc2, kCLOCK_Enc3, kCLOCK_Enc4 \
    }

/*! @brief Clock gate name array for EWM. */
#define EWM_CLOCKS  \
    {               \
        kCLOCK_Ewm0 \
    }

/*! @brief Clock ip name array for FLEXCAN. */
#define FLEXCAN_CLOCKS                                          \
    {                                                           \
        kCLOCK_IpInvalid, kCLOCK_Can1, kCLOCK_Can2, kCLOCK_Can3 \
    }

/*! @brief Clock ip name array for FLEXIO. */
#define FLEXIO_CLOCKS                                    \
    {                                                    \
        kCLOCK_IpInvalid, kCLOCK_Flexio1, kCLOCK_Flexio2 \
    }

/*! @brief Clock gate name array for FLEXSPI. */
#define XSPI_CLOCKS                    \
    {                                  \
        kCLKGATE_XSPI0, kCLKGATE_XSPI1 \
    }

/*! @brief Clock gate name array for FLEXSPI_SLV. */
#define FLEXSPI_SLV_CLOCKS \
    {                      \
        kCLOCK_Flexspi_Slv \
    }

/*! @brief Clock gate name array for GPC. */
#define GPC_CLOCKS \
    {              \
        kCLOCK_Gpc \
    }

/*! @brief Clock ip name array for GPIO. */
#define GPIO_CLOCKS                                                                                        \
    {                                                                                                      \
        kCLKGATE_HSP_GPIO0, kCLKGATE_HSP_GPIO1, kCLKGATE_HSP_GPIO2, kCLKGATE_HSP_GPIO3, kCLKGATE_HSP_GPIO4 \
    }

/*! @brief Clock ip name array for GPT. */
#define GPT_CLOCKS                                 \
    {                                              \
        kCLOCK_IpInvalid, kCLOCK_Gpt1, kCLOCK_Gpt2 \
    }

/*! @brief Clock ip name array for I3C. */
#define I3C_CLOCKS                                 \
    {                                              \
        kCLOCK_IpInvalid, kCLOCK_I3c1, kCLOCK_I3c2 \
    }

/*! @brief Clock ip name array for IEE. */
#define IEE_CLOCKS \
    {              \
        kCLOCK_Iee \
    }

/*! @brief Clock ip name array for KPP. */
#define KPP_CLOCKS \
    {              \
        kCLOCK_Kpp \
    }

/*! @brief Clock ip name array for LPI2C. */
#define LPI2C_CLOCKS                             \
    {                                            \
        kCLKGATE_HSP_LPI2C0, kCLKGATE_HSP_LPI2C1 \
    }

/*! @brief Clock ip name array for LPIT. */
#define LPIT_CLOCKS                            \
    {                                          \
        kCLKGATE_HSP_LPIT0, kCLKGATE_HSP_LPIT1 \
    }

/*! @brief Clock ip name array for LPSPI. */
#define LPSPI_CLOCKS                                                                                            \
    {                                                                                                           \
        kCLKGATE_HSP_LPSPI0, kCLKGATE_HSP_LPSPI1, kCLKGATE_HSP_LPSPI2, kCLKGATE_HSP_LPSPI3, kCLKGATE_HSP_LPSPI4 \
    }

/*! @brief Clock ip name array for LPTMR. */
#define LPTMR_CLOCKS                                                     \
    {                                                                    \
        kCLOCK_Root_Invalid, kCLOCK_Lptmr1, kCLOCK_Lptmr2, kCLOCK_Lptmr3 \
    }

/*! @brief Clock ip name array for LPUART. */
#define LPUART_CLOCKS                              \
    {                                              \
        kCLKGATE_HSP_LPUART0, kCLKGATE_HSP_LPUART1 \
    }

/*! @brief Clock ip name array for MIC. */
#define PDM_CLOCKS \
    {              \
        kCLOCK_Pdm \
    }

/*! @brief Clock gate name array for MU. */
#if (__CORTEX_M == 33)
#define MU_CLOCKS                \
    {                            \
        kCLOCK_Mu_A, kCLOCK_Mu_A \
    }
#else
#define MU_CLOCKS                \
    {                            \
        kCLOCK_Mu_B, kCLOCK_Mu_B \
    }
#endif

/*! @brief Clock ip name array for NETC. */
#define NETC_CLOCKS \
    {               \
        kCLOCK_Netc \
    }

/*! @brief Clock ip name array for OCOTP. */
#define OCOTP_CLOCKS \
    {                \
        kCLOCK_Ocotp \
    }

/*! @brief Clock ip name array for PWM. */
#define PWM_CLOCKS                                                                  \
    {                                                                               \
        { kCLOCK_IpInvalid, kCLOCK_IpInvalid, kCLOCK_IpInvalid, kCLOCK_IpInvalid }, \
            { kCLOCK_Pwm1, kCLOCK_Pwm1, kCLOCK_Pwm1, kCLOCK_Pwm1 },                 \
            { kCLOCK_Pwm2, kCLOCK_Pwm2, kCLOCK_Pwm2, kCLOCK_Pwm2 },                 \
            { kCLOCK_Pwm3, kCLOCK_Pwm3, kCLOCK_Pwm3, kCLOCK_Pwm3 },                 \
        {                                                                           \
            kCLOCK_Pwm4, kCLOCK_Pwm4, kCLOCK_Pwm4, kCLOCK_Pwm4                      \
        }                                                                           \
    }

/*! @brief Clock ip name array for SAI. */
#define SAI_CLOCKS                                                           \
    {                                                                        \
        kCLOCK_IpInvalid, kCLOCK_Sai1, kCLOCK_Sai2, kCLOCK_Sai3, kCLOCK_Sai4 \
    }

/*! @brief Clock gate name array for Sema. */
#define SEMA_CLOCKS                                  \
    {                                                \
        kCLOCK_IpInvalid, kCLOCK_Sema1, kCLOCK_Sema2 \
    }

/*! @brief Clock ip name array for SEMC. */
#define SEMC_CLOCKS \
    {               \
        kCLOCK_Semc \
    }

/*! @brief Clock ip name array for SERDES. */
#define SERDES_CLOCKS                                                    \
    {                                                                    \
        kCLOCK_IpInvalid, kCLOCK_Serdes1, kCLOCK_Serdes2, kCLOCK_Serdes3 \
    }

/*! @brief Clock ip name array for SINC. */
#define SINC_CLOCKS                                                \
    {                                                              \
        kCLOCK_IpInvalid, kCLOCK_Sinc1, kCLOCK_Sinc2, kCLOCK_Sinc3 \
    }

/*! @brief Clock ip name array for SPDIF. */
#define SPDIF_CLOCKS \
    {                \
        kCLOCK_Spdif \
    }

/*! @brief Clock gate name array for SRC. */
#define SRC_CLOCKS \
    {              \
        kCLOCK_Src \
    }

/*! @brief Clock ip name array for QTIMER. */
#define TMR_CLOCKS                                                                                        \
    {                                                                                                     \
        kCLOCK_IpInvalid, kCLOCK_Qtimer1, kCLOCK_Qtimer2, kCLOCK_Qtimer3, kCLOCK_Qtimer4, kCLOCK_Qtimer5, \
            kCLOCK_Qtimer6, kCLOCK_Qtimer7, kCLOCK_Qtimer8                                                \
    }

/*! @brief Clock ip name array for TPM. */
#define TPM_CLOCKS                                                                                     \
    {                                                                                                  \
        kCLOCK_IpInvalid, kCLOCK_Tpm1, kCLOCK_Tpm2, kCLOCK_Tpm3, kCLOCK_Tpm4, kCLOCK_Tpm5, kCLOCK_Tpm6 \
    }

/*! @brief Clock ip name array for USB. */
#define USB_CLOCKS                         \
    {                                      \
        KCLOCK_Root_USB0, KCLOCK_Root_USB1 \
    }

/*! @brief Clock ip name array for USDHC. */
#define USDHC_CLOCKS                     \
    {                                    \
        kCLKGATE_USDHC0, kCLKGATE_USDHC1 \
    }

/*! @brief Clock gate name array for WDOG. */
#define WDOG_CLOCKS                                                                            \
    {                                                                                          \
        kCLOCK_IpInvalid, kCLOCK_Wdog1, kCLOCK_Wdog2, kCLOCK_Wdog3, kCLOCK_Wdog4, kCLOCK_Wdog5 \
    }

/*! @brief Clock ip name array for XBAR. */
#define XBAR_CLOCKS                                                \
    {                                                              \
        kCLOCK_IpInvalid, kCLOCK_Xbar1, kCLOCK_Xbar2, kCLOCK_Xbar3 \
    }

#define FREQ_1MHz (1000000UL)
#define FREQ_1KHz (1000UL)

typedef enum _root_level
{
    kCLK_ROOT = 0,
    kCLK_GENERATED = 1,
} root_level_t;

typedef enum _ccm_root_domain
{

    kCCM_DOMAIN_AUDIO = 0,
    kCCM_DOMAIN_COMPT,
    kCCM_DOMAIN_COMMON,
    kCCM_DOMAIN_MAIN,
    kCCM_DOMAIN_MEDIA,
    KCCM_DOMAIN_CGU,
    kCCM_DOMAIN_WAKE
} ccm_root_domain_t;

#define NC_VAL (0U)

#define CLK_ROOT_LEVEL_BIT_SHIFT (11U)
#define CLK_ROOT_LEVEL_MASK (1U << CLK_ROOT_LEVEL_BIT_SHIFT)
#define CLK_DOMAIN_BIT_SHIFT (8U)
#define CLK_DOMAIN_MASK (0x7U << CLK_DOMAIN_BIT_SHIFT)
#define CLK_GROUP_OFFSET_MASK (0xFFU)

/*! @brief Construct a root clock identifier from a domain and index number. */
#define MAKE_ROOT_CLK(root_level, group) \
    (((root_level) << CLK_ROOT_LEVEL_BIT_SHIFT) + ((group) << CLK_DOMAIN_BIT_SHIFT))

#define CLK_ROOT_LEVEL(root_clk) (((root_clk)&CLK_ROOT_LEVEL_MASK) >> CLK_ROOT_LEVEL_BIT_SHIFT)
#define CLK_ROOT_DOMAIN(root_clk) (((root_clk)&CLK_DOMAIN_MASK) >> CLK_DOMAIN_BIT_SHIFT)
#define CLK_GROUP_OFFSET(root_clk) ((root_clk)&CLK_GROUP_OFFSET_MASK)

#define CLK_GATE_DOMAIN_OFFSET_SHIFT (0u)
#define CLK_GATE_DOMAIN_OFFSET_MASK (0xffu << CLK_GATE_DOMAIN_OFFSET_SHIFT)
#define CLK_GATE_DOMIAN_SHIFT (8u)
#define CLK_GATE_DOMIAN_MASK (0x7u << CLK_GATE_DOMIAN_SHIFT)
#define CLK_GATE_DOMAIN_OFFSET(clk_gate) (((clk_gate)&CLK_GATE_DOMAIN_OFFSET_MASK) >> CLK_GATE_DOMAIN_OFFSET_SHIFT)
#define CLK_GATE_DOMAIN(clk_gate) (((clk_gate)&CLK_GATE_DOMAIN_MASK) >> CLK_GATE_DOMAIN_SHIFT)
#define MAKE_CLK_GATE(clk_domain, clk_domain_offset) \
    (((clk_domain) << CLK_GATE_DOMIAN_SHIFT) + ((clk_domain_offset) << CLK_GATE_DOMAIN_OFFSET_SHIFT))

/*!
 * @brief Root clock index
 *
 */
typedef enum _clock_name
{
    /*Direct ROOT clock source*/
    kCLOCK_Root_SAI0_MCLK = MAKE_ROOT_CLK(kCLK_ROOT, KCCM_DOMAIN_CGU), // SAI0_MCLK
    kCLOCK_Root_SAI1_MCLK,
    kCLOCK_Root_SAI2_MCLK,
    kCLOCK_Root_MIPI_PHY_BITCLK,
    kCLOCK_Root_CLKIN,
    kCLOCK_Root_SXOSC_CLK,
    kCLOCK_Root_XOSC_32K,
    kCLOCK_Root_FRO_32K,
    kCLOCK_Root_LPOSC_1M,
    kCLOCK_Root_LPOSC_12M,
    kCLOCK_Root_COREPLL_OUT,
    kCLOCK_Root_MAINPLL_DIV4,
    kCLOCK_Root_MAINPLL_DIV5,
    kCLOCK_Root_MAINPLL_DIV8,
    kCLOCK_Root_MAINPLL_DIV10,
    kCLOCK_Root_MAINPLL_DIV20,
    kCLOCK_Root_MAINPLL_DIVOUT0,
    kCLOCK_Root_MAINPLL_DIVOUT1,
    kCLOCK_Root_MAINPLL_DIVOUT2,
    kCLOCK_Root_SYSPLL_DIV4,
    kCLOCK_Root_SYSPLL_DIV5,
    kCLOCK_Root_SYSPLL_DIV8,
    kCLOCK_Root_SYSPLL_DIV10,
    kCLOCK_Root_SYSPLL_DIV20,
    kCLOCK_Root_SYSPLL_DIVOUT0,
    kCLOCK_Root_SYSPLL_DIVOUT1,
    kCLOCK_Root_SYSPLL_DIVOUT2,
    kCLOCK_Root_AUDIOPLL_DIVOUT,
    kCLOCK_Root_VIDEOPLL_DIVOUT,
    kCLOCK_Root_PLL_USB,
    kCLOCK_Root_FRO_192M,
    kCLOCK_Root_FRO_96M,
    kCLOCK_Root_FRO_48M,
    kCLOCK_Root_FRO_24M,

    kCLOCK_SXOSC_ROOTCLK = MAKE_ROOT_CLK(kCLK_GENERATED, KCCM_DOMAIN_CGU), /*!< CLOCK Root SXOSC          */
    kCLOCK_BASE_CLK,
    kCLOCK_LOW_CLK,
    kCLOCK_MAINPLL_DIVX,
    kCLOCK_SYSPLL_DIVX,
    kCLOCK_PLL_PFDX,
    kCLOCK_MEDIA_PFDX,
    kCLOCK_MAINPFDX_ROOTCLK,
    kCLOCK_COMMPFDX_ROOTCLK,
    kCLOCK_MAINDIVX_ROOTCLK,
    kCLOCK_SAIMCLK_ROOTCLK,
    kCLOCK_SAIMCLK0_ROOTCLK,
    kCLOCK_SAIMCLK1_ROOTCLK,
    kCLOCK_SAIMCLK2_ROOTCLK,
    kCLOCK_LP12M_CORE_ROOTCLK,
    kCLOCK_LP1M_CORE_ROOTCLK,
    kCLOCK_ULP32K_ROOTCLK,
    kCLOCK_FRO192M_ROOTCLK,
    kCLOCK_FRO96M_ROOTCLK,
    kCLOCK_FRO48M_ROOTCLK,
    kCLOCK_FRO24M_ROOTCLK,
    kCLOCK_SYSPLLDIV4_ROOTCLK,
    kCLOCK_SYSPLLDIV5_ROOTCLK,
    kCLOCK_SYSPLLDIVX_ROOTCLK,
    kCLOCK_MAINPLLDIVX_ROOTCLK,
    kCLOCK_MAINPLLDIV8_ROOTCLK,
    kCLOCK_MAINPLLDIV10_ROOTCLK,
    kCLOCK_MAINPLLDIV20_ROOTCLK,
    kCLOCK_AUDIOPLL_ROOTCLK,
    kCLOCK_VEDIOPLL_ROOTCLK,
    kCLOCK_CPU_ROOTCLK,
    kCLOCK_NPU_ROOTCLK,
    kCLOCK_MEDIABUS_ROOTCLK,
    kCLOCK_AUDIOBUS_ROOTCLK,
    kCLOCK_COMMBUS_ROOTCLK,
    kCLOCK_WAKEBUS_ROOTCLK,
    kCLOCK_PERI_ROOTCLK0,
    kCLOCK_PERI_ROOTCLK1,
    kCLOCK_PERI_ROOTCLK2,
    kCLOCK_PERI_ROOTCLK3,
    kCLOCK_PERI_ROOTCLK4,
    kCLOCK_PERI_ROOTCLK5,
    kCLOCK_PERI_ROOTCLK6,
    kCLOCK_PERI_ROOTCLK7,
    kCLOCK_AUDIO_ROOTCLK,
    kCLOCK_VIDEO_ROOTCLK,
    kCLOCK_USB1_ROOTCLK,
    kCLOCK_ETH_ROOTCLK,
    kCLOCK_TEST_ROOTCLK,

    kCLOCK_MAIN_CLK = MAKE_ROOT_CLK(kCLK_GENERATED, kCCM_DOMAIN_MAIN), /*!< CLOCK Root main clock        */
    kCLOCK_MAIN_XSPI0_FCLK,
    kCLOCK_MAIN_XSPI1_FCLK,
    kCLOCK_MAIN_I3C0_FCLK,
    kCLOCK_MAIN_LPI2C0_FCLK,
    kCLOCK_MAIN_LPI2C1_FCLK,
    kCLOCK_MAIN_LPSPI0_FCLK,
    kCLOCK_MAIN_LPSPI1_FCLK,
    kCLOCK_MAIN_LPSPI2_FCLK,
    kCLOCK_MAIN_LPSPI3_FCLK,
    kCLOCK_MAIN_LPSPI4_FCLK,
    kCLOCK_MAIN_LPUART0_FCLK,
    kCLOCK_MAIN_LPUART1_FCLK,
    kCLOCK_MAIN_LPUART2_FCLK,
    kCLOCK_MAIN_LPUART3_FCLK,
    kCLOCK_MAIN_LPUART4_FCLK,
    kCLOCK_MAIN_LPUART5_FCLK,
    kCLOCK_MAIN_FLEXCAN0_FCLK,
    kCLOCK_MAIN_FLEXCAN1_FCLK,
    kCLOCK_MAIN_FLEXCAN2_FCLK,
    kCLOCK_MAIN_FLEXCAN_GFCLK,
    kCLOCK_MAIN_QTPM0_FCLK,
    kCLOCK_MAIN_LPIT0_FCLK,
    kCLOCK_MAIN_LPIT1_FCLK,
    kCLOCK_MAIN_ADC0_FCLK,
    kCLOCK_MAIN_ADC1_FCLK,
    kCLOCK_MAIN_SINC0_FCLK,
    kCLOCK_MAIN_SINC1_FCLK,
    kCLOCK_MAIN_FLEXIO0_FCLK,
    kCLOCK_MAIN_FLEXIO1_FCLK,
    kCLOCK_MAIN_FLEXIO2_FCLK,
    kCLCOK_MAIN_TPIU_CLCK,
    kCLOCK_MAIN_CSSI_REFCLK,
    kCLOCK_MAIN_OTP_CLK,
    kCLOCK_MAIN_CLKOUT,
    kCLOCK_MAIN_FRO192M,
    kCLOCK_MAIN_ULP32K,

    kCLOCK_CMPT_CLK = MAKE_ROOT_CLK(kCLK_GENERATED, kCCM_DOMAIN_COMPT),
    kCLOCK_CMPT_CPU_CLK,
    kCLOCK_CMPT_NPU_CLK,
    kCLOCK_CMPT_SYSTICK_CLK0,
    kCLOCK_CMPT_SYSTICK_CLK1,

    kCLOCK_MEDIA_CLK = MAKE_ROOT_CLK(kCLK_GENERATED, kCCM_DOMAIN_MEDIA),
    kCLOCK_MEDIA_MIPICSI_ESCCLK,
    kCLOCK_MEDIA_MIPICSI_CLK,
    kCLOCK_MEDIA_MIPICSI_MCLK,
    kCLOCK_MEDIA_MIPIDSI_ESCCLK,
    kCLOCK_MEDIA_MIPIDSI_REFCLK,
    kCLOCK_MEDIA_MIPIDSI_CLK,
    kCLOCK_MEDIA_REFORMAT_FCLK,
    kCLOCK_MEDIA_DCPIXEL_FCLK,
    kCLOCK_MEDIA_CSI_MCLKOUT,

    kCLOCK_AUDIO_CLK = MAKE_ROOT_CLK(kCLK_GENERATED, kCCM_DOMAIN_AUDIO),
    kCLOCK_AUDIO_DMIC0_APPCLK,
    kCLOCK_AUDIO_SAI0_MCLK0,
    kCLOCK_AUDIO_SAI0_MCLK1,
    kCLOCK_AUDIO_SAI1_MCLK0,
    kCLOCK_AUDIO_SAI1_MCLK1,
    kCLOCK_AUDIO_SAI2_MCLK0,
    kCLOCK_AUDIO_SAI2_MCLK1,
    kCLOCK_AUDIO_SPDIF_TXCLK,
    kCLOCK_AUDIO_SPDIF_CDRCLK,
    kCLOCK_AUDIO_ASRC_CLK,

    kCLOCK_COMM_CLK = MAKE_ROOT_CLK(kCLK_GENERATED, kCCM_DOMAIN_COMMON),
    kCLOCK_COMM_ULP32K,
    kCLOCK_COMM_USDHC0_FCLK,
    kCLOCK_COMM_USDHC1_FCLK,
    kCLOCK_COMM_XSPIR_ROOTCLK,
    kCLOCK_COMM_USB0_PHYCLK,
    kCLOCK_COMM_USB0_FRO48M,
    kCLOCK_COMM_USB1_FCLK,
    kCLOCK_COMM_USB0_WAKECLK,
    kCLOCK_COMM_ETH0_TRXCLK,
    kCLOCK_COMM_ETH0_TIMERCLK,
    kCLOCK_COMM_ETH1_TRXCLK,
    kCLOCK_COMM_ETH1_TIMERCLK,
    kCLOCK_COMM_ETH_REFCLK,
    kCLOCK_COMM_XENO0_LIWCLK,
    kCLOCK_COMM_XENO1_LIWCLK,
    kCLOCK_COMM_DLL_REFCLK,

    kCLOCK_WAKE_CLK = MAKE_ROOT_CLK(kCLK_GENERATED, kCCM_DOMAIN_WAKE),
    kCLOCK_WAKE_SXOSC,
    kCLOCK_WAKE_LP1M,
    kCLOCK_WAKE_LP12M,
    kCLOCK_WAKE_ULP32K,
    kCLOCK_WAKE_LPCLK,
    kCLOCK_WAKE_I30_FCLK,
    kCLOCK_WAKE_LPI2C0_FCLK,
    kCLOCK_WAKE_LPI2C1_FCLK,
    kCLOCK_WAKE_LPSPI0_FCLK,
    kCLOCK_WAKE_LPUART0_FCLK,
    kCLOCK_WAKE_LPUART1_FCLK,
    kCLOCK_WAKE_DMIC1_APPCLK,
    kCLOCK_WAKE_QTPM0_FCLK,
    kCLOCK_WAKE_LPTMR0_FCLK,
    kCLOCK_WAKE_LPTMR1_FCLK,
    kCLOCK_WAKE_LPTMR_1KHZ,
    kCLOCK_WAKE_SWT0_FCLK,
    kCLOCK_WAKE_SWT1_FCLK,
    kCLOCK_WAKE_EWM_FCLK,
    kCLOCK_WAKE_ACMP0_FCLK,
    kCLOCK_WAKE_ACMP1_FCLK,
    kCLOCK_WAKE_ACMP2_FCLK,
    kCLOCK_WAKE_ACMP3_FCLK,
    kCLOCK_WAKE_ACMP0_RRCLK,
    kCLOCK_WAKE_ACMP1_RRCLK,
    kCLOCK_WAKE_ACMP2_RRCLK,
    kCLOCK_WAKE_ACMP3_RRCLK,

    kCLOCK_Root_Invalid,
} clock_name_t;

typedef enum _clock_gate_name
{
    kCLKGATE_ROMCP = MAKE_CLK_GATE(kCCM_DOMAIN_COMPT, 0u),
    kCLKGATE_LLC = MAKE_CLK_GATE(kCCM_DOMAIN_COMPT, 14u),
    kCLKGATE_XSPIR = MAKE_CLK_GATE(kCCM_DOMAIN_COMMON, 0u),
    kCLKGATE_USDHC0 = MAKE_CLK_GATE(kCCM_DOMAIN_COMMON, 3u),
    kCLKGATE_USDHC1 = MAKE_CLK_GATE(kCCM_DOMAIN_COMMON, 4u),
    kCLKGATE_USB0 = MAKE_CLK_GATE(kCCM_DOMAIN_COMMON, 5u),
    kCLKGATE_XSPI0 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 4u),
    kCLKGATE_XSPI1 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 5u),
    kCLKGATE_EDMA0 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 6u),
    kCLKGATE_EDMA1 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 7u),
    kCLKGATE_HSP_CRC = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 10u),
    kCLKGATE_HSP_LPSPI0 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 23u),
    kCLKGATE_HSP_LPSPI1 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 24u),
    kCLKGATE_HSP_LPSPI2 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 25u),
    kCLKGATE_HSP_LPSPI3 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 26u),
    kCLKGATE_HSP_LPSPI4 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 27u),
    kCLKGATE_HSP_LPI2C0 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 28u),
    kCLKGATE_HSP_LPI2C1 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 29u),
    kCLKGATE_HSP_LPUART0 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 30u),
    kCLKGATE_HSP_LPUART1 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 31u),
    kCLKGATE_HSP_LPIT0 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 40u),
    kCLKGATE_HSP_LPIT1 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 41u),
    kCLKGATE_HSP_GPIO0 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 54u),
    kCLKGATE_HSP_GPIO1 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 55u),
    kCLKGATE_HSP_GPIO2 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 56u),
    kCLKGATE_HSP_GPIO3 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 57u),
    kCLKGATE_HSP_GPIO4 = MAKE_CLK_GATE(kCCM_DOMAIN_MAIN, 58u),
    kCLKGATE_SWT0 = MAKE_CLK_GATE(kCCM_DOMAIN_WAKE, 21u),
    kCLKGATE_SWT1 = MAKE_CLK_GATE(kCCM_DOMAIN_WAKE, 22u),
} clock_gate_t;
typedef clock_gate_t clock_ip_name_t;

/*! @brief Clock root configuration */
typedef struct _clock_config_t
{
    uint8_t clockOff; /*!< 0 - on, 1 - off */
    uint8_t mux;      /*!< See #clock_mux_source_t for details. */
    uint8_t div;      /*!< it's the actual divider */
    uint8_t sndDiv;   /*!< it's the second divider */
} clock_config_t;

typedef struct _clk_item_value
{
    clock_name_t clk;
    clock_name_t src[4];
} clk_item_t;

#define CLOCK_GetCoreSysClkFreq CLOCK_GetCpuClkFreq /*!< For compatible with other platforms without CCM. */

/*! @brief Clock gate control */
typedef enum _clock_enable_t
{
    kCLOCK_Off = 0U, /*!< CLock is off. */
    kCLOCK_On = 1U,  /*!< Clock is on. */
} clock_enable_t;

/*! @brief System clock mode */
typedef enum _clock_mode_t
{
    kCLOCK_ModeRun = 0U,  /*!< Remain in run mode. */
    kCLOCK_ModeWait = 1U, /*!< Transfer to wait mode. */
    kCLOCK_ModeStop = 2U, /*!< Transfer to stop mode. */
} clock_mode_t;

/*! @brief USB clock source definition. */
typedef enum _clock_usb_src
{
    kCLOCK_Usb480M = 0,                     /*!< Use 480M.      */
    kCLOCK_UsbSrcUnused = (int)0xFFFFFFFFU, /*!< Used when the function does not
                                            care the clock source. */
} clock_usb_src_t;

/*! @brief Source of the USB HS PHY. */
typedef enum _clock_usb_phy_src
{
    kCLOCK_Usbphy480M = 0, /*!< Use 480M.      */
} clock_usb_phy_src_t;

/*! @brief PLL clock source, bypass cloco source also */
enum _clock_pll_clk_src
{
    kCLOCK_PllClkSrc24M = 0U, /*!< Pll clock source 24M */
    kCLOCK_PllSrcClkPN = 1U,  /*!< Pll clock source CLK1_P and CLK1_N */
};

/*!
 * @brief PLL instance mask bit shift
 */
enum _pll_inst_mask_shift
{
    kPLL_MainPLL_Shift = 0U,
    kPLL_SysPLL_Shift = 1U,
    kPLL_CorePLL_Shift = 2U,
};

/*!
 * @brief PLL instance mask
 */
typedef enum _pll_inst_mask
{
    kPLL_MainPLL_Mask = 1 << kPLL_MainPLL_Shift,
    kPLL_SysPLL_Mask = 1 << kPLL_SysPLL_Shift,
    kPLL_CorePLL_Mask = 1 << kPLL_CorePLL_Shift,
} pll_inst_mask_t;

/*!
 * @brief PLL post divider enumeration.
 */
typedef enum _clock_pll_post_div
{
    kCLOCK_PllPostDiv2 = 0U, /*!< Divide by 2. */
    kCLOCK_PllPostDiv4 = 1U, /*!< Divide by 4. */
    kCLOCK_PllPostDiv8 = 2U, /*!< Divide by 8. */
    kCLOCK_PllPostDiv1 = 3U, /*!< Divide by 1. */
} clock_pll_post_div_t;

/*!
 * @brief PLL configuration for ARM.
 *
 * The output clock frequency is:
 *
 *  Fout=Fin*loopDivider /(2 * postDivider).
 *
 * Fin is always 24MHz.
 */
typedef struct _clock_arm_pll_config
{
    clock_pll_post_div_t postDivider; /*!< Post divider. */
    uint32_t loopDivider;             /*!< PLL loop divider. Valid range: 104-208. */
} clock_arm_pll_config_t;

/*! @brief PLL configuration for USB */
typedef struct _clock_usb_pll_config
{
    uint8_t loopDivider; /*!< PLL loop divider.
                              0 - Fout=Fref*20;
                              1 - Fout=Fref*22 */
    uint8_t src;         /*!< Pll clock source, reference _clock_pll_clk_src */

} clock_usb_pll_config_t;

/*! @brief Spread specturm configure Pll */
typedef struct _clock_pll_ss_config
{
    uint16_t stop; /*!< Spread spectrum stop value to get frequency change. */
    uint16_t step; /*!< Spread spectrum step value to get frequency change step. */
} clock_pll_ss_config_t;

/*! @brief PLL configure for Sys Pll2 */
typedef struct _clock_sys_pll2_config
{
    uint32_t mfd;              /*!< Denominator of spread spectrum */
    clock_pll_ss_config_t *ss; /*!< Spread spectrum parameter,
                                 it can be NULL, if ssEnable is set to false */
    bool ssEnable;             /*!< Enable spread spectrum flag */
} clock_sys_pll2_config_t;

/*! @brief PLL configure for Sys Pll1 */
typedef struct _clock_sys_pll1_config
{
    bool pllDiv2En;            /*!< Enable Sys Pll1 divide-by-2 clock or not. */
    bool pllDiv5En;            /*!< Enable Sys Pll1 divide-by-5 clock or not. */
    clock_pll_ss_config_t *ss; /*!< Spread spectrum parameter,
                                 it can be NULL, if ssEnable is set to false */
    bool ssEnable;             /*!< Enable spread spectrum flag */
} clock_sys_pll1_config_t;

/*! @brief PLL configuration for AUDIO */
typedef struct _clock_audio_pll_config
{
    uint8_t loopDivider;       /*!< PLL loop divider. Valid range for DIV_SELECT divider value: 27~54. */
    uint8_t postDivider;       /*!< Divider after the PLL, 0x0=divided by 1, 0x1=divided by 2, 0x2=divided by 4,
                                    0x3=divided by 8, 0x4=divided by 16, 0x5=divided by 32.*/
    uint32_t numerator;        /*!< 30 bit numerator of fractional loop divider.*/
    uint32_t denominator;      /*!< 30 bit denominator of fractional loop divider */
    clock_pll_ss_config_t *ss; /*!< Spread spectrum parameter,
                                 it can be NULL, if ssEnable is set to false */
    bool ssEnable;             /*!< Enable spread spectrum flag */
} clock_audio_pll_config_t;

/*! @brief Clock root configuration */
typedef struct _clock_root_config_t
{
    bool clockOff;
    uint8_t mux; /*!< See #clock_root_mux_source_t for details. */
    uint8_t div; /*!< it's the actual divider */
} clock_root_config_t;

/*! @brief PLL name */
typedef enum _clock_pll
{
    kCLOCK_PllArm,          /*!< ARM PLL. */
    kCLOCK_PllSys1,         /*!< SYS1 PLL, it has a dedicated frequency of 1GHz. */
    kCLOCK_PllSys2,         /*!< SYS2 PLL, it has a dedicated frequency of 528MHz. */
    kCLOCK_PllSys3,         /*!< SYS3 PLL, it has a dedicated frequency of 480MHz. */
    kCLOCK_PllAudio,        /*!< Audio PLL. */
    kCLOCK_PllInvalid = -1, /*!< Invalid value. */
} clock_pll_t;

#define PLL_PFD_COUNT 4

/*! @brief PLL PFD name */
typedef enum _clock_pfd
{
    kCLOCK_Pfd0 = 0U, /*!< PLL PFD0 */
    kCLOCK_Pfd1 = 1U, /*!< PLL PFD1 */
    kCLOCK_Pfd2 = 2U, /*!< PLL PFD2 */
    kCLOCK_Pfd3 = 3U, /*!< PLL PFD3 */
} clock_pfd_t;

/*!
 * @brief The enumeration of control mode.
 *
 */
typedef enum _clock_control_mode
{
    kCLOCK_SoftwareMode = 0U, /*!< Software control mode. */
    kCLOCK_GpcMode,           /*!< GPC control mode. */
} clock_control_mode_t;

/*!
 * @brief The enumeration of 24MHz crystal oscillator mode.
 */
typedef enum _clock_24MOsc_mode
{
    kCLOCK_24MOscHighGainMode = 0U, /*!< 24MHz crystal oscillator work as high gain mode. */
    kCLOCK_24MOscBypassMode = 1U,   /*!< 24MHz crystal oscillator work as bypass mode. */
    kCLOCK_24MOscLowPowerMode = 2U, /*!< 24MHz crystal oscillator work as low power mode. */
} clock_24MOsc_mode_t;

/*!
 * @brief The enumeration of 16MHz RC oscillator clock source.
 */
typedef enum _clock_16MOsc_source
{
    kCLOCK_16MOscSourceFrom16MOsc = 0U, /*!< Source from 16MHz RC oscialltor. */
    kCLOCK_16MOscSourceFrom24MOsc = 1U, /*!< Source from 24MHz crystal oscillator. */
} clock_16MOsc_source_t;

/*!
 * @brief The enumeration of 1MHz output clock behavior, including disabling 1MHz output,
 * enabling locked 1MHz clock output, and enabling free-running 1MHz clock output.
 */
typedef enum _clock_1MHzOut_behavior
{
    kCLOCK_1MHzOutDisable = 0U,               /*!< Disable 1MHz output clock. */
    kCLOCK_1MHzOutEnableLocked1Mhz = 1U,      /*!< Enable 1MHz output clock, and select locked 1MHz to output. */
    kCLOCK_1MHzOutEnableFreeRunning1Mhz = 2U, /*!< Enable 1MHZ output clock,
                                                   and select free-running 1MHz to output. */
} clock_1MHzOut_behavior_t;

/*!
 * @brief The clock dependence level.
 */
typedef enum _clock_level
{
    kCLOCK_Level0 = 0x0UL, /*!< Not needed in any mode. */
    kCLOCK_Level1 = 0x1UL, /*!< Needed in RUN mode. */
    kCLOCK_Level2 = 0x2UL, /*!< Needed in RUN and WAIT mode. */
    kCLOCK_Level3 = 0x3UL, /*!< Needed in RUN, WAIT and STOP mode. */
    kCLOCK_Level4 = 0x4UL, /*!< Always on in any mode. */
} clock_level_t;

/*******************************************************************************
 * API
 ******************************************************************************/

#if defined(__cplusplus)
extern "C"
{
#endif /* __cplusplus */

    /*!
     * @brief Set CCM Root Clock MUX node to certain value.
     *
     * @param root Which root clock node to set, see \ref clock_name_t.
     * @param src Clock mux value to set, different mux has different value range. See \ref clock_root_mux_source_t.
     */
    static inline void CLOCK_SetRootClockMux(clock_name_t root, uint8_t src)
    {
        assert(src < 8U);
        //    CCM->CLOCK_ROOT[root].CONTROL =
        //        (CCM->CLOCK_ROOT[root].CONTROL & ~(CCM_CLOCK_ROOT_CONTROL_MUX_MASK)) |
        //        CCM_CLOCK_ROOT_CONTROL_MUX(src);
        __DSB();
        __ISB();
#if __CORTEX_M == 33
        (void)CCM->CLOCK_ROOT[root].CONTROL;
#endif
    }

    /*!
     * @brief Get CCM Root Clock MUX value.
     *
     * @param root Which root clock node to get, see \ref clock_name_t.
     * @return Clock mux value.
     */
    static inline uint32_t CLOCK_GetRootClockMux(clock_name_t root)
    {
        //    return (CCM->CLOCK_ROOT[root].CONTROL & CCM_CLOCK_ROOT_CONTROL_MUX_MASK) >>
        //    CCM_CLOCK_ROOT_CONTROL_MUX_SHIFT;
        return 0; // for compiler, need to change to the clock register later
    }

    /*!
     * @brief Set CCM Root Clock DIV certain value.
     *
     * @param root Which root clock to set, see \ref clock_name_t.
     * @param div Clock div value to set, different divider has different value range.
     */
    static inline void CLOCK_SetRootClockDiv(clock_name_t root, uint32_t div)
    {
        assert(div);
        //    CCM->CLOCK_ROOT[root].CONTROL = (CCM->CLOCK_ROOT[root].CONTROL & ~CCM_CLOCK_ROOT_CONTROL_DIV_MASK) |
        //                                    CCM_CLOCK_ROOT_CONTROL_DIV((uint32_t)div - 1UL);
        __DSB();
        __ISB();
#if __CORTEX_M == 33
        (void)CCM->CLOCK_ROOT[root].CONTROL;
#endif
    }

    /*!
     * @brief Get CCM DIV node value.
     *
     * @param root Which root clock node to get, see \ref clock_name_t.
     * @return divider set for this root
     */
    static inline uint32_t CLOCK_GetRootClockDiv(clock_name_t root)
    {
        //    return ((CCM->CLOCK_ROOT[root].CONTROL & CCM_CLOCK_ROOT_CONTROL_DIV_MASK) >>
        //    CCM_CLOCK_ROOT_CONTROL_DIV_SHIFT) +
        //           1UL;
        return 0; // for compiler, need to change to the clock register later
    }

    /*!
     * @brief Power Off Root Clock
     *
     * @param root Which root clock node to set, see \ref clock_name_t.
     */
    static inline void CLOCK_PowerOffRootClock(clock_name_t root)
    {
        //    if (0UL == (CCM->CLOCK_ROOT[root].CONTROL & CCM_CLOCK_ROOT_CONTROL_OFF_MASK))
        //    {
        //        CCM->CLOCK_ROOT[root].CONTROL_SET = CCM_CLOCK_ROOT_CONTROL_OFF_MASK;
        //        __DSB();
        //        __ISB();
        //#if __CORTEX_M == 33
        //        (void)CCM->CLOCK_ROOT[root].CONTROL;
        //#endif
        //    }
    }

    /*!
     * @brief Power On Root Clock
     *
     * @param root Which root clock node to set, see \ref clock_name_t.
     */
    static inline void CLOCK_PowerOnRootClock(clock_name_t root)
    {
        //    CCM->CLOCK_ROOT[root].CONTROL_CLR = CCM_CLOCK_ROOT_CONTROL_OFF_MASK;
        __DSB();
        __ISB();
#if __CORTEX_M == 33
        (void)CCM->CLOCK_ROOT[root].CONTROL;
#endif
    }

    /*!
     * @brief Configure Root Clock
     *
     * @param root Which root clock node to set, see \ref clock_name_t.
     * @param config value to be set to slice control register
     */
    void CLOCK_SetRootClock_boot(clock_name_t root, clock_config_t *config);

    /*!
     * @brief Control the clock gate for specific IP.
     *
     * @note This API will not have any effect when this clock is in CPULPM or SetPoint Mode
     *
     * @param root  Which clock to enable
     * @param value turn on or off the target clock
     */
    void CLOCK_ControlGate(clock_gate_t root, clock_enable_t value);

    /*!
     * @brief Enable the clock for specific IP.
     *
     * @param name  Which clock gate to clear, see \ref clock_gate_t.
     */
    static inline void CLOCK_EnableClock_boot(clock_gate_t name) { CLOCK_ControlGate(name, kCLOCK_On); }

    /*!
     * @brief Disable the clock for specific IP.
     *
     * @param name  Which clock to disable, see \ref clock_gate_t.
     */
    static inline void CLOCK_DisableClock(clock_gate_t name) { CLOCK_ControlGate(name, kCLOCK_Off); }

    /*!
     * @brief Gets the clock frequency for a specific root clock name.
     *
     * This function checks the current clock configurations and then calculates
     * the clock frequency for a specific clock name defined in clock_name_t.
     *
     * @param root Clock names defined in clock_name_t
     * @return Clock frequency value in hertz
     */
    uint32_t CLOCK_GetRootClockFreq_boot(clock_name_t root);

    /*!
     * @brief Get the CCM CPU/core/system frequency.
     *
     * @return  Clock frequency; If the clock is invalid, returns 0.
     */
    static inline uint32_t CLOCK_GetCpuClkFreq(void) { return CLOCK_GetRootClockFreq_boot(kCLOCK_CMPT_CPU_CLK); }

    /*!
     * @brief Check if PLL is bypassed
     *
     * @param pll PLL control name (see @ref clock_pll_t enumeration)
     * @return PLL bypass status.
     *         - true: The PLL is bypassed.
     *         - false: The PLL is not bypassed.
     */
    static inline bool CLOCK_IsPllBypassed(clock_pll_t pll)
    {
        if (pll == kCLOCK_PllArm)
        {
            //        return (bool)((ANADIG_PLL->ARM_PLL_CTRL & ANADIG_PLL_ARM_PLL_CTRL_BYPASS_MASK) >>
            //                      ANADIG_PLL_ARM_PLL_CTRL_BYPASS_SHIFT);
        }
        else if (pll == kCLOCK_PllSys2)
        {
            //        return (bool)((ANADIG_PLL->SYS_PLL2_CTRL & ANADIG_PLL_SYS_PLL2_CTRL_BYPASS_MASK) >>
            //                      ANADIG_PLL_SYS_PLL2_CTRL_BYPASS_SHIFT);
        }
        else if (pll == kCLOCK_PllSys3)
        {
            //        return (bool)((ANADIG_PLL->SYS_PLL3_CTRL & ANADIG_PLL_SYS_PLL3_CTRL_BYPASS_MASK) >>
            //                      ANADIG_PLL_SYS_PLL3_CTRL_BYPASS_SHIFT);
        }
        else
        {
            return false;
        }
        return false; // for compiler, need to change to the clock register later
    }

    /*!
     * @brief Check if PLL is enabled
     *
     * @param pll PLL control name (see @ref clock_pll_t enumeration)
     * @return PLL bypass status.
     *         - true: The PLL is enabled.
     *         - false: The PLL is not enabled.
     */
    static inline bool CLOCK_IsPllEnabled(clock_pll_t pll)
    {
        if (pll == kCLOCK_PllArm)
        {
            //        return (bool)((ANADIG_PLL->ARM_PLL_CTRL & ANADIG_PLL_ARM_PLL_CTRL_ENABLE_CLK_MASK) >>
            //                      ANADIG_PLL_ARM_PLL_CTRL_ENABLE_CLK_SHIFT);
        }
        else if (pll == kCLOCK_PllSys2)
        {
            //        return (bool)((ANADIG_PLL->SYS_PLL2_CTRL & ANADIG_PLL_SYS_PLL2_CTRL_ENABLE_CLK_MASK) >>
            //                      ANADIG_PLL_SYS_PLL2_CTRL_ENABLE_CLK_SHIFT);
        }
        else if (pll == kCLOCK_PllSys3)
        {
            //        return (bool)((ANADIG_PLL->SYS_PLL3_CTRL & ANADIG_PLL_SYS_PLL3_CTRL_ENABLE_CLK_MASK) >>
            //                      ANADIG_PLL_SYS_PLL3_CTRL_ENABLE_CLK_SHIFT);
        }
        else if (pll == kCLOCK_PllSys1)
        {
            //        return (bool)((ANADIG_PLL->SYS_PLL1_CTRL & ANADIG_PLL_SYS_PLL1_CTRL_ENABLE_CLK_MASK) >>
            //                      ANADIG_PLL_SYS_PLL1_CTRL_ENABLE_CLK_SHIFT);
        }
        else if (pll == kCLOCK_PllAudio)
        {
            //        return (bool)((ANADIG_PLL->PLL_AUDIO_CTRL & ANADIG_PLL_PLL_AUDIO_CTRL_ENABLE_CLK_MASK) >>
            //                      ANADIG_PLL_PLL_AUDIO_CTRL_ENABLE_CLK_SHIFT);
        }
        else
        {
            return false;
        }
        return false; // for compiler, need to change to the clock register later
    }

    /*!
     * @name OSC operations
     * @{
     */

    /*!
     * @brief Gets the RTC clock frequency.
     *
     * @return  Clock frequency; If the clock is invalid, returns 0.
     */
    static inline uint32_t CLOCK_GetRtcFreq(void) { return 32768U; }

    /*!
     * @brief Set the control mode of a specifed clock.
     *
     * @param name Clock names defined in clock_name_t
     * @param controlMode The control mode to be set, please refer to @ref clock_control_mode_t.
     */
    void CLOCK_SetClockSourceControlMode(clock_name_t name, clock_control_mode_t controlMode);

    /*!
     * @brief Enable/disable 24MHz RC oscillator.
     *
     * @param enable Used to enable or disable the 24MHz RC oscillator.
     *          - \b true Enable the 24MHz RC oscillator.
     *          - \b false Dissable the 24MHz RC oscillator.
     */
    static inline void CLOCK_OSC_EnableOscRc24M(bool enable)
    {
        if (enable)
        {
            //        ANADIG_OSC->OSC_RC24M_CTRL |= ANADIG_OSC_OSC_RC24M_CTRL_TEN_MASK;
        }
        else
        {
            //        ANADIG_OSC->OSC_RC24M_CTRL &= ~ANADIG_OSC_OSC_RC24M_CTRL_TEN_MASK;
        }
    }

    /*! @brief Enable OSC 24Mhz
     *
     * This function enables OSC 24Mhz.
     */
    void CLOCK_OSC_EnableOsc24M(void);

    /*!
     * @brief Gate/ungate the 24MHz crystal oscillator output.
     *
     * @note Gating the 24MHz crystal oscillator can save power.
     *
     * @param enableGate Used to gate/ungate the 24MHz crystal oscillator.
     *          - \b true Gate the 24MHz crystal oscillator to save power.
     *          - \b false Ungate the 24MHz crystal oscillator.
     */
    static inline void CLOCK_OSC_GateOsc24M(bool enableGate)
    {
        if (enableGate)
        {
            //        ANADIG_OSC->OSC_24M_CTRL |= ANADIG_OSC_OSC_24M_CTRL_OSC_24M_GATE_MASK;
        }
        else
        {
            //        ANADIG_OSC->OSC_24M_CTRL &= ~ANADIG_OSC_OSC_24M_CTRL_OSC_24M_GATE_MASK;
        }
    }

    /*!
     * @brief Set the work mode of 24MHz crystal oscillator, the available modes are high gian mode, low power mode, and
     * bypass mode.
     *
     * @param workMode The work mode of 24MHz crystal oscillator, please refer to @ref clock_24MOsc_mode_t for details.
     */
    void CLOCK_OSC_SetOsc24MWorkMode(clock_24MOsc_mode_t workMode);

    /*! @brief Enable OSC RC 400Mhz
     *
     * This function enables OSC RC 400Mhz.
     */
    void CLOCK_OSC_EnableOscRc400M(void);

    /*!
     * @brief Gate/ungate 400MHz RC oscillator.
     *
     * @param enableGate Used to gate/ungate 400MHz RC oscillator.
     *          - \b true Gate the 400MHz RC oscillator.
     *          - \b false Ungate the 400MHz RC oscillator.
     */
    static inline void CLOCK_OSC_GateOscRc400M(bool enableGate)
    {
        if (enableGate)
        {
            //        ANADIG_OSC->OSC_400M_CTRL1 |= ANADIG_OSC_OSC_400M_CTRL1_CLKGATE_400MEG_MASK;
        }
        else
        {
            //        ANADIG_OSC->OSC_400M_CTRL1 &= ~ANADIG_OSC_OSC_400M_CTRL1_CLKGATE_400MEG_MASK;
        }
    }

    /*!
     * @brief Trims OSC RC 400MHz.
     *
     * @param enable Used to enable trim function.
     * @param bypass Bypass the trim function.
     * @param trim Trim value.
     */
    void CLOCK_OSC_TrimOscRc400M(bool enable, bool bypass, uint16_t trim);

    /*!
     * @brief Set the divide value for ref_clk to generate slow clock.
     *
     * @note slow_clk = ref_clk / (divValue + 1), and the recommand divide value is 24.
     *
     * @param divValue The divide value to be set, the available range is 0~63.
     */
    void CLOCK_OSC_SetOscRc400MRefClkDiv(uint8_t divValue);

    /*!
     * @brief Set the target count for the fast clock.
     *
     * @param targetCount The desired target for the fast clock, should be the number of clock cycles of the fast_clk
     * per divided ref_clk.
     */
    void CLOCK_OSC_SetOscRc400MFastClkCount(uint16_t targetCount);

    /*!
     * @brief Set the negative and positive hysteresis value for the tuned clock.
     *
     * @note The hysteresis value should be set after the clock is tuned.
     *
     * @param negHysteresis The negative hysteresis value for the turned clock, this value in number of clock cycles of
     * the fast clock
     * @param posHysteresis The positive hysteresis value for the turned clock, this value in number of clock cycles of
     * the fast clock
     */
    void CLOCK_OSC_SetOscRc400MHysteresisValue(uint8_t negHysteresis, uint8_t posHysteresis);

    /*!
     * @brief Bypass/un-bypass the tune logic
     *
     * @param enableBypass Used to control whether to bypass the turn logic.
     *        - \b true Bypass the tune logic and use the programmed oscillator frequency to run the oscillator.
     *                  Function CLOCK_OSC_SetOscRc400MTuneValue() can be used to set oscillator frequency.
     *        - \b false Use the output of tune logic to run the oscillator.
     */
    void CLOCK_OSC_BypassOscRc400MTuneLogic(bool enableBypass);

    /*!
     * @brief Start/Stop the tune logic.
     *
     * @param enable Used to start or stop the tune logic.
     *          - \b true Start tuning
     *          - \b false Stop tuning and reset the tuning logic.
     */
    void CLOCK_OSC_EnableOscRc400MTuneLogic(bool enable);

    /*!
     * @brief Freeze/Unfreeze the tuning value.
     *
     * @param enableFreeze Used to control whether to freeze the tune value.
     *          - \b true Freeze the tune at the current tuned value and the oscillator runs at tje frozen tune value.
     *          - \b false Unfreezes and continues the tune operation.
     */
    void CLOCK_OSC_FreezeOscRc400MTuneValue(bool enableFreeze);

    /*!
     * @brief Set the 400MHz RC oscillator tune value when the tune logic is disabled.
     *
     * @param tuneValue The tune value to determine the frequency of Oscillator.
     */
    void CLOCK_OSC_SetOscRc400MTuneValue(uint8_t tuneValue);

    /*!
     * @brief Set the behavior of the 1MHz output clock, such as disable the 1MHz clock output,
     * enable the free-running 1MHz clock output, enable the locked 1MHz clock output.
     *
     * @note The 1MHz clock is divided from 400M RC Oscillator.
     *
     * @param behavior The behavior of 1MHz output clock, please refer to @ref clock_1MHzOut_behavior_t for details.
     */
    void CLOCK_OSC_Set1MHzOutputBehavior(clock_1MHzOut_behavior_t behavior);

    /*!
     * @brief Set the count for the locked 1MHz clock out.
     *
     * @param count Used to set the desired target for the locked 1MHz clock out, the value in number of clock cycles of
     * the fast clock per divided ref_clk.
     */
    void CLOCK_OSC_SetLocked1MHzCount(uint16_t count);

    /*!
     * @brief Clear the error flag for locked 1MHz clock out.
     */
    void CLOCK_OSC_ClearLocked1MHzErrorFlag(void);

    /*!
     * @brief Configure the 16MHz oscillator.
     *
     * @param source Used to select the source for 16MHz RC oscillator, please refer to @ref clock_16MOsc_source_t.
     * @param enablePowerSave Enable/disable power save mode function at 16MHz OSC.
     *          - \b true Enable power save mode function at 16MHz osc.
     *          - \b false Disable power save mode function at 16MHz osc.
     * @param enableClockOut Enable/Disable clock output for 16MHz RCOSC.
     *          - \b true Enable clock output for 16MHz RCOSC.
     *          - \b false Disable clock output for 16MHz RCOSC.
     */
    void CLOCK_OSC_SetOsc16MConfig(clock_16MOsc_source_t source, bool enablePowerSave, bool enableClockOut);

    /* @} */

    /*!
     * @brief Initialize the ARM PLL.
     *
     * This function initialize the ARM PLL with specific settings
     *
     * @param config   configuration to set to PLL.
     */
    void CLOCK_InitArmPll(const clock_arm_pll_config_t *config);

    /*!
     * @brief Calculate corresponding config values per given frequency
     *
     * This function calculates config valudes per given frequency for Arm PLL
     *
     * @param config pll config structure
     * @param freqInMhz target frequency
     */
    status_t CLOCK_CalcArmPllFreq(clock_arm_pll_config_t *config, uint32_t freqInMhz);

    /*!
     * @brief Initializes the Arm PLL with Specific Frequency (in Mhz).
     *
     * This function initializes the Arm PLL with specific frequency
     *
     * @param freqInMhz target frequency
     */
    status_t CLOCK_InitArmPllWithFreq(uint32_t freqInMhz);

    /*!
     * @brief De-initialize the ARM PLL.
     */
    void CLOCK_DeinitArmPll(void);

    /*!
     * @brief Calculate spread spectrum step and stop.
     *
     * This function calculate spread spectrum step and stop according to given
     * parameters. For integer PLL (syspll2) the factor is mfd, while for other
     * fractional PLLs (audio/syspll1), the factor is denominator.
     *
     * @param factor factor to calculate step/stop
     * @param range spread spectrum range
     * @param mod spread spectrum modulation frequency
     * @param ss calculated spread spectrum values
     *
     */
    void CLOCK_CalcPllSpreadSpectrum(uint32_t factor, uint32_t range, uint32_t mod, clock_pll_ss_config_t *ss);

    /*!
     * @brief Initialize the System PLL1.
     *
     * This function initializes the System PLL1 with specific settings
     *
     * @param config Configuration to set to PLL1.
     */
    void CLOCK_InitSysPll1(const clock_sys_pll1_config_t *config);

    /*!
     * @brief De-initialize the System PLL1.
     */
    void CLOCK_DeinitSysPll1(void);

    /*!
     * @brief Initialize the System PLL2.
     *
     * This function initializes the System PLL2 with specific settings
     *
     * @param config Configuration to configure spread spectrum. This parameter can
     *            be NULL, if no need to enabled spread spectrum
     */
    void CLOCK_InitSysPll2(const clock_sys_pll2_config_t *config);

    /*!
     * @brief De-initialize the System PLL2.
     */
    void CLOCK_DeinitSysPll2(void);

    /*!
     * @brief Initialize the System PLL3.
     *
     * This function initializes the System PLL3 with specific settings
     *
     */
    void CLOCK_InitSysPll3(void);

    /*!
     * @brief De-initialize the System PLL3.
     */
    void CLOCK_DeinitSysPll3(void);

    /*!
     * @name PLL/PFD operations
     * @{
     */
    /*!
     * @brief PLL bypass setting
     *
     * @param pll PLL control name (see @ref clock_pll_t enumeration)
     * @param bypass Bypass the PLL.
     *               - true: Bypass the PLL.
     *               - false:Not bypass the PLL.
     */
    void CLOCK_SetPllBypass(clock_pll_t pll, bool bypass);

    /*!
     * @brief Calculate corresponding config values per given frequency
     *
     * This function calculates config valudes per given frequency for Audio PLL.
     *
     * @param config pll config structure
     * @param freqInMhz target frequency
     */
    status_t CLOCK_CalcAudioPllFreq(clock_audio_pll_config_t *config, uint32_t freqInMhz);

    /*!
     * @brief Initializes the Audio PLL with Specific Frequency (in Mhz).
     *
     * This function initializes the Audio PLL with specific frequency
     *
     * @param freqInMhz target frequency
     * @param ssEnable  enable spread spectrum or not
     * @param ssRange   range spread spectrum range
     * @param ssMod spread spectrum modulation frequency
     */
    status_t CLOCK_InitAudioPllWithFreq(uint32_t freqInMhz, bool ssEnable, uint32_t ssRange, uint32_t ssMod);

    /*!
     * @brief Initializes the Audio PLL.
     *
     * This function initializes the Audio PLL with specific settings
     *
     * @param config Configuration to set to PLL.
     */
//    void CLOCK_InitAudioPll(const clock_audio_pll_config_t *config);

    /*!
     * @brief De-initialize the Audio PLL.
     */
//    void CLOCK_DeinitAudioPll(void);

    /*!
     * @brief Get current PLL output frequency.
     *
     * This function get current output frequency of specific PLL
     *
     * @param pll   pll name to get frequency.
     * @return The PLL output frequency in hertz.
     */
    uint32_t CLOCK_GetPllFreq(clock_pll_t pll);

    /*!
     * @brief Initialize PLL PFD.
     *
     * This function initializes the System PLL PFD. During new value setting,
     * the clock output is disabled to prevent glitch.
     *
     * @param pll Which PLL of targeting PFD to be operated.
     * @param pfd Which PFD clock to enable.
     * @param frac The PFD FRAC value.
     * @note It is recommended that PFD settings are kept between 12-35.
     */
    void CLOCK_InitPfd(clock_pll_t pll, clock_pfd_t pfd, uint8_t frac);

    /*!
     * @brief De-initialize selected PLL PFD.
     *
     * @param pll Which PLL of targeting PFD to be operated.
     * @param pfd Which PFD clock to enable.
     */
    void CLOCK_DeinitPfd(clock_pll_t pll, clock_pfd_t pfd);

#if !(defined(MIMXRT1181_SERIES) || defined(MIMXRT1182_SERIES))
    /*! @brief Enable USB HS clock.
     *
     * This function only enables the access to USB HS prepheral, upper layer
     * should first call the @ref CLOCK_EnableUsbhs0PhyPllClock to enable the PHY
     * clock to use USB HS.
     *
     * @param src  USB HS does not care about the clock source, here must be @ref kCLOCK_UsbSrcUnused.
     * @param freq USB HS does not care about the clock source, so this parameter is ignored.
     * @retval true The clock is set successfully.
     * @retval false The clock source is invalid to get proper USB HS clock.
     */
    bool CLOCK_EnableUsbhs0Clock(clock_usb_src_t src, uint32_t freq);

    /*! @brief Enable USB HS clock.
     *
     * This function only enables the access to USB HS prepheral, upper layer
     * should first call the @ref CLOCK_EnableUsbhs0PhyPllClock to enable the PHY
     * clock to use USB HS.
     *
     * @param src  USB HS does not care about the clock source, here must be @ref kCLOCK_UsbSrcUnused.
     * @param freq USB HS does not care about the clock source, so this parameter is ignored.
     * @retval true The clock is set successfully.
     * @retval false The clock source is invalid to get proper USB HS clock.
     */
    bool CLOCK_EnableUsbhs1Clock(clock_usb_src_t src, uint32_t freq);

    /*! @brief Enable USB HS PHY PLL clock.
     *
     * This function enables the internal 480MHz USB PHY PLL clock.
     *
     * @param src  USB HS PHY PLL clock source.
     * @param freq The frequency specified by src.
     * @retval true The clock is set successfully.
     * @retval false The clock source is invalid to get proper USB HS clock.
     */
    bool CLOCK_EnableUsbhs0PhyPllClock(clock_usb_phy_src_t src, uint32_t freq);

    /*! @brief Disable USB HS PHY PLL clock.
     *
     * This function disables USB HS PHY PLL clock.
     */
    void CLOCK_DisableUsbhs0PhyPllClock(void);

    /*! @brief Enable USB HS PHY PLL clock.
     *
     * This function enables the internal 480MHz USB PHY PLL clock.
     *
     * @param src  USB HS PHY PLL clock source.
     * @param freq The frequency specified by src.
     * @retval true The clock is set successfully.
     * @retval false The clock source is invalid to get proper USB HS clock.
     */
    bool CLOCK_EnableUsbhs1PhyPllClock(clock_usb_phy_src_t src, uint32_t freq);

    /*! @brief Disable USB HS PHY PLL clock.
     *
     * This function disables USB HS PHY PLL clock.
     */
    void CLOCK_DisableUsbhs1PhyPllClock(void);
#endif

    /*!
     * @brief Lock the value of Domain ID white list for this clock.
     *
     * @note Once locked, this bit and domain ID white list can not be changed until next system reset.
     *
     * @param name Clock source name, see \ref clock_name_t.
     */
    static inline void CLOCK_OSCPLL_LockWhiteList(clock_name_t name)
    {
        //    CCM->OSCPLL[name].AUTHEN |= CCM_OSCPLL_AUTHEN_LOCK_LIST_MASK;
    }

    /*!
     * @brief Set domain ID that can change this clock.
     *
     * @note If LOCK_LIST bit is set, domain ID white list can not be changed until next system reset.
     *
     * @param name Clock source name, see \ref clock_name_t.
     * @param domainId Domains that on the whitelist can change this clock.
     */
    static inline void CLOCK_OSCPLL_SetWhiteList(clock_name_t name, uint8_t domainId)
    {
        //    CCM->OSCPLL[name].AUTHEN =
        //        (CCM->OSCPLL[name].AUTHEN & ~CCM_OSCPLL_AUTHEN_WHITE_LIST_MASK) |
        //        CCM_OSCPLL_AUTHEN_WHITE_LIST(domainId);
    }

    /*!
     * @brief Set this clock works in CPU Low Power Mode.
     *
     * @note When LOCK_MODE bit is set, control mode can not be changed until next system reset.
     *
     * @param name Clock source name, see \ref clock_name_t.
     * @param domainId Domains that on the whitelist can change this clock.
     * @param level0,level1 Depend level of this clock.
     */
    void CLOCK_OSCPLL_ControlByCpuLowPowerMode(clock_name_t name, uint32_t domainMap, clock_level_t level);

    /*!
     * @brief Lock the value of Domain ID white list for this clock.
     *
     * @note Once locked, this bit and domain ID white list can not be changed until next system reset.
     *
     * @param name Clock root name, see \ref clock_name_t.
     */
    static inline void CLOCK_ROOT_LockWhiteList(clock_name_t name)
    {
        //    CCM->CLOCK_ROOT[name].AUTHEN |= CCM_CLOCK_ROOT_AUTHEN_LOCK_LIST_MASK;
    }

    /*!
     * @brief Set domain ID that can change this clock.
     *
     * @note If LOCK_LIST bit is set, domain ID white list can not be changed until next system reset.
     *
     * @param name Clock root name, see \ref clock_name_t.
     * @param domainId Domains that on the whitelist can change this clock.
     */
    static inline void CLOCK_ROOT_SetWhiteList(clock_name_t name, uint8_t domainId)
    {
        //    CCM->CLOCK_ROOT[name].AUTHEN = (CCM->CLOCK_ROOT[name].AUTHEN & ~CCM_CLOCK_ROOT_AUTHEN_WHITE_LIST_MASK) |
        //                                   CCM_CLOCK_ROOT_AUTHEN_WHITE_LIST(domainId);
    }

    /*!
     * @brief Lock the value of Domain ID white list for this clock.
     *
     * @note Once locked, this bit and domain ID white list can not be changed until next system reset.
     *
     * @param name Clock gate name, see \ref clock_name_t.
     */
    static inline void CLOCK_LPCG_LockWhiteList(clock_name_t name)
    {
        //    CCM->LPCG[name].AUTHEN |= CCM_LPCG_AUTHEN_LOCK_LIST_MASK;
    }

    /*!
     * @brief Set domain ID that can change this clock.
     *
     * @note If LOCK_LIST bit is set, domain ID white list can not be changed until next system reset.
     *
     * @param name Clock gate name, see \ref clock_name_t.
     * @param domainId Domains that on the whitelist can change this clock.
     */
    static inline void CLOCK_LPCG_SetWhiteList(clock_name_t name, uint8_t domainId)
    {
        //    CCM->LPCG[name].AUTHEN =
        //        (CCM->LPCG[name].AUTHEN & ~CCM_LPCG_AUTHEN_WHITE_LIST_MASK) | CCM_LPCG_AUTHEN_WHITE_LIST(domainId);
    }

    /*!
     * @brief Set this clock works in CPU Low Power Mode.
     *
     * @note When LOCK_MODE bit is set, control mode can not be changed until next system reset.
     *
     * @param name Clock gate name, see \ref clock_name_t.
     * @param domainId Domains that on the whitelist can change this clock.
     * @param level0,level1 Depend level of this clock.
     */
    void CLOCK_LPCG_ControlByCpuLowPowerMode(clock_name_t name, uint32_t domainMap, clock_level_t level);

    /* @} */

#if defined(__cplusplus)
}
#endif /* __cplusplus */

/*! @} */

#endif /* _FSL_CLOCK_H_ */
