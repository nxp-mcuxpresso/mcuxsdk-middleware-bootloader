/*
 * Copyright 2018 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include "bl_xspi.h"
#include "fsl_clock.h"
#include "fsl_device_registers.h"
#include "fusemap.h"
#include "microseconds.h"
#include "peripherals_pinmux.h"
#include "xspi_nor_flash.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define XSPI_CS_PAD_SETTING \
    (IOMUXC_PIO_MUX_MODE(1) | IOMUXC_PIO_IBENA(1) | IOMUXC_PIO_DRIVE(2)) | IOMUXC_PIO_SLEWRATE(3) // No-Pull
#define XSPI_SCLK_PAD_SETTING \
    (IOMUXC_PIO_MUX_MODE(1) | IOMUXC_PIO_IBENA(1) | IOMUXC_PIO_DRIVE(2)) | IOMUXC_PIO_SLEWRATE(3) // No-Pull
#define XSPI_DATA_PAD_SETTING \
    (IOMUXC_PIO_MUX_MODE(1) | IOMUXC_PIO_IBENA(1) | IOMUXC_PIO_DRIVE(2)) | IOMUXC_PIO_SLEWRATE(3) // No-Pull
#define XSPI_DQS_PAD_SETTING                                                                       \
    (IOMUXC_PIO_MUX_MODE(1) | IOMUXC_PIO_PULLENA(1) | IOMUXC_PIO_IBENA(1) | IOMUXC_PIO_DRIVE(2)) | \
        IOMUXC_PIO_SLEWRATE(3) // Pull down
#define FREQ_1MHz (1000000UL)

//!@brief XSPI ROOT CLOCK soruce related definitions
enum
{
    kxSpiClockSrc_DFRO192M = 0U,
    kxSpiClockSrc_MainPllDivOut,
    kxSpiClockSrc_SysPllDivOut0,
    kxSpiClockSrc_SysPllDivOut1,
};

//!@brief XSPI CLOCK index in CCM
enum
{
    kCLOCK_PERI_ROOTCLK0_INDEX = 37U,
    kCLOCK_PERI_ROOTCLK1_INDEX = 38U,
    kCLOCK_XSPI0_INDEX = 1U,
    kCLOCK_XSPI1_INDEX = 2U,
};

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
extern uint32_t xspi_nor_get_amba_addr();

/*******************************************************************************
 * Variables
 ******************************************************************************/

XSPI_Type *const g_flexSpiInstances[] = XSPI_BASE_PTRS;

/*******************************************************************************
 * Codes
 ******************************************************************************/
//!@brief Get Clock for XSPI peripheral
status_t xspi_get_clock(uint32_t instance, xspi_clock_type_t type, uint32_t *freq)
{
    uint32_t clockFrequency = 0;
    status_t status = kStatus_Success;

    if ((freq == NULL) || (type > kxSpiClock_IpgClock))
    {
        return kStatus_InvalidArgument;
    }

    if ((instance != kxSpiInstance_0) && (instance != kxSpiInstance_1))
    {
        return kStatus_InvalidArgument;
    }

#ifndef BL_TARGET_FPGA
    switch (type)
    {
        case kxSpiClock_CoreClock:
            clockFrequency = 500U * FREQ_1MHz;
            break;
        // case kxSpiClock_AhbClock:
        //     clockFrequency = CLOCK_GetFreq(kCLOCK_CoreSysClk);
        //     break;
        case kxSpiClock_SerialRootClock:
        {
            uint32_t srcRootClk;
            uint32_t xSpiClkSrc = 0;
            uint32_t xspiClkDiv = 0;
            volatile uint32_t *clkRootRegister = NULL;
            // clock_pfd_t sysPllPfdIndex;
            if (instance == kxSpiInstance_0)
            {
                // sysPllPfdIndex = kCLOCK_Pfd0;
                clkRootRegister = &SYSCON__CCM->CLOCK_ROOT[kCLOCK_PERI_ROOTCLK0_INDEX].SLICE_CONTROL;
            }
            else if (instance == kxSpiInstance_1)
            {
                // sysPllPfdIndex = kCLOCK_Pfd1;
                clkRootRegister = &SYSCON__CCM->CLOCK_ROOT[kCLOCK_PERI_ROOTCLK1_INDEX].SLICE_CONTROL;
            }

            xSpiClkSrc = (*clkRootRegister & CCM_SLICE_CONTROL_MUX_MASK) >> CCM_SLICE_CONTROL_MUX_SHIFT;
            xspiClkDiv = ((*clkRootRegister & CCM_SLICE_CONTROL_DIV_MASK) >> CCM_SLICE_CONTROL_DIV_SHIFT) + 1;

            if (kxSpiClockSrc_DFRO192M == xSpiClkSrc)
            {
                srcRootClk = 192U * FREQ_1MHz;
            }
            else
            {
                uint32_t currentPfd = 0;
                volatile uint32_t *pllPfdRegister = (xSpiClkSrc == kxSpiClockSrc_MainPllDivOut) ?
                                                        &SYSCON__CGUANA->CGUA_MAINPLL_PLL2_REG :
                                                        &SYSCON__CGUANA->CGUA_SYSPLL_PLL2_REG;

                if (instance == kxSpiInstance_0)
                {
                    currentPfd = (*pllPfdRegister & CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC0_SEL_MASK) >>
                                 CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC0_SEL_SHIFT;
                }
                else
                {
                    currentPfd = (*pllPfdRegister & CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC1_SEL_MASK) >>
                                 CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC1_SEL_SHIFT;
                }

                srcRootClk = 8000U / currentPfd * FREQ_1MHz;
            }

            clockFrequency = srcRootClk / xspiClkDiv / 2;
            debug_printf("Bootloader: %s, XSPI Serial Root Clock = %dMHz.\n", __func__, clockFrequency / FREQ_1MHz);
        }
        break;
        default:
            status = kStatus_InvalidArgument;
            break;
    }
#else
    switch (type)
    {
        case kxSpiClock_CoreClock:
            clockFrequency = FPGA_FREQ_CORE;
            break;
        case kxSpiClock_SerialRootClock:
        case kxSpiClock_AhbClock:
            clockFrequency = FPGA_FREQ_BUS;
            break;
        default:
            status = kStatus_InvalidArgument;
            break;
    }
#endif // #ifndef BL_TARGET_FPGA

    if (status == kStatus_Success)
    {
        *freq = clockFrequency;
    }

    return status;
}

void xspi_iomux_config(uint32_t instance, xspi_mem_config_t *config)
{
    uint32_t sclkPadSetting = config->sclkPadSettingOverride ? config->sclkPadSettingOverride : XSPI_SCLK_PAD_SETTING;
    uint32_t dqsPadSetting = config->dqsPadSettingOverride ? config->dqsPadSettingOverride : XSPI_DQS_PAD_SETTING;
    uint32_t csPadSetting = config->csPadSettingOverride ? config->csPadSettingOverride : XSPI_CS_PAD_SETTING;
    uint32_t dataPadSetting = config->dataPadSettingOverride ? config->dataPadSettingOverride : XSPI_DATA_PAD_SETTING;

    if (instance == kxSpiInstance_0)
    {
        if (config->sflashA1Size)
        {
            // CS0 PIO6_1
            MAIN__IOMUXC->PIO[129] = csPadSetting;
        }

        if (config->sflashA2Size)
        {
            // CS1 PIO6_11
            MAIN__IOMUXC->PIO[139] = csPadSetting;
        }

        // CLK0 PIO6_0
        MAIN__IOMUXC->PIO[128] = sclkPadSetting;
        // D0 PIO6_2
        MAIN__IOMUXC->PIO[130] = dataPadSetting;
        // D1 PIO6_3
        MAIN__IOMUXC->PIO[131] = dataPadSetting;

        /* Enable Quad Pads by default in case some Flash has the hold pin enabled by default */
        // D2 PIO6_4
        MAIN__IOMUXC->PIO[132] = dataPadSetting;
        // D3 PIO6_5
        MAIN__IOMUXC->PIO[133] = dataPadSetting;

        if (config->sflashPadType == kSerialFlash_8Pads)
        {
            // D4 PIO6_7
            MAIN__IOMUXC->PIO[135] = dataPadSetting;
            // D5 PIO6_8
            MAIN__IOMUXC->PIO[136] = dataPadSetting;
            // D6 PIO6_9
            MAIN__IOMUXC->PIO[137] = dataPadSetting;
            // D7 PIO6_10
            MAIN__IOMUXC->PIO[138] = dataPadSetting;
        }

        // DQS PIO6_6
        MAIN__IOMUXC->PIO[134] = dqsPadSetting;

        if (xspi_is_differential_clock_enable(config))
        {
            // CLK0_B PIO6_12
            MAIN__IOMUXC->PIO[140] = sclkPadSetting;
        }
    }
    else // if (instance == kxSpiInstance_1)
    {
        if (config->sflashA1Size)
        {
            // CS0 PIO5_0
            MAIN__IOMUXC->PIO[96] = csPadSetting;
        }

        if (config->sflashA2Size)
        {
            // CS1 PIO5_11, use same pin as CLK0_B
            MAIN__IOMUXC->PIO[107] = csPadSetting;
        }

        // CLK0 PIO5_5
        MAIN__IOMUXC->PIO[101] = sclkPadSetting;
        // D0 PIO5_1
        MAIN__IOMUXC->PIO[97] = dataPadSetting;
        // D1 PIO5_2
        MAIN__IOMUXC->PIO[98] = dataPadSetting;

        /* Enable Quad Pads by default in case some Flash has the hold pin enabled by default */
        // D2 PIO5_3
        MAIN__IOMUXC->PIO[99] = dataPadSetting;
        // D3 PIO5_4
        MAIN__IOMUXC->PIO[100] = dataPadSetting;

        if (config->sflashPadType == kSerialFlash_8Pads)
        {
            // D4 PIO5_6
            MAIN__IOMUXC->PIO[102] = dataPadSetting;
            // D5 PIO5_7
            MAIN__IOMUXC->PIO[103] = dataPadSetting;
            // D6 PIO5_8
            MAIN__IOMUXC->PIO[104] = dataPadSetting;
            // D7 PIO5_9
            MAIN__IOMUXC->PIO[105] = dataPadSetting;
        }

        // DQS0 PIO5_10
        MAIN__IOMUXC->PIO[106] = dqsPadSetting;

        if ((!config->sflashA2Size) && xspi_is_differential_clock_enable(config))
        {
            // CLK0_B PIO5_11
            MAIN__IOMUXC->PIO[107] = sclkPadSetting;
        }

        if (xspi_is_x16_psram_enable(config))
        {
            // D8 PIO5_12
            MAIN__IOMUXC->PIO[108] = dataPadSetting;
            // D9 PIO5_13
            MAIN__IOMUXC->PIO[109] = dataPadSetting;
            // D10 PIO5_14
            MAIN__IOMUXC->PIO[110] = dataPadSetting;
            // D11 PIO5_15
            MAIN__IOMUXC->PIO[111] = dataPadSetting;
            // D12 PIO5_17
            MAIN__IOMUXC->PIO[113] = dataPadSetting;
            // D13 PIO5_18
            MAIN__IOMUXC->PIO[114] = dataPadSetting;
            // D14 PIO5_19
            MAIN__IOMUXC->PIO[115] = dataPadSetting;
            // D15 PIO5_20
            MAIN__IOMUXC->PIO[116] = dataPadSetting;

            // DQS1 PIO5_16
            MAIN__IOMUXC->PIO[112] = dqsPadSetting;
        }
    }
}
void xspi_sw_delay_us(uint64_t us)
{
    uint32_t ticks_per_us = 500; // CLOCK_GetFreq(kCLOCK_CpuClk) / 1000000;
    while (us--)
    {
        register uint32_t ticks = 1 + ticks_per_us / 4;
        while (ticks--)
        {
            __NOP();
        }
    }
}

//!@brief Get maximum frequency supported by XSPI
status_t xspi_get_max_supported_freq(uint32_t instance, uint32_t *freq, uint32_t clkMode)
{
    status_t status = kStatus_InvalidArgument;
    do
    {
        if (freq == NULL)
        {
            break;
        }

        *freq = (200UL * 1000 * 1000);
        status = kStatus_Success;

    } while (0);

    return status;
}

//!@brief Set XSPI failsafe setting
status_t xspi_set_failsafe_setting(uint32_t instance, xspi_mem_config_t *config)
{
    (void)config;

    return kStatus_Success;
}

// Update Clock Source
status_t xspi_update_clock_source(uint32_t instance, uint32_t source)
{
    return kStatus_Success;
}

//!@brief Configure clock for XSPI peripheral
void xspi_clock_config(uint32_t instance, uint32_t freqOption, uint32_t sampleClkMode)
{
#ifndef BL_TARGET_FPGA
    do
    {
        uint32_t clockSrc;
        // uint32_t currentDiv;
        uint32_t clockDiv = 1;
        volatile uint32_t *clkRootRegister = NULL;
        volatile uint32_t *clkDivRegister = NULL;

        if ((instance != kxSpiInstance_0) && (instance != kxSpiInstance_1))
        {
            break;
        }

        if ((freqOption < 1) || (freqOption > kxSpiSerialClk_200MHz) || (sampleClkMode > kxSpiClk_DDR))
        {
            break;
        }

        if (instance == kxSpiInstance_0)
        {
            clkRootRegister = &SYSCON__CCM->CLOCK_ROOT[kCLOCK_PERI_ROOTCLK0_INDEX].SLICE_CONTROL;
            clkDivRegister = &MAIN__CCM->CLOCK_ROOT[kCLOCK_XSPI0_INDEX].SLICE_CONTROL;
        }
        else
        {
            clkRootRegister = &SYSCON__CCM->CLOCK_ROOT[kCLOCK_PERI_ROOTCLK1_INDEX].SLICE_CONTROL;
            clkDivRegister = &MAIN__CCM->CLOCK_ROOT[kCLOCK_XSPI1_INDEX].SLICE_CONTROL;
        }

        clockSrc = (*clkRootRegister & CCM_SLICE_CONTROL_MUX_MASK) >> CCM_SLICE_CONTROL_MUX_SHIFT;
        // currentDiv = ((*clkRootRegister & CCM_SLICE_CONTROL_DIV_MASK) >> CCM_SLICE_CONTROL_DIV_SHIFT) + 1;

        if (clockSrc == kxSpiClockSrc_DFRO192M)
        {
            switch (freqOption)
            {
                default:
                case kxSpiSerialClk_30MHz:
                    clockDiv = 3; // 192 / 3 / 2 = 32Mhz
                    break;
                case kxSpiSerialClk_50MHz:
                    clockDiv = 2; // 192 / 2 / 2 = 48Mhz
                    break;
                case kxSpiSerialClk_100MHz:
                    clockDiv = 1; // 192 / 1 / 2 = 96Mhz
                    break;
            }
        }
        else
        {
            uint32_t expectedPfd = 30;

            switch (freqOption)
            {
                default:
                case kxSpiSerialClk_30MHz:
                    expectedPfd = 26;
                    clockDiv = 5; // 8000 / 26 / 5 / 2 = 30.7
                    break;
                case kxSpiSerialClk_50MHz:
                    expectedPfd = 20;
                    clockDiv = 4; // 8000 / 20 / 4 / 2 = 50
                    break;
                case kxSpiSerialClk_60MHz:
                    expectedPfd = 22;
                    clockDiv = 3; // 8000 / 22 / 3 / 2  = 60.6
                    break;
                case kxSpiSerialClk_80MHz:
                    expectedPfd = 25;
                    clockDiv = 2; // 8000 / 25 / 2 / 2 = 80
                    break;
                case kxSpiSerialClk_100MHz:
                    expectedPfd = 20;
                    clockDiv = 2; // 8000 / 20 / 2 / 2  = 100
                    break;
                case kxSpiSerialClk_120MHz:
                    expectedPfd = 17;
                    clockDiv = 2; // 8000 / 17 / 2 / 2  = 117.6
                    break;
                case kxSpiSerialClk_133MHz:
                    expectedPfd = 30;
                    clockDiv = 1; // 8000 / 30 / 1 / 2 = 133.3
                    break;
                case kxSpiSerialClk_166MHz:
                    expectedPfd = 24;
                    clockDiv = 1; // 8000 / 24 / 1 / 2 = 166.6
                    break;
                case kxSpiSerialClk_200MHz:
                    expectedPfd = 20;
                    clockDiv = 1; // 8000 / 20 / 1 / 2  = 200
                    break;
            }

            uint32_t currentPfd = 0;
            volatile uint32_t *pllPfdRegister = (clockSrc == kxSpiClockSrc_MainPllDivOut) ?
                                                    &SYSCON__CGUANA->CGUA_MAINPLL_PLL2_REG :
                                                    &SYSCON__CGUANA->CGUA_SYSPLL_PLL2_REG;

            if (instance == kxSpiInstance_0)
            {
                currentPfd = (*pllPfdRegister & CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC0_SEL_MASK) >>
                             CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC0_SEL_SHIFT;
            }
            else
            {
                currentPfd = (*pllPfdRegister & CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC1_SEL_MASK) >>
                             CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC1_SEL_SHIFT;
            }

            if (currentPfd != expectedPfd)
            {
                // Reconfigure PFD
                if (instance == kxSpiInstance_0)
                {
                    *pllPfdRegister = (*pllPfdRegister & ~CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC0_SEL_MASK) |
                                      CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC0_SEL(expectedPfd) |
                                      CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC0_EN_MASK;
                }
                else
                {
                    *pllPfdRegister = (*pllPfdRegister & ~CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC1_SEL_MASK) |
                                      CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC1_SEL(expectedPfd) |
                                      CGUANA_CGUA_MAINPLL_PLL2_REG_MAINPLL_DIVFRAC1_EN_MASK;
                }
                __DSB();
                __ISB();
            }
        }

        // Update clock divider
        *clkRootRegister = (*clkRootRegister & ~CCM_SLICE_CONTROL_DIV_MASK) | CCM_SLICE_CONTROL_DIV(clockDiv - 1);
        *clkDivRegister = (*clkDivRegister & ~CCM_SLICE_CONTROL_SND_DIV_MASK) | CCM_SLICE_CONTROL_SND_DIV(1);

        __DSB();
        __ISB();

        uint32_t serialRootClk = 0;
        (void)xspi_get_clock(instance, kxSpiClock_SerialRootClock, &serialRootClk);
        debug_printf("Bootloader: %s, XSPI expected freq=%d, clk root=%d", __func__, freqOption, serialRootClk);
    } while (false);
#endif
}

//!@brief Gate on the clock for the XSPI peripheral
void xspi_clock_gate_enable(uint32_t instance)
{
    volatile uint32_t *reg = NULL;
    if (instance == kxSpiInstance_0)
    {
        reg = &MAIN__CCM->CGC_ROOT[4].SLICE_CONTROL;
    }
    else if (instance == kxSpiInstance_1)
    {
        reg = &MAIN__CCM->CGC_ROOT[5].SLICE_CONTROL;
    }

    if (reg != NULL)
    {
        *reg = (*reg & ~CCM_SLICE_CONTROL_LPCG_CFG_MASK) | CCM_SLICE_CONTROL_LPCG_CFG(1);

        __DSB();
        __ISB();
    }
}

//!@brief Gate off the clock the XSPI peripheral
void xspi_clock_gate_disable(uint32_t instance)
{
    volatile uint32_t *reg = NULL;
    if (instance == kxSpiInstance_0)
    {
        reg = &MAIN__CCM->CGC_ROOT[4].SLICE_CONTROL;
    }
    else if (instance == kxSpiInstance_1)
    {
        reg = &MAIN__CCM->CGC_ROOT[5].SLICE_CONTROL;
    }
    if (reg != NULL)
    {
        *reg &= ~CCM_SLICE_CONTROL_LPCG_CFG_MASK;

        __DSB();
        __ISB();
    }
}

bool is_xspi_clock_enabled(uint32_t instance)
{
    volatile uint32_t *reg = NULL;
    bool isEnabled = false;

    if (instance == kxSpiInstance_0)
    {
        reg = &MAIN__CCM->CGC_ROOT[4].SLICE_CONTROL;
    }
    else if (instance == kxSpiInstance_1)
    {
        reg = &MAIN__CCM->CGC_ROOT[5].SLICE_CONTROL;
    }
    if (reg != NULL)
    {
        isEnabled = ((*reg & CCM_SLICE_CONTROL_LPCG_CFG_MASK) != 0U) ? true : false;
    }

    return isEnabled;
}

void xspi_update_padsetting(uint32_t instance, xspi_mem_config_t *config, uint32_t padSetting) {}

uint32_t xspi_get_amba_addr_with_offset(uint32_t instance, uint32_t offset)
{
    return address_to_nonsecure_address(BL_XSPI_AMBA_BASE) + offset;
}
