/*
 * Copyright 2022 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_gpio.h"
#include "fsl_gpio_boot.h"
#include "fsl_iomuxc.h"
#include "bootloader_common.h"
#include "fsl_assert.h"
#include "fsl_mmc.h"
#include "fsl_sd.h"
#include "sdmmc_init.h"
/*******************************************************************************
 * Definitons
 ******************************************************************************/
#if 0
#define SDMMC_PRINTF(...)          \
    do                             \
    {                              \
        debug_printf(__VA_ARGS__); \
    } while (0)
#else
#define SDMMC_PRINTF(...)
#endif

/*******************************************************************************
 * Prototypes
 ******************************************************************************/

/*******************************************************************************
 * Variable
 ******************************************************************************/
const uint32_t usdhc_reset_pin_settings = IOMUXC_PIO_IBENA(1);
const uint32_t usdhc_vselect_pin_settings = IOMUXC_PIO_IBENA(1);
const uint32_t usdhc_cmd_pin_settings =
    IOMUXC_PIO_PULLENA(2) | IOMUXC_PIO_IBENA(1) | IOMUXC_PIO_DRIVE(2) | IOMUXC_PIO_SLEWRATE(3);
const uint32_t usdhc_clk_pin_settings =
    IOMUXC_PIO_PULLENA(2) | IOMUXC_PIO_IBENA(1) | IOMUXC_PIO_DRIVE(2) | IOMUXC_PIO_SLEWRATE(3);
const uint32_t usdhc_data_pin_settings =
    IOMUXC_PIO_PULLENA(2) | IOMUXC_PIO_IBENA(1) | IOMUXC_PIO_DRIVE(2) | IOMUXC_PIO_SLEWRATE(3);
const uint32_t usdhc_data_pin_nopull =
    IOMUXC_PIO_PULLENA(0) | IOMUXC_PIO_ODENA(0) | IOMUXC_PIO_DRIVE(2) | IOMUXC_PIO_SLEWRATE(3);

/*******************************************************************************
 * Code
 ******************************************************************************/
void usdhc_power_control_init(USDHC_Type *base)
{
    SDMMC_PRINTF("Bootloader: %s, reset pin init, base = %x.", __func__, (uint32_t)base);
    if (base == BOARD_USDHC0_BASEADDR)
    {
        IOMUXC_SetPinMux(BOARD_USDHC0_RESET_B_GPIO_IOMUXC);
        IOMUXC_SetPinConfig(BOARD_USDHC0_RESET_B_GPIO_IOMUXC, usdhc_reset_pin_settings);
        gpio_pin_config_t sw_config = { kGPIO_DigitalOutput, 1 };
        GPIO_PinInit(BOARD_USDHC0_RESET_B_GPIO_BASE, BOARD_USDHC0_RESET_B_GPIO_PIN, &sw_config);
    }
}

void usdhc_power_control(USDHC_Type *base, bool state)
{
    SDMMC_PRINTF("Bootloader: %s, reset pin set, base = %x, state = %x.", __func__, (uint32_t)base, state);

    if (base == BOARD_USDHC0_BASEADDR)
    {
        GPIO_WritePinOutput(BOARD_USDHC0_RESET_B_GPIO_BASE, BOARD_USDHC0_RESET_B_GPIO_PIN, state);
    }
}

void usdhc_vselect_init(USDHC_Type *base)
{
    SDMMC_PRINTF("Bootloader: %s, vselect pin init, base = %x.", __func__, (uint32_t)base);

    if (base == BOARD_USDHC0_BASEADDR)
    {
        IOMUXC_SetPinMux(BOARD_USDHC0_VSELECT_IOMUXC);
        IOMUXC_SetPinConfig(BOARD_USDHC0_VSELECT_IOMUXC, usdhc_vselect_pin_settings);
    }
}

void mmc_pinmux_config(USDHC_Type *base, mmc_data_bus_width_t busWidth)
{
    SDMMC_PRINTF("Bootloader: %s, mmc pin mux init, base = %x, bus width = %x.", __func__, (uint32_t)base, busWidth);

    if (base == BOARD_USDHC0_BASEADDR)
    {
        switch (busWidth)
        {
            case kMMC_DataBusWidth8bitDDR:
            case kMMC_DataBusWidth8bit:
                IOMUXC_SetPinMux(BOARD_USDHC0_DATA4_IOMUXC);
                IOMUXC_SetPinMux(BOARD_USDHC0_DATA5_IOMUXC);
                IOMUXC_SetPinMux(BOARD_USDHC0_DATA6_IOMUXC);
                IOMUXC_SetPinMux(BOARD_USDHC0_DATA7_IOMUXC);
                IOMUXC_SetPinConfig(BOARD_USDHC0_DATA4_IOMUXC, usdhc_data_pin_settings);
                IOMUXC_SetPinConfig(BOARD_USDHC0_DATA5_IOMUXC, usdhc_data_pin_settings);
                IOMUXC_SetPinConfig(BOARD_USDHC0_DATA6_IOMUXC, usdhc_data_pin_settings);
                IOMUXC_SetPinConfig(BOARD_USDHC0_DATA7_IOMUXC, usdhc_data_pin_settings);
                /* No break here, the following is aslo required. */
                // break;
            case kMMC_DataBusWidth4bitDDR:
            case kMMC_DataBusWidth4bit:
                IOMUXC_SetPinMux(BOARD_USDHC0_DATA1_IOMUXC);
                IOMUXC_SetPinMux(BOARD_USDHC0_DATA2_IOMUXC);
                IOMUXC_SetPinMux(BOARD_USDHC0_DATA3_IOMUXC);
                IOMUXC_SetPinConfig(BOARD_USDHC0_DATA1_IOMUXC, usdhc_data_pin_settings);
                IOMUXC_SetPinConfig(BOARD_USDHC0_DATA2_IOMUXC, usdhc_data_pin_settings);
                IOMUXC_SetPinConfig(BOARD_USDHC0_DATA3_IOMUXC, usdhc_data_pin_settings);
                /* No break here, the following is aslo required. */
                // break;
            case kMMC_DataBusWidth1bit:
            default:
                IOMUXC_SetPinMux(BOARD_USDHC0_CMD_IOMUXC);
                IOMUXC_SetPinMux(BOARD_USDHC0_CLK_IOMUXC);
                IOMUXC_SetPinMux(BOARD_USDHC0_DATA0_IOMUXC);
                IOMUXC_SetPinConfig(BOARD_USDHC0_CMD_IOMUXC, usdhc_cmd_pin_settings);
                IOMUXC_SetPinConfig(BOARD_USDHC0_CLK_IOMUXC, usdhc_clk_pin_settings);
                IOMUXC_SetPinConfig(BOARD_USDHC0_DATA0_IOMUXC, usdhc_data_pin_settings);
        }
    }
}

status_t get_mmc_default_configuration(mmc_card_t *card)
{
    status_t status = kStatus_Fail;
    return status;
}

void sd_pinmux_config(USDHC_Type *base, sd_data_bus_width_t busWidth)
{
    SDMMC_PRINTF("Bootloader: %s, sd pin mux init, base = %x, bus width = %x.", __func__, (uint32_t)base, busWidth);

    if (base == BOARD_USDHC0_BASEADDR)
    {
        switch (busWidth)
        {
            case kSD_DataBusWidth4Bit:
                IOMUXC_SetPinMux(BOARD_USDHC0_DATA1_IOMUXC);
                IOMUXC_SetPinMux(BOARD_USDHC0_DATA2_IOMUXC);
                IOMUXC_SetPinMux(BOARD_USDHC0_DATA3_IOMUXC);
                IOMUXC_SetPinConfig(BOARD_USDHC0_DATA1_IOMUXC, usdhc_data_pin_settings);
                IOMUXC_SetPinConfig(BOARD_USDHC0_DATA2_IOMUXC, usdhc_data_pin_settings);
                IOMUXC_SetPinConfig(BOARD_USDHC0_DATA3_IOMUXC, usdhc_data_pin_settings);
                /* No break here, the following is aslo required. */
                // break;
            case kSD_DataBusWidth1Bit:
            default:
                IOMUXC_SetPinMux(BOARD_USDHC0_CMD_IOMUXC);
                IOMUXC_SetPinMux(BOARD_USDHC0_CLK_IOMUXC);
                IOMUXC_SetPinMux(BOARD_USDHC0_DATA0_IOMUXC);
                IOMUXC_SetPinConfig(BOARD_USDHC0_CMD_IOMUXC, usdhc_cmd_pin_settings);
                IOMUXC_SetPinConfig(BOARD_USDHC0_CLK_IOMUXC, usdhc_clk_pin_settings);
                IOMUXC_SetPinConfig(BOARD_USDHC0_DATA0_IOMUXC, usdhc_data_pin_settings);
        }
        if (busWidth == kSD_DataBusWidth1Bit)
        {
            /*
             * Note: Pull-down on DATA3 pin is enabled by default. Disable it to let SD Card enter the SD mode.
             */
            IOMUXC_SetPinConfig(BOARD_USDHC0_DATA3_IOMUXC, usdhc_data_pin_nopull);
        }
    }
}

status_t get_sd_default_configuration(sd_card_t *card)
{
    status_t status = kStatus_Fail;
    return status;
}

////////////////////////////////////////////////////////////////////////////////
// EOF
////////////////////////////////////////////////////////////////////////////////
