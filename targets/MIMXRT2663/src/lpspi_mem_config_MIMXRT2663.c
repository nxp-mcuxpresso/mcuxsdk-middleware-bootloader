/*
 * Copyright 2021, 2025 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "fsl_clock_boot.h"
#include "bootloader_common.h"
#include "fsl_iomuxc.h"
#include "fsl_lpspi.h"
#include "fusemap.h"
#include "peripherals_pinmux.h"
#include "spi_nor_eeprom_memory.h"

#if FSL_FEATURE_SOC_GPIO_COUNT
#include "fsl_gpio_boot.h"
#elif FSL_FEATURE_SOC_IGPIO_COUNT
#include "fsl_gpio.h"
#elif FSL_FEATURE_SOC_RGPIO_COUNT
#include "fsl_rgpio.h"
#endif
#if FSL_FEATURE_SOC_PORT_COUNT
#include "fsl_port.h"
#endif

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define RECOVERY_SPI_CLOCK_DEFAULT_FREQUENCY (10 * 1000)
#define RECOVERY_SPI_CLOCK_SOURCE (kCLOCK_SysPll2Out)
#define RECOVERY_SPI_CLOCK_SOURCE_MUX (3)
/*******************************************************************************
 * Prototypes
 ******************************************************************************/
void spi_pcs_pin_control(uint32_t instance, uint8_t pcsx, bool isSelected);
void spi_clock_config(uint32_t instance, spi_clock_mode_t clockMode);
void spi_iomux_config(spi_nor_eeprom_peripheral_config_t *config);

/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * Code
 ******************************************************************************/
//!@brief Control pin for LPSPI Peripheral
void spi_pcs_pin_control(uint32_t instance, uint8_t pcsx, bool isSelected)
{
    uint32_t pcsPinNumber;
    GPIO_Type *gpioBase = NULL;
    switch (instance)
    {
        case 0:
            pcsPinNumber = LPSPI0_MASTER_PCS0_GPIO_PIN_IDX;
            gpioBase = LPSPI0_MASTER_PCS0_GPIO;
            break;
        case 1:
            pcsPinNumber = LPSPI1_MASTER_PCS0_GPIO_PIN_IDX;
            gpioBase = LPSPI1_MASTER_PCS0_GPIO;
            break;
        case 2:
            pcsPinNumber = LPSPI2_MASTER_PCS0_GPIO_PIN_IDX;
            gpioBase = LPSPI2_MASTER_PCS0_GPIO;
            break;
        case 3:
            pcsPinNumber = LPSPI3_MASTER_PCS0_GPIO_PIN_IDX;
            gpioBase = LPSPI3_MASTER_PCS0_GPIO;
            break;
        case 4:
            pcsPinNumber = LPSPI4_MASTER_PCS0_GPIO_PIN_IDX;
            gpioBase = LPSPI4_MASTER_PCS0_GPIO;
            break;
            //        case 5:
            //            pcsPinNumber = RECOVERY_SPI5_PCS0_GPIO_PIN_NUM;
            //            gpioBase = RECOVERY_SPI5_PCS0_GPIO_BASE;
            //            break;
        default:
            return;
    }

    GPIO_WritePinOutput(gpioBase, pcsPinNumber, !isSelected);
}

//!@brief Configure clock for LPSPI peripheral
void spi_clock_config(uint32_t instance, spi_clock_mode_t clockMode)
{
#if RTL_LPSPI_REC_TEST
    const uint32_t clk_root_index_lut[] = //!< instance-to-index LUT
        {
            CLK_GROUP_OFFSET(kCLOCK_MAIN_LPSPI0_FCLK), CLK_GROUP_OFFSET(kCLOCK_MAIN_LPSPI1_FCLK),
            CLK_GROUP_OFFSET(kCLOCK_MAIN_LPSPI2_FCLK), CLK_GROUP_OFFSET(kCLOCK_MAIN_LPSPI3_FCLK),
            CLK_GROUP_OFFSET(kCLOCK_MAIN_LPSPI4_FCLK),
        };

    if ((instance >= 0u) && (instance <= 4u))
    {
        if (clockMode == kSpiClockMode_Spi)
        {
            // use the FRO192M as the clock source and set the div with 3, then LPSPI clock input use the 64M
            MAIN__CCM->CLOCK_ROOT[clk_root_index_lut[instance]].SLICE_CONTROL =
                (MAIN__CCM->CLOCK_ROOT[clk_root_index_lut[instance]].SLICE_CONTROL & ~CCM_SLICE_CONTROL_MUX_MASK) |
                CCM_SLICE_CONTROL_MUX(2);
            MAIN__CCM->CLOCK_ROOT[clk_root_index_lut[instance]].SLICE_CONTROL =
                (MAIN__CCM->CLOCK_ROOT[clk_root_index_lut[instance]].SLICE_CONTROL & ~CCM_SLICE_CONTROL_DIV_MASK) |
                CCM_SLICE_CONTROL_DIV(2);
        }
        else
        {
            MAIN__CCM->CLOCK_ROOT[clk_root_index_lut[instance]].SLICE_CONTROL = 0;
        }
    }
#endif
}

//!@brief Configure IOMUX for LPSPI Peripheral
void spi_iomux_config(spi_nor_eeprom_peripheral_config_t *config)
{
#if 1
    switch (config->spiIndex)
    {
        case 0:
        {
#if defined(BL_FEATURE_RECOVERY_MULTIBIT_BOOT) && BL_FEATURE_RECOVERY_MULTIBIT_BOOT
            /* LPSPI0_PCS2 (SIO2)*/
            LPSPI0_MASTER_PCS2_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI0_MASTER_PCS2_MUX_VAL_IPU : LPSPI0_MASTER_PCS2_MUX_VAL;
            LPSPI0_MASTER_PCS3_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI0_MASTER_PCS3_MUX_VAL_IPU : LPSPI0_MASTER_PCS3_MUX_VAL;
            LPSPI0_MASTER_PCS2_DAISY_REG = LPSPI0_MASTER_DAISY_VAL;
            LPSPI0_MASTER_PCS3_DAISY_REG = LPSPI0_MASTER_DAISY_VAL;
            LPSPI0_MASTER_SDO_DAISY_REG = LPSPI0_MASTER_DAISY_VAL;
            LPSPI0_MASTER_CLK_DAISY_REG = LPSPI0_MASTER_DAISY_VAL;
#endif // BL_FEATURE_RECOVERY_MULTIBIT_BOOT
            LPSPI0_MASTER_SCK_MUX_REG = LPSPI0_MASTER_SCK_MUX_VAL;
            LPSPI0_MASTER_SDI_MUX_REG = LPSPI0_MASTER_SIN_MUX_VAL;
            LPSPI0_MASTER_SDO_MUX_REG = LPSPI0_MASTER_SDO_MUX_VAL;
            LPSPI0_MASTER_PCS0_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI0_MASTER_PCS0_MUX_VAL_IPU : LPSPI0_MASTER_PCS0_MUX_VAL;
            LPSPI0_MASTER_SDI_DAISY_REG = LPSPI0_MASTER_DAISY_VAL;
            /* Set PCS pin direction as general-purpose output */
            LPSPI0_MASTER_PCS0_GPIO->PDDR |= (1u << LPSPI0_MASTER_PCS0_GPIO_PIN_IDX);
            /* Set PCS pin output as logic 1 */
            LPSPI0_MASTER_PCS0_GPIO->PSOR = (1u << LPSPI0_MASTER_PCS0_GPIO_PIN_IDX);
            break;
        }
        case 1:
        {
#if defined(BL_FEATURE_RECOVERY_MULTIBIT_BOOT) && BL_FEATURE_RECOVERY_MULTIBIT_BOOT
            /* LPSPI1_PCS2 (SIO2)*/
            LPSPI1_MASTER_PCS2_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI1_MASTER_PCS2_MUX_VAL_IPU : LPSPI1_MASTER_PCS2_MUX_VAL;
            LPSPI1_MASTER_PCS3_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI1_MASTER_PCS3_MUX_VAL_IPU : LPSPI1_MASTER_PCS3_MUX_VAL;
            LPSPI1_MASTER_PCS2_DAISY_REG = LPSPI1_MASTER_DAISY_VAL;
            LPSPI1_MASTER_PCS3_DAISY_REG = LPSPI1_MASTER_DAISY_VAL;
            LPSPI1_MASTER_SDO_DAISY_REG = LPSPI1_MASTER_DAISY_VAL;
#endif // BL_FEATURE_RECOVERY_MULTIBIT_BOOT
            LPSPI1_MASTER_SCK_MUX_REG = LPSPI1_MASTER_SCK_MUX_VAL;
            LPSPI1_MASTER_SDI_MUX_REG = LPSPI1_MASTER_SIN_MUX_VAL;
            LPSPI1_MASTER_SDO_MUX_REG = LPSPI1_MASTER_SDO_MUX_VAL;
            LPSPI1_MASTER_PCS0_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI1_MASTER_PCS0_MUX_VAL_IPU : LPSPI1_MASTER_PCS0_MUX_VAL;
            /* Set daisy select the valid lpspi pin for the current lpspi instance */
            LPSPI1_MASTER_SDI_DAISY_REG = LPSPI1_MASTER_DAISY_VAL;
            /* Set PCS pin direction as general-purpose output */
            LPSPI1_MASTER_PCS0_GPIO->PDDR |= (1u << LPSPI1_MASTER_PCS0_GPIO_PIN_IDX);
            /* Set PCS pin output as logic 1 */
            LPSPI1_MASTER_PCS0_GPIO->PSOR = (1u << LPSPI1_MASTER_PCS0_GPIO_PIN_IDX);
            break;
        }
        break;
        case 2:
        {
#if defined(BL_FEATURE_RECOVERY_MULTIBIT_BOOT) && BL_FEATURE_RECOVERY_MULTIBIT_BOOT
            /* LPSPI2_PCS2 (SIO2)*/
            LPSPI2_MASTER_PCS2_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI2_MASTER_PCS2_MUX_VAL_IPU : LPSPI2_MASTER_PCS2_MUX_VAL;
            LPSPI2_MASTER_PCS3_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI2_MASTER_PCS3_MUX_VAL_IPU : LPSPI2_MASTER_PCS3_MUX_VAL;
            LPSPI2_MASTER_PCS2_DAISY_REG = LPSPI2_MASTER_DAISY_VAL;
            LPSPI2_MASTER_PCS3_DAISY_REG = LPSPI2_MASTER_DAISY_VAL;
            LPSPI2_MASTER_SDO_DAISY_REG = LPSPI2_MASTER_DAISY_VAL;
#endif // BL_FEATURE_RECOVERY_MULTIBIT_BOOT
            LPSPI2_MASTER_SCK_MUX_REG = LPSPI2_MASTER_SCK_MUX_VAL;
            LPSPI2_MASTER_SDI_MUX_REG = LPSPI2_MASTER_SIN_MUX_VAL;
            LPSPI2_MASTER_SDO_MUX_REG = LPSPI2_MASTER_SDO_MUX_VAL;
            LPSPI2_MASTER_PCS0_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI2_MASTER_PCS0_MUX_VAL_IPU : LPSPI2_MASTER_PCS0_MUX_VAL;
            /* Set daisy select the valid lpspi pin for the current lpspi instance */
            LPSPI2_MASTER_SDI_DAISY_REG = LPSPI2_MASTER_DAISY_VAL;
            /* Set PCS pin direction as general-purpose output */
            LPSPI2_MASTER_PCS0_GPIO->PDDR |= (1u << LPSPI2_MASTER_PCS0_GPIO_PIN_IDX);
            /* Set PCS pin output as logic 1 */
            LPSPI2_MASTER_PCS0_GPIO->PSOR = (1u << LPSPI2_MASTER_PCS0_GPIO_PIN_IDX);
            break;
        }
        break;
        case 3:
        {
#if defined(BL_FEATURE_RECOVERY_MULTIBIT_BOOT) && BL_FEATURE_RECOVERY_MULTIBIT_BOOT
            /* LPSPI3_PCS2 (SIO2)*/
            LPSPI3_MASTER_PCS2_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI3_MASTER_PCS2_MUX_VAL_IPU : LPSPI3_MASTER_PCS2_MUX_VAL;
            LPSPI3_MASTER_PCS3_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI3_MASTER_PCS3_MUX_VAL_IPU : LPSPI3_MASTER_PCS3_MUX_VAL;
            LPSPI3_MASTER_PCS2_DAISY_REG = LPSPI3_MASTER_DAISY_VAL;
            LPSPI3_MASTER_PCS3_DAISY_REG = LPSPI3_MASTER_DAISY_VAL;
            LPSPI3_MASTER_SDO_DAISY_REG = LPSPI3_MASTER_DAISY_VAL;
#endif // BL_FEATURE_RECOVERY_MULTIBIT_BOOT
            LPSPI3_MASTER_SCK_MUX_REG = LPSPI3_MASTER_SCK_MUX_VAL;
            LPSPI3_MASTER_SDI_MUX_REG = LPSPI3_MASTER_SIN_MUX_VAL;
            LPSPI3_MASTER_SDO_MUX_REG = LPSPI3_MASTER_SDO_MUX_VAL;
            LPSPI3_MASTER_PCS0_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI3_MASTER_PCS0_MUX_VAL_IPU : LPSPI3_MASTER_PCS0_MUX_VAL;
            /* Set daisy select the valid lpspi pin for the current lpspi instance */
            LPSPI3_MASTER_SDI_DAISY_REG = LPSPI3_MASTER_DAISY_VAL;
            /* Set PCS pin direction as general-purpose output */
            LPSPI3_MASTER_PCS0_GPIO->PDDR |= (1u << LPSPI3_MASTER_PCS0_GPIO_PIN_IDX);
            /* Set PCS pin output as logic 1 */
            LPSPI3_MASTER_PCS0_GPIO->PSOR = (1u << LPSPI3_MASTER_PCS0_GPIO_PIN_IDX);
            break;
        }
        case 4:
        {
#if defined(BL_FEATURE_RECOVERY_MULTIBIT_BOOT) && BL_FEATURE_RECOVERY_MULTIBIT_BOOT
            /* LPSPI4_PCS2 (SIO2)*/
            LPSPI4_MASTER_PCS2_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI4_MASTER_PCS2_MUX_VAL_IPU : LPSPI4_MASTER_PCS2_MUX_VAL;
            LPSPI4_MASTER_PCS3_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI4_MASTER_PCS3_MUX_VAL_IPU : LPSPI4_MASTER_PCS3_MUX_VAL;
            LPSPI4_MASTER_PCS2_DAISY_REG = LPSPI4_MASTER_DAISY_VAL;
            LPSPI4_MASTER_PCS3_DAISY_REG = LPSPI4_MASTER_DAISY_VAL;
            LPSPI4_MASTER_SDO_DAISY_REG = LPSPI4_MASTER_DAISY_VAL;
#endif // BL_FEATURE_RECOVERY_MULTIBIT_BOOT
            LPSPI4_MASTER_SCK_MUX_REG = LPSPI4_MASTER_SCK_MUX_VAL;
            LPSPI4_MASTER_SDI_MUX_REG = LPSPI4_MASTER_SIN_MUX_VAL;
            LPSPI4_MASTER_SDO_MUX_REG = LPSPI4_MASTER_SDO_MUX_VAL;
            LPSPI4_MASTER_PCS0_MUX_REG =
                FUSE_SPI_INTERN_PULL_VALUE ? LPSPI4_MASTER_PCS0_MUX_VAL_IPU : LPSPI4_MASTER_PCS0_MUX_VAL;
            /* Set daisy select the valid lpspi pin for the current lpspi instance */
            LPSPI4_MASTER_SDI_DAISY_REG = LPSPI4_MASTER_DAISY_VAL;
            /* Set PCS pin direction as general-purpose output */
            LPSPI4_MASTER_PCS0_GPIO->PDDR |= (1u << LPSPI4_MASTER_PCS0_GPIO_PIN_IDX);
            /* Set PCS pin output as logic 1 */
            LPSPI4_MASTER_PCS0_GPIO->PSOR = (1u << LPSPI4_MASTER_PCS0_GPIO_PIN_IDX);
            break;
        }
        default:
            break;
    }
#endif
}
