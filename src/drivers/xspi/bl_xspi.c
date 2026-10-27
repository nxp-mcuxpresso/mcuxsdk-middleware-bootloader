/*
 * Copyright 2023-2025 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <assert.h>
#include <stdbool.h>

#include "bl_xspi.h"
#include "bootloader.h"
#include "fsl_device_registers.h"
#include "microseconds.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define XSPI_LUT_KEY_VAL (0x5AF05AF0UL) //!< xSpi Unlock/Lock Key
#define XSPI_WAIT_TIMEOUT (300000UL)    //!< xSPI timeout value
#define XSPI_DLLCR_SLVOFFSET_DEFAULT (3UL)

#define FREQ_1MHz (1000000UL)
#define FREQ_1KHz (1000UL)
#define XSPI_FREQ_1GHz (1000UL * FREQ_1MHz)
#define XSPI_FREQ_60MHz (60UL * FREQ_1MHz)
#define XSPI_FREQ_80MHz (80UL * FREQ_1MHz)
#define XSPI_FREQ_100MHz (100UL * FREQ_1MHz)
#define XSPI_FREQ_120MHz (120UL * FREQ_1MHz)
#define XSPI_FREQ_133MHz (133UL * FREQ_1MHz)

#define CMD_LUT_FOR_IP_CMD 1U //!< LUT sequence id for IP command

/*******************************************************************************
 * Local variables
 ******************************************************************************/
static XSPI_Type *const g_xSpiInstances[] = XSPI_BASE_PTRS;

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
//!@brief Reset internal logical of xSpi
static void xspi_swreset(XSPI_Type *base);
//!@brief Unlock LUT
static void xspi_unlock_lut(XSPI_Type *base);
//!@brief Lock LUT
static void xspi_lock_lut(XSPI_Type *base);
//!@brief Clear IP TXFIFO
static void xspi_clear_ip_txfifo(XSPI_Type *base);
//!@brief Clear IP RXFIO
static void xspi_clear_ip_rxfifo(XSPI_Type *base);
//!@brief Wait Until xSpi IP is idle
static status_t xspi_wait_until_ip_idle(XSPI_Type *base);
//!@brief Get xSpi instance
static XSPI_Type *xspi_get_module_base(uint32_t instance);
//!@brief Clear xSpi error status
static void xspi_clear_error_status(XSPI_Type *base);
//!@brief Configure XSPI FLASH control related registers
static status_t xspi_config_flash_control_registers(uint32_t instance, XSPI_Type *base, xspi_mem_config_t *config);
//!@brief Find the LUT write size
static uint32_t get_data_size_from_lut(XSPI_Type *base, uint32_t seqId);
//! @brief Set the command via XSPI
static status_t xspi_xfer_cmd(uint32_t instance, xspi_xfer_t *xfer);
//!@brief Check whether the PSRAM x16 mode is enabled or not
bool xspi_is_x16_psram_enable(xspi_mem_config_t *config);

//!@brief Get interval ticks based on provided interval in terms of nano-seconds, frequency and unit
status_t xspi_get_ticks(uint32_t *ticks, uint32_t intervalNs, uint32_t freq, uint32_t unit);
#if XSPI_FEATURE_HAS_PARALLEL_MODE
//!@brief Extract received data under parallel mode
static status_t xspi_extract_parallel_data(uint32_t *dst0, uint32_t *dst1, uint32_t *src, uint32_t length);
#endif // XSPI_FEATURE_HAS_PARALLEL_MODE

//!@brief Configure Device workmode via xSpi
static status_t xspi_device_workmode_config(uint32_t instance, xspi_mem_config_t *config, uint32_t baseAddr);
static status_t xspi_device_workmode_config_all_chips(uint32_t instance, xspi_mem_config_t *config);
//!@brief Configure Device registers via xSpi
static status_t xspi_device_cmd_config(uint32_t instance, xspi_mem_config_t *config, uint32_t baseAddr);
static status_t xspi_device_cmd_config_all_chips(uint32_t instance, xspi_mem_config_t *config);
static status_t xspi_config_ahb_buffers(XSPI_Type *base, xspi_mem_config_t *config);

/*******************************************************************************
 * Codes
 ******************************************************************************/

//!@brief Perform XSPI Software Reset
static void xspi_swreset(XSPI_Type *base)
{
    SET_BITMASK(base->MCR, XSPI_MCR_SWRSTSD_MASK | XSPI_MCR_SWRSTHD_MASK | XSPI_MCR_IPS_TG_RST_MASK);
    SET_BITMASK(base->IPEDCTRL, XSPI_IPEDCTRL_IPED_SWRESET_MASK);

    xspi_sw_delay_us(2);

    CLR_BITMASK(base->MCR, XSPI_MCR_SWRSTSD_MASK | XSPI_MCR_SWRSTHD_MASK | XSPI_MCR_IPS_TG_RST_MASK);
    CLR_BITMASK(base->IPEDCTRL, XSPI_IPEDCTRL_IPED_SWRESET_MASK);
}

//! @brief Unlock the LUT write
static void xspi_unlock_lut(XSPI_Type *base)
{
    base->LUTKEY = XSPI_LUT_KEY_VAL;
    base->LCKCR = 0x02UL;
}

//! @brief Lock the LUT write
static void xspi_lock_lut(XSPI_Type *base)
{
    base->LUTKEY = XSPI_LUT_KEY_VAL;
    base->LCKCR = 0x01UL;
}

//!@brief Check whether the XSPI will be working in parallel mode
bool xspi_is_parallel_mode(xspi_mem_config_t *config)
{
#if defined(XSPI_FEATURE_HAS_PARALLEL_MODE) && (XSPI_FEATURE_HAS_PARALLEL_MODE > 0)
    bool result = IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_ParallelEnable);
#else
    bool result = false;
#endif
    return result;
}

//!@brief Check whether the Pad setting overriding feature is enabled or not
bool xspi_is_padsetting_override_enable(xspi_mem_config_t *config)
{
    bool result = IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_PadSettingOverrideEnable);

    return result;
}

//!@brief Check whether the xSpi Differential clock is enabled or not
bool xspi_is_differential_clock_enable(xspi_mem_config_t *config)
{
    bool result = IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_DiffClkEnable);

    return result;
}

//!@brief Check whether the WordAddress feature will be enabled or not
bool xspi_is_word_addressable(xspi_mem_config_t *config)
{
    bool result = IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_WordAddressableEnable);

    return result;
}

//!@brief Check whether the DDR mode will be enabled or not
bool xspi_is_ddr_mode_enable(xspi_mem_config_t *config)
{
    bool result = IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_DdrModeEnable);

    return result;
}

//!@brief Check whether the PSRAM x16 mode is enabled or not
bool xspi_is_x16_psram_enable(xspi_mem_config_t *config)
{
    bool result = IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_X16Enable);

    return result;
}

//!@brief Check whether the Byte swap mode is enabled or not
bool xspi_is_byte_swap_enable(xspi_mem_config_t *config)
{
    bool result = IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_ByteSwap);

    return result;
}

//!@brief Check whether the 32bit address mode is enabled or not
bool xspi_is_32bit_address_enable(xspi_mem_config_t *config)
{
    bool result = IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_32BitAddressEnable);

    return result;
}

//!@brief Check whether the FORCE_A10 mode is enabled or not
bool xspi_is_x16_force_a10_enable(xspi_mem_config_t *config)
{
    bool result = IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_X16ForceA10);

    return result;
}

//!@brief Check whether the dqs aligned with data in SDR mode is enabled or not
bool xspi_is_dqs_aligned_sdr_enable(xspi_mem_config_t *config)
{
    bool result = IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_DqsAlignedSdr);

    return result;
}

static status_t xspi_wait_busy(const volatile uint32_t *reg, uint32_t mask)
{
    status_t status = kStatus_Fail;
    uint32_t timeout = XSPI_WAIT_TIMEOUT;

    while (IS_BITMASK_SET(*reg, mask) && --timeout)
    {
    }

    if (timeout < 1)
    {
        status = kStatus_Timeout;
    }
    else
    {
        status = kStatus_Success;
    }

    return status;
}

static status_t xspi_wait_ready(const volatile uint32_t *reg, uint32_t mask)
{
    status_t status = kStatus_Fail;
    uint32_t timeout = XSPI_WAIT_TIMEOUT;

    while (!IS_BITMASK_SET(*reg, mask) && --timeout)
    {
    }

    if (timeout < 1)
    {
        status = kStatus_Timeout;
    }
    else
    {
        status = kStatus_Success;
    }

    return status;
}

//!@brief Make DLLA in bypass mode
static status_t xspi_dllcra_bypass(uint32_t instance, xspi_mem_config_t *config, uint32_t dllmask)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if (base == NULL)
        {
            break;
        }

        uint32_t dllcra = XSPI_DLLCR_SLV_EN_MASK;
        base->DLLCR[0] = dllcra;

        // FREQEN, SLV_FINE_OFFSET and SLV_DLY_COARSE settings are supported
        dllmask &= ~(XSPI_DLLCR_DLLEN_MASK | XSPI_DLLCR_SLV_UPD_MASK);
        dllcra |= dllmask;
        base->DLLCR[0] = dllcra;

        // Make sure bypass bit is set
        SET_BITMASK(dllcra, XSPI_DLLCR_SLV_DLL_BYPASS_MASK);
        base->DLLCR[0] = dllcra;

        // Load value in the slave delay chain
        SET_BITMASK(dllcra, XSPI_DLLCR_SLV_UPD_MASK);
        base->DLLCR[0] = dllcra;

        status = xspi_wait_ready(&base->DLLSR, XSPI_DLLSR_SLVA_LOCK_MASK);
        if (status != kStatus_Success)
        {
            break;
        }

        CLR_BITMASK(dllcra, XSPI_DLLCR_SLV_UPD_MASK);
        base->DLLCR[0] = dllcra;
    } while (false);

    return status;
}

//!@brief Make DLLA in auto mode
static status_t xspi_dllcra_auto(uint32_t instance, xspi_mem_config_t *config, uint32_t dllmask)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if (base == NULL)
        {
            break;
        }

        uint32_t dllcra = XSPI_DLLCR_SLV_EN_MASK;
        base->DLLCR[0] = dllcra;

        // FREQEN, SLV_FINE_OFFSET and SLV_DLY_OFFSET settings are supported
        dllmask &= ~(XSPI_DLLCR_DLLEN_MASK | XSPI_DLLCR_SLV_UPD_MASK);
        dllcra |= dllmask;
        base->DLLCR[0] = dllcra;

        // Make sure auto_update_en bit is set
        SET_BITMASK(dllcra, XSPI_DLLCR_SLAVE_AUTO_UPDT_MASK);
        base->DLLCR[0] = dllcra;

        // Make sure bypass bit is not set
        CLR_BITMASK(dllcra, XSPI_DLLCR_SLV_DLL_BYPASS_MASK);
        base->DLLCR[0] = dllcra;

        if (dllcra & XSPI_DLLCR_SLV_DLY_OFFSET_MASK)
        {
            // Update slave delay chain
            SET_BITMASK(dllcra, XSPI_DLLCR_SLV_UPD_MASK);
            base->DLLCR[0] = dllcra;
        }

        // Enalbe DLL
        SET_BITMASK(dllcra, XSPI_DLLCR_DLLEN_MASK);
        base->DLLCR[0] = dllcra;

        CLR_BITMASK(dllcra, XSPI_DLLCR_SLV_UPD_MASK);
        base->DLLCR[0] = dllcra;

        status = xspi_wait_ready(&base->DLLSR, XSPI_DLLSR_DLLA_LOCK_MASK | XSPI_DLLSR_SLVA_LOCK_MASK);
        if (status != kStatus_Success)
        {
            break;
        }

    } while (false);

    return status;
}

status_t xspi_set_dlla_work_mode(uint32_t instance, xspi_mem_config_t *config, uint32_t dllmask)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        uint32_t slvEn = dllmask & XSPI_DLLCR_SLV_EN_MASK;
        uint32_t bypass = dllmask & XSPI_DLLCR_SLV_DLL_BYPASS_MASK;
        uint32_t atuoUpd = dllmask & XSPI_DLLCR_SLAVE_AUTO_UPDT_MASK;

        // bypass mode
        if (slvEn && bypass && !atuoUpd)
        {
            status = xspi_dllcra_bypass(instance, config, dllmask);
        }
        // auto mode
        else if (slvEn && !bypass && atuoUpd)
        {
            status = xspi_dllcra_auto(instance, config, dllmask);
        }
        else
        {
            debug_printf("Bootloader: %s, Faild to set dlla work mode.\n", __func__);
            break;
        }
    } while (false);

    return status;
}

//!@brief Get coarse delay
static uint32_t get_dll_coarse_delay(uint32_t instance, xspi_mem_config_t *config)
{
    uint32_t coarseDelay = 0U;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if (base == NULL)
        {
            break;
        }

        uint32_t dataValidTimeH = config->dataValidTime[0].delay_cells;
        uint32_t dataValidTimeL = config->dataValidTime[0].time_100ps;
        uint32_t tap =
            ((base->SMPR & XSPI_SMPR_DLLFSMPFA_MASK) >> XSPI_SMPR_DLLFSMPFA_SHIFT) + 1U + XSPI_DLLCR_SLVOFFSET_DEFAULT;

        // Convert the data valid time to n ps.
        uint32_t temp = dataValidTimeL * 100UL;
        if (dataValidTimeH < 1)
        {
            if (temp < 1)
            {
                uint32_t maxFreq;
                xspi_get_max_supported_freq(instance, &maxFreq, 0U);

                coarseDelay = XSPI_FREQ_1GHz / maxFreq / 2U * 1000U / (kxSpiHighdllDelayCellUnit_Min * tap) + 1;
            }
            else
            {
                coarseDelay = temp / (kxSpiHighdllDelayCellUnit_Min * tap);
                if (coarseDelay * (kxSpiHighdllDelayCellUnit_Min * tap) < temp)
                {
                    coarseDelay++;
                }
            }
        }
        else
        {
            coarseDelay = dataValidTimeH;
        }

        // Calculate maximum dll value;
        temp = (XSPI_DLLCR_SLV_DLY_COARSE_MASK >> XSPI_DLLCR_SLV_DLY_COARSE_SHIFT);
        if (coarseDelay > temp)
        {
            coarseDelay = temp;
        }

        coarseDelay = xspi_is_ddr_mode_enable(config) ? (coarseDelay / 2U) : coarseDelay;

    } while (false);

    return coarseDelay;
}

static uint32_t get_dll_slave_offset(uint32_t instance, xspi_mem_config_t *config, uint32_t freq)
{
    uint32_t slaveOffset = 0;

    // slaveOffset = ((tCLQV + tSU) - tCL/2) / (tCL / 16U) - tap
    if (freq >= XSPI_FREQ_133MHz)
    {
        slaveOffset = 6U;
    }
    else if (freq >= XSPI_FREQ_120MHz)
    {
        slaveOffset = 5U;
    }
    else if (freq >= XSPI_FREQ_100MHz)
    {
        slaveOffset = 2U;
    }
    else
    {
        slaveOffset = 0U;
    }

    return slaveOffset;
}

//!@brief Get default DLLCR value for internal loopback DQS
static void get_dllcr_default_config_for_internal_dqs(uint32_t instance, xspi_mem_config_t *config, uint32_t *dllcr)
{
    uint32_t coarseDelay = get_dll_coarse_delay(instance, config);

    *dllcr = XSPI_DLLCR_FREQEN_MASK | XSPI_DLLCR_SLV_EN_MASK | XSPI_DLLCR_SLV_DLY_COARSE(coarseDelay) |
             XSPI_DLLCR_SLV_DLY_OFFSET(XSPI_DLLCR_SLVOFFSET_DEFAULT) | XSPI_DLLCR_SLV_DLL_BYPASS_MASK;
}

//!@brief Get default DLLCR value for DQS pad loopback
static void get_dllcr_default_config_for_dqs_pad_loopback(uint32_t instance,
                                                          xspi_mem_config_t *config,
                                                          uint32_t freq,
                                                          uint32_t *dllcr)
{
    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if (base == NULL)
        {
            break;
        }

        // Enable Low DLL
        if ((freq >= XSPI_FREQ_60MHz) && (freq <= XSPI_FREQ_133MHz))
        {
            uint32_t slaveOffset = get_dll_slave_offset(instance, config, freq);
            *dllcr = XSPI_DLLCR_DLLEN_MASK | XSPI_DLLCR_SLV_EN_MASK | XSPI_DLLCR_SLAVE_AUTO_UPDT_MASK |
                     XSPI_DLLCR_DLL_REFCNTR(2U) | XSPI_DLLCR_DLLRES(4U) | XSPI_DLLCR_SLV_DLY_OFFSET(slaveOffset) |
                     XSPI_DLLCR_DLL_CDL8_MASK;
        }
        // Bypass mode, use same setting as internal loopback DQS
        else
        {
            get_dllcr_default_config_for_internal_dqs(instance, config, dllcr);
        }

    } while (false);
}

//!@brief Get default DLLCR value for external input DQS
static void get_dllcr_default_config_for_external_dqs(uint32_t instance,
                                                      xspi_mem_config_t *config,
                                                      uint32_t freq,
                                                      uint32_t *dllcr)
{
    // Bypass mode
    if (freq < XSPI_FREQ_60MHz)
    {
        uint32_t coarseDelay = get_dll_coarse_delay(instance, config);

        *dllcr = XSPI_DLLCR_FREQEN_MASK | XSPI_DLLCR_SLV_EN_MASK | XSPI_DLLCR_SLV_DLY_COARSE(coarseDelay) |
                 XSPI_DLLCR_SLV_DLY_OFFSET(XSPI_DLLCR_SLVOFFSET_DEFAULT) | XSPI_DLLCR_SLV_DLL_BYPASS_MASK;
    }
    // Enable Low DLL
    else if (freq <= XSPI_FREQ_133MHz)
    {
        *dllcr = XSPI_DLLCR_SLV_EN_MASK | XSPI_DLLCR_SLAVE_AUTO_UPDT_MASK | XSPI_DLLCR_DLLEN_MASK |
                 XSPI_DLLCR_DLL_REFCNTR(2U) | XSPI_DLLCR_DLLRES(4U) | XSPI_DLLCR_DLL_CDL8_MASK;
    }
    // Enable High DLL
    else
    {
        *dllcr = XSPI_DLLCR_FREQEN_MASK | XSPI_DLLCR_SLV_EN_MASK | XSPI_DLLCR_SLAVE_AUTO_UPDT_MASK |
                 XSPI_DLLCR_DLLEN_MASK | XSPI_DLLCR_DLL_REFCNTR(2U) | XSPI_DLLCR_DLLRES(4U) | XSPI_DLLCR_DLL_CDL8_MASK;
        ;
    }
}

//!@brief Configure DLL register
status_t xspi_configure_dll(uint32_t instance, xspi_mem_config_t *config)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        uint32_t xSpiDll = 0;

        if ((base == NULL) || (config == NULL) ||
            (config->readSampleClkSrc > kxSpiReadSampleClk_ExternalInputFromDqsPad))
        {
            break;
        }

        status = xspi_wait_until_ip_idle(base);
        if (status != kStatus_Success)
        {
            break;
        }

        uint32_t freq = 0;
        status = xspi_get_clock(instance, kxSpiClock_SerialRootClock, &freq);
        if (status != kStatus_Success)
        {
            break;
        }

        switch (config->readSampleClkSrc)
        {
            case kxSpiReadSampleClk_LoopbackInternally:
            case kxSpiReadSampleClk_LoopbackFromDummyPad:
                get_dllcr_default_config_for_internal_dqs(instance, config, &xSpiDll);
                break;
            case kxSpiReadSampleClk_LoopbackFromDqsPad:
                get_dllcr_default_config_for_dqs_pad_loopback(instance, config, freq, &xSpiDll);
                break;
            case kxSpiReadSampleClk_ExternalInputFromDqsPad:
                get_dllcr_default_config_for_external_dqs(instance, config, freq, &xSpiDll);
                break;
            default:
                // Never reach here
                break;
        }

        // Override the DLLCR setting by customizable value
        xSpiDll = (config->dllCrVal != 0UL) ? config->dllCrVal : xSpiDll;

        // Enforce bypass mode if freq less than 60MHz
        if ((xSpiDll & XSPI_DLLCR_SLAVE_AUTO_UPDT_MASK) && (freq < XSPI_FREQ_60MHz))
        {
            CLR_BITMASK(xSpiDll, XSPI_DLLCR_SLAVE_AUTO_UPDT_MASK);
            SET_BITMASK(xSpiDll, XSPI_DLLCR_SLV_DLL_BYPASS_MASK);
        }

        // If any FLASH devices connected to A1/A2, set the DLLCR[0]
        if ((config->sflashA1Size | config->sflashA2Size) != 0UL)
        {
            if (kStatus_Success != xspi_set_dlla_work_mode(instance, config, xSpiDll))
            {
                break;
            }
        }

        debug_printf("Bootloader: %s, DLLCR[0] = %x, SMPR = %x.\n", __func__, base->DLLCR[0], base->SMPR);

        status = kStatus_Success;
    } while (false);

    return status;
}

//!@brief Calculate ticks for the timeout interms of specified unit.
status_t xspi_get_ticks(uint32_t *ticks, uint32_t intervalNs, uint32_t freq, uint32_t unit)
{
    status_t status = kStatus_InvalidArgument;
    do
    {
        if ((ticks == NULL) || (freq < 1U) || (unit < 1U))
        {
            break;
        }

        // Get clock cycle in terms of ns
        uint32_t calculatedTicks;
        uint32_t cycleNs = XSPI_FREQ_1GHz / freq;

        // Searh the minimum allowed Ticks
        calculatedTicks = intervalNs / (cycleNs * unit);
        while (calculatedTicks * cycleNs * unit < intervalNs)
        {
            calculatedTicks++;
        }

        *ticks = calculatedTicks;

        status = kStatus_Success;

    } while (false);

    return status;
}

//!@brief Clear the IP TXFIFO
static void xspi_clear_ip_txfifo(XSPI_Type *base)
{
    base->MCR |= XSPI_MCR_CLR_TXF_MASK;

    (void)xspi_wait_busy(&base->MCR, XSPI_MCR_CLR_TXF_MASK);
}

//!@brief Clear the IP RXFIFO
static void xspi_clear_ip_rxfifo(XSPI_Type *base)
{
    base->MCR |= XSPI_MCR_CLR_RXF_MASK;

    (void)xspi_wait_busy(&base->MCR, XSPI_MCR_CLR_RXF_MASK);
}

//!@brief Wait until the XSPI IP is idle
static status_t xspi_wait_until_ip_idle(XSPI_Type *base)
{
    status_t status = kStatus_Fail;

    do
    {
        status = xspi_wait_busy(&base->SR, XSPI_SR_BUSY_MASK);
        if (status != kStatus_Success)
        {
            break;
        }

        status = kStatus_Success;

    } while (false);

    return status;
}

//!@brief Get the base address for XSPI module according to instance ID
static XSPI_Type *xspi_get_module_base(uint32_t instance)
{
    XSPI_Type *xSpiBase = (instance < ARRAY_SIZE(g_xSpiInstances)) ? g_xSpiInstances[instance] : NULL;

    return xSpiBase;
}

//!@brief Clear the Error status in the XSPI IP
static void xspi_clear_error_status(XSPI_Type *base)
{
//    base->FR = XSPI_FR_TFF_MASK | XSPI_FR_RDADDR_MASK | XSPI_FR_PERFOVF_MASK | XSPI_FR_IPEDERR_MASK |
//               XSPI_FR_IPIEF_MASK | XSPI_FR_PPWF_MASK | XSPI_FR_ABOF_MASK | XSPI_FR_AIBSEF_MASK | XSPI_FR_AITEF_MASK |
//               XSPI_FR_AAEF_MASK | XSPI_FR_RBDF_MASK | XSPI_FR_RBOF_MASK | XSPI_FR_LPBKEF_MASK | XSPI_FR_ILLINE_MASK |
//               XSPI_FR_DLLUNLCK_MASK | XSPI_FR_TBUF_MASK | XSPI_FR_TBFF_MASK | XSPI_FR_DLLABRT_MASK |
//               XSPI_FR_DLPFF_MASK;
      base->FR = XSPI_FR_TFF_MASK | XSPI_FR_RDADDR_MASK | XSPI_FR_PERFOVF_MASK | XSPI_FR_IPEDERR_MASK |
               XSPI_FR_IPIEF_MASK | XSPI_FR_PPWF_MASK | XSPI_FR_ABOF_MASK | XSPI_FR_AIBSEF_MASK | XSPI_FR_AITEF_MASK |
               XSPI_FR_AAEF_MASK | XSPI_FR_RBDF_MASK | XSPI_FR_RBOF_MASK | XSPI_FR_ILLINE_MASK |
               XSPI_FR_DLLUNLCK_MASK | XSPI_FR_TBUF_MASK | XSPI_FR_TBFF_MASK | XSPI_FR_DLLABRT_MASK |
               XSPI_FR_DLPFF_MASK;
}

//!@brief Configure AHB buffers based on input parameters
static status_t xspi_config_ahb_buffers(XSPI_Type *base, xspi_mem_config_t *config)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        base->BUFCR[0] = XSPI_BUFCR_MSTRID(XSPI_MASTER_ID_DUMMY);
        base->BUFCR[1] = XSPI_BUFCR_MSTRID(XSPI_MASTER_ID_DUMMY);
        base->BUFCR[2] = XSPI_BUFCR_MSTRID(XSPI_MASTER_ID_DUMMY);

        /* Configure buffer3 for All Master Access */
        base->BUFCR[3] = XSPI_BUFCR_ALLMST_MASK;

        /* Program buffer size in 8 bytes for read operation. */
        base->BUFCR[3] |= XSPI_BUFCR_ADATSZ(XSPI_AHB_READ_BUFFER_SIZE / 8U);
        /* Only the buffer3 is used */
        base->BUFIND[0] = 0UL;
        base->BUFIND[1] = 0UL;
        base->BUFIND[2] = 0UL;

        /*Program the Sequence ID for read operation. */
        base->BFGENCR = XSPI_BFGENCR_SEQID(CMD_LUT_SEQ_IDX_READ);

        /* AHB access towards flash is broken if this AHB alignment boundary is crossed */
        base->BFGENCR |= XSPI_BFGENCR_ALIGN(config->ahbAlignment);

#if XSPI_FEATURE_HAS_PARALLEL_MODE
        if (xspi_is_parallel_mode(config))
        {
            base->BFGENCR |= XSPI_BFGENCR_PAR_EN_MASK;
        }
#endif // XSPI_FEATURE_HAS_PARALLEL_MODE

        status = kStatus_Success;

    } while (false);

    return status;
}

//!@brief Configure AHB buffers for RAM device based on input parameters
status_t xspi_ram_ahb_buffer_config(uint32_t instance, xspi_mem_config_t *config)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if (base == NULL)
        {
            break;
        }

        // Disable xSpi module during configuring control registers.
        base->MCR |= XSPI_MCR_MDIS_MASK;

        base->BUFCR[0] = XSPI_BUFCR_MSTRID(XSPI_MASTER_ID_DUMMY);
        base->BUFCR[1] = XSPI_BUFCR_MSTRID(XSPI_MASTER_ID_DUMMY);
        base->BUFCR[2] = XSPI_BUFCR_MSTRID(XSPI_MASTER_ID_DUMMY);

        /* Configure buffer3 for All Master Access */
        base->BUFCR[3] = XSPI_BUFCR_ALLMST_MASK;

        // Note: All the existing Memory device has the maximum 4us Chip-select signal low period, converting to the
        //       buffer size, see the below calculation
        //      Here assumes that the RAM device works at OPI_DDR mode;
        uint32_t serialClkFreq = 0;
        status = xspi_get_clock(instance, kxSpiClock_SerialRootClock, &serialClkFreq);
        if (status != kStatus_Success)
        {
            break;
        }

        uint32_t maxClkCyclesInUs = serialClkFreq / FREQ_1MHz;
        uint32_t maxCsLowInterval = (config->maxCsLowInterval == 0U) ? 40U : config->maxCsLowInterval;
        // Through the max Chip-select low interval is 4us, here, ROM reserves 0.1us buffer
        uint32_t maxClkCyclesDuringCsLow = maxClkCyclesInUs * (maxCsLowInterval - 1) / 10;

        /* Because each Read sequence consists of (CS_SETUP+CS_HOLD+READ_CMD_ADDR+DUMMY+DATA)
          CS_SETUP = 3 cycles
          CS_HOLD  = 3 cycles
          READ_CMD_ADDR = up to 6 cycles (HyperRAM)
          DUMMY = up to 7 cycles (APMemory)
          DATA =  maxClkCyclesDuringCsLow - CS_SETUP - CS_HOLD - READ_CMD_ADDR - DUMMY
          The FLEXSPI reads data from RAM via 8-bit wide data pad using DDR mode, so:
          maxBufferSize = 2 bytes * (maxClkCyclesDuringCsLow - CS_SETUP - CS_HOLD - READ_CMD_ADDR - DUMMY);
        */
        uint32_t maxBufferSize = 2 * (maxClkCyclesDuringCsLow - 3 - 3 - 6 - 7);

        if (xspi_is_x16_psram_enable(config))
        {
            // 4 bytes per cycle
            maxBufferSize = maxBufferSize << 1;
        }

        /* By default, all the masters share buffer0 .
        ** Others - All other masters share the remaining AHB buffer spaces
        */
        if (maxBufferSize > XSPI_AHB_READ_BUFFER_SIZE)
        {
            maxBufferSize = XSPI_AHB_READ_BUFFER_SIZE;
        }

        if (maxBufferSize < XSPI_AHB_READ_BUFFER_SIZE_MIN)
        {
            maxBufferSize = XSPI_AHB_READ_BUFFER_SIZE_MIN;
        }

        debug_printf("Bootloader: %s, maxCsLowInterval = %d, maxBufferSize = %d.\n", __func__, maxCsLowInterval,
                     maxBufferSize);

        /* Program buffer size read operation. */
        base->BUFCR[3] |= XSPI_BUFCR_ADATSZ(maxBufferSize / 8U);
        /* Only the buffer3 is used */
        base->BUFIND[0] = 0UL;
        base->BUFIND[1] = 0UL;
        base->BUFIND[2] = 0UL;

        /* Program the Sequence ID for read/write operation. */
        base->BFGENCR = XSPI_BFGENCR_SEQID(CMD_LUT_SEQ_IDX_READ) | XSPI_BFGENCR_SEQID_WR(CMD_LUT_SEQ_IDX_WRITE);

        /* Enable the write Sequence and write flush. */
        base->BFGENCR |= XSPI_BFGENCR_SEQID_WR_EN_MASK | XSPI_BFGENCR_WR_FLUSH_EN_MASK;

        /* AHB access towards flash is broken if this AHB alignment boundary is crossed */
        base->BFGENCR |= XSPI_BFGENCR_ALIGN(config->ahbAlignment);

        /* AHB read/write burst will be split into small transactions. 64 bytes as default */
        if (config->ahbSplitEn)
        {
            base->BFGENCR |= XSPI_BFGENCR_SPLITEN_MASK | XSPI_BFGENCR_AHBSSIZE(3U);
        }
#if XSPI_FEATURE_HAS_PARALLEL_MODE
        if (xspi_is_parallel_mode(config))
        {
            base->BFGENCR |= XSPI_BFGENCR_PAR_EN_MASK;
        }
#endif // XSPI_FEATURE_HAS_PARALLEL_MODE

        // Restore to the default value
        base->AWRCR = 0U;

        // Enable xSpi module.
        base->MCR &= ~XSPI_MCR_MDIS_MASK;

        status = kStatus_Success;

    } while (false);

    return status;
}

//! @brief Perform write-enable sequence on device side
//!        This function issues the write-enable sequence specified by the parameters in the config structure to device
status_t xspi_device_write_enable(uint32_t instance, xspi_mem_config_t *config, bool isParallelMode, uint32_t baseAddr)
{
    status_t status = kStatus_InvalidArgument;
    do
    {
        if (config == NULL)
        {
            break;
        }
        xspi_xfer_t flashXfer;
        memset(&flashXfer, 0x0, sizeof(xspi_xfer_t));
        flashXfer.operation = kxSpiOperation_Command;
        flashXfer.seqNum = 1U;
        flashXfer.seqId = CMD_LUT_SEQ_IDX_WRITEENABLE;
#if XSPI_FEATURE_HAS_PARALLEL_MODE
        flashXfer.isParallelModeEnable = isParallelMode;
#else
        (void)isParallelMode;
#endif // XSPI_FEATURE_HAS_PARALLEL_MODE
        flashXfer.baseAddress = baseAddr;
        // Use the customized write-enable LUT sequence if needed
        if ((config->lutCustomSeqEnable > 0UL) && (config->lutCustomSeq[CMD_INDEX_WRITEENABLE].seqNum > 0UL))
        {
            flashXfer.seqId = config->lutCustomSeq[CMD_INDEX_WRITEENABLE].seqId;
            flashXfer.seqNum = config->lutCustomSeq[CMD_INDEX_WRITEENABLE].seqNum;
        }
        (void)xspi_update_lut(instance, CMD_LUT_FOR_IP_CMD, &config->lookupTable[5U * flashXfer.seqId],
                              flashXfer.seqNum);
        flashXfer.seqId = CMD_LUT_FOR_IP_CMD;
        status = xspi_command_xfer(instance, &flashXfer);

    } while (false);

    return status;
}

// Wait until the device mode config operation completed
static status_t xspi_wait_device_mode_cfg_until_device_is_idle(uint32_t instance,
                                                               xspi_mem_config_t *config,
                                                               uint32_t baseAddr)
{
    status_t status = kStatus_Fail;
    // Determine whether to use the wait busy on device side or blindly wait
    if ((config->waitTimeCfgCommands == 0U) && (config->deviceModeType != kDeviceConfigCmdType_Spi2Xpi) &&
        (config->deviceModeType != kDeviceConfigCmdType_Xpi2Spi))
    {
        status = xspi_device_wait_busy(instance, config, false, baseAddr);
    }
    else
    {
        xspi_sw_delay_us((uint64_t)config->waitTimeCfgCommands * 100UL);
        status = kStatus_Success;
    }

    return status;
}

//!@brief Perform device mode configuration sequence
static status_t xspi_device_workmode_config(uint32_t instance, xspi_mem_config_t *config, uint32_t baseAddr)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if ((base == NULL) || (config == NULL))
        {
            break;
        }

#if defined(XSPI_ENABLE_MODE_PROBE) && XSPI_ENABLE_MODE_PROBE
        if (config->deviceModeType == kDeviceConfigCmdType_Spi2Xpi)
        {
            // If device is working under DPI/QPI/OPI mode, ignore SPI2XPI command
            uint32_t read_cmd_pads = (base->LUT[0] >> 8) & 0x03U;
            if (read_cmd_pads > XSPI_1PAD)
            {
                status = kStatus_Success;
                break;
            }
        }
#endif // #if defined (XSPI_ENABLE_MODE_PROBE) && XSPI_ENABLE_MODE_PROBE

        xspi_xfer_t flashXfer;
        memset(&flashXfer, 0x0, sizeof(xspi_xfer_t));
        flashXfer.operation = kxSpiOperation_Config;
        flashXfer.baseAddress = baseAddr;
        flashXfer.seqId = config->deviceModeSeq.seqId;
        flashXfer.seqNum = config->deviceModeSeq.seqNum;
#if XSPI_FEATURE_HAS_PARALLEL_MODE
        flashXfer.isParallelModeEnable = false;
#endif
        flashXfer.txBuffer = &config->deviceModeArg;
        flashXfer.txSize = 4U;
        (void)xspi_device_write_enable(instance, config, false, baseAddr);
        // Update LUT 1 for device mode config command
        (void)xspi_update_lut(instance, CMD_LUT_FOR_IP_CMD, &config->lookupTable[5U * flashXfer.seqId],
                              flashXfer.seqNum);
        flashXfer.seqId = CMD_LUT_FOR_IP_CMD;
        status = xspi_command_xfer(instance, &flashXfer);
        if (status != kStatus_Success)
        {
            break;
        }

        status = xspi_wait_device_mode_cfg_until_device_is_idle(instance, config, baseAddr);
    } while (false);

    return status;
}

//!@brief Perform device work mode enable sequences on all connected FLASH devices
static status_t xspi_device_workmode_config_all_chips(uint32_t instance, xspi_mem_config_t *config)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        uint32_t baseAddr = 0U;
        uint32_t currentFlashSize;

        // Perform the device work mode configuration for each device connected to XSPI
        for (uint32_t index = 0U; index < 4U; index++)
        {
            currentFlashSize = config->flashArray[index];
            if (currentFlashSize > 0U)
            {
                status = xspi_device_workmode_config(instance, config, baseAddr);
                if (status != kStatus_Success)
                {
                    break;
                }
                baseAddr += currentFlashSize;
            }
        }
    } while (false);

    return status;
}

// Wait until the device cmd config operation completed
static status_t xspi_wait_device_cmd_cfg_until_device_is_idle(uint32_t instance,
                                                              uint32_t cmdIdx,
                                                              xspi_mem_config_t *config,
                                                              uint32_t baseAddr)
{
    status_t status = kStatus_Fail;
    if ((config->waitTimeCfgCommands == 0U) && (config->configModeType[cmdIdx] != kDeviceConfigCmdType_Spi2Xpi) &&
        (config->configModeType[cmdIdx] != kDeviceConfigCmdType_Xpi2Spi))
    {
        status = xspi_device_wait_busy(instance, config, false, baseAddr);
    }
    else
    {
        xspi_sw_delay_us((uint64_t)config->waitTimeCfgCommands * 100UL);
        status = kStatus_Success;
    }

    return status;
}

/*!@brief Perform device command configuration sequence
 *        The device support up to 3 device confiugration sequence, The SW checks seqId sequentially,
 *        the configration operation ends if the seqId is 0
 *
 */
static status_t xspi_device_cmd_config(uint32_t instance, xspi_mem_config_t *config, uint32_t baseAddr)
{
    status_t status = kStatus_Fail;

    do
    {
        xspi_xfer_t flashXfer;
        memset(&flashXfer, 0x0, sizeof(xspi_xfer_t));
        uint32_t index;
        flashXfer.operation = kxSpiOperation_Config;
        flashXfer.baseAddress = baseAddr;
#if XSPI_FEATURE_HAS_PARALLEL_MODE
        flashXfer.isParallelModeEnable = false;
#endif
        flashXfer.txSize = 4U;

        // Perform device cmd mode configuration sequentially
        for (index = 0U; index < XSPI_MAX_CMD_SEQ_NUM; index++)
        {
            if (config->configCmdSeqs[index].seqId > 0U)
            {
#if defined(XSPI_ENABLE_MODE_PROBE) && XSPI_ENABLE_MODE_PROBE
                if (config->configModeType[index] == kDeviceConfigCmdType_Spi2Xpi)
                {
                    // If device is working under DPI/QPI/OPI mode, ignore SPI2XPI command
                    uint32_t read_cmd_pads = (base->LUT[0] >> 8) & 0x03U;
                    if (read_cmd_pads > XSPI_1PAD)
                    {
                        continue;
                    }
                }
#endif // #if defined (XSPI_ENABLE_MODE_PROBE) && XSPI_ENABLE_MODE_PROBE

                flashXfer.seqId = config->configCmdSeqs[index].seqId;
                flashXfer.seqNum = config->configCmdSeqs[index].seqNum;
                flashXfer.txBuffer = &config->configCmdArgs[index];

                status = xspi_device_write_enable(instance, config, false, baseAddr);
                if (status != kStatus_Success)
                {
                    break;
                }

                // Send command sequence
                (void)xspi_update_lut(instance, CMD_LUT_FOR_IP_CMD, &config->lookupTable[5U * flashXfer.seqId],
                                      flashXfer.seqNum);
                flashXfer.seqId = CMD_LUT_FOR_IP_CMD;
                status = xspi_command_xfer(instance, &flashXfer);
                if (status != kStatus_Success)
                {
                    break;
                }

                status = xspi_wait_device_cmd_cfg_until_device_is_idle(instance, index, config, baseAddr);
                // Determine the way of wait busy - by read FLASH status or blind delay
                if (status != kStatus_Success)
                {
                    break;
                }
            }
            else
            {
                status = kStatus_Success;
            }
        }
    } while (false);

    return status;
}

//!@brief Perform the device cmd configuration for all FLASH chips connected to XSPI
static status_t xspi_device_cmd_config_all_chips(uint32_t instance, xspi_mem_config_t *config)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        uint32_t baseAddr = 0U;
        // Perform the device cmd configuration sequences for each device connected to XSPI
        for (uint32_t index = 0; index < 4U; index++)
        {
            // Issue the sequence if the selected FLASH size is non-zero
            uint32_t currentFlashSize = config->flashArray[index];
            if (currentFlashSize > 0U)
            {
                status = xspi_device_cmd_config(instance, config, baseAddr);
                if (status != kStatus_Success)
                {
                    break;
                }
                baseAddr += currentFlashSize;
            }
        }
    } while (false);

    return status;
}

//!@brief Intialize the XSPI controller based on the parameter specified in config
status_t xspi_init(uint32_t instance, xspi_mem_config_t *config)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);

        if ((base == NULL) || (config == NULL) || (config->tag != XSPI_CFG_BLK_TAG))
        {
            break;
        }

        /* Determine if the xspi serial clock should be configured to safe frequency
         *
         *  ROM configures the xSpi Serial clock to 30MHz if one of below case is met:
         *  1. ROM is required to configure external device to certain modes at safe frequency
         */
        bool need_safe_freq = ((config->deviceModeCfgEnable > 0U) || (config->configCmdEnable > 0U)) &&
                              (IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_SafeConfigFreqEnable));

        /*
         *  !!! Important !!!
         *  The module clock must be disabled during clock switch in order to avoid glitch
         */
        // Do not re-configure XSPI IP when it is busy
        if (is_xspi_clock_enabled(instance))
        {
            status = xspi_wait_idle(instance);
            if (status != kStatus_Success)
            {
                break;
            }
        }
        xspi_clock_gate_disable(instance);
        xspi_iomux_config(instance, config);
        if (need_safe_freq)
        {
            // Configure xSpi serial clock using safe frequency
            xspi_clock_config(instance, kxSpiSerialClk_SafeFreq, kxSpiClk_SDR);
        }
        else
        {
            // Configure xSpi serial clock with specified frequency
            uint32_t sampleClkMode = xspi_is_ddr_mode_enable(config) ? kxSpiClk_DDR : kxSpiClk_SDR;
            xspi_clock_config(instance, config->serialClkFreq, sampleClkMode);
        }
        // Enable xSpi Clock Gate
        xspi_clock_gate_enable(instance);

        // Bypass SFP check
        // RT2660: Only an initiator with an ID equal to 001010b(CSSI) can access MGC register.
        // base->MGC &= ~(XSPI_MGC_GVLD_MASK | XSPI_MGC_GVLDMDAD_MASK | XSPI_MGC_GVLDFRAD_MASK);
        base->TG0MDAD = XSPI_TG0MDAD_VLD_MASK | XSPI_TG0MDAD_SA(0x3U);
        base->TG1MDAD = XSPI_TG1MDAD_VLD_MASK | XSPI_TG1MDAD_SA(0x3U);
        base->FRAD0_WORD0 = xspi_get_amba_addr_with_offset(instance, 0U);
        base->FRAD0_WORD1 = xspi_get_amba_addr_with_offset(instance, 0xFFFFFFFU);
        base->FRAD0_WORD2 = XSPI_FRAD0_WORD2_MD1ACP(6U) | XSPI_FRAD0_WORD2_MD0ACP(6U);
        base->FRAD0_WORD3 |= XSPI_FRAD0_WORD3_VLD_MASK;

        base->MCR &= ~XSPI_MCR_MDIS_MASK;
        xspi_swreset(base);

        // Disable xSpi module during configuring control registers.
        base->MCR |= XSPI_MCR_MDIS_MASK;

        // Clear MCR register configuration
//        uint32_t mcr = base->MCR & ~(uint32_t)(XSPI_MCR_END_CFG_MASK | XSPI_MCR_DQS_FA_SEL_MASK | XSPI_MCR_X16_EN_MASK |
//                                               XSPI_MCR_DDR_EN_MASK | XSPI_MCR_DQS_EN_MASK | XSPI_MCR_CKN_FA_EN_MASK |
//                                               XSPI_MCR_DQS_OUT_EN_MASK | XSPI_MCR_X16_DB_CA_EN_MASK);
        uint32_t mcr = base->MCR & ~(uint32_t)(XSPI_MCR_DQS_FA_SEL_MASK | XSPI_MCR_X16_EN_MASK |
                                               XSPI_MCR_DDR_EN_MASK | XSPI_MCR_DQS_EN_MASK | XSPI_MCR_CKN_FA_EN_MASK |
                                               XSPI_MCR_DQS_OUT_EN_MASK | XSPI_MCR_X16_DB_CA_EN_MASK);
        // Enable x16 mode
        if (xspi_is_x16_psram_enable(config))
        {
            mcr |= XSPI_MCR_X16_EN_MASK;
        }

        // Address and command information can pass through along with data
        if (IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_X16DBCAEnable))
        {
            mcr |= XSPI_MCR_X16_DB_CA_EN_MASK;
        }

        mcr |= XSPI_MCR_ISD2FA_MASK | XSPI_MCR_ISD3FA_MASK;

        // Enable DDR mode
        if (xspi_is_ddr_mode_enable(config))
        {
            mcr |= XSPI_MCR_DDR_EN_MASK;
        }

        // Configure DQS
        if (config->readSampleClkSrc != kxSpiReadSampleClk_LoopbackInternally)
        {
            mcr |= XSPI_MCR_DQS_EN_MASK;
        }

        // Write mask is enabled
        if (IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_WriteMaskEnable))
        {
            mcr |= XSPI_MCR_DQS_OUT_EN_MASK;
        }

        // Hyperram variable latency
        if (IS_BIT_SET(config->controllerMiscOption, kxSpiMiscOffset_VaribleLatency))
        {
            mcr |= XSPI_MCR_VAR_LAT_EN_MASK;
        }

        // DQS clock for sampling read data at flash memory A
        mcr |= XSPI_MCR_DQS_FA_SEL(config->readSampleClkSrc);

        if (xspi_is_differential_clock_enable(config))
        {
            mcr |= XSPI_MCR_CKN_FA_EN_MASK;
        }

        // Set Endianess to 64bit LE
        // mcr |= XSPI_MCR_END_CFG(3U);
        base->MCR = mcr;

        // Clear SFACR register configuration
        uint32_t sfacr =
            base->SFACR & ~(uint32_t)(XSPI_SFACR_CAS_MASK | XSPI_SFACR_WA_MASK | XSPI_SFACR_BYTE_SWAP_MASK |
                                      XSPI_SFACR_WA_4B_EN_MASK | XSPI_SFACR_FORCE_A10_MASK);

        if (xspi_is_word_addressable(config))
        {
            sfacr |= XSPI_SFACR_WA_MASK;
        }

        if (xspi_is_byte_swap_enable(config))
        {
            sfacr |= XSPI_SFACR_BYTE_SWAP_MASK;
        }

        // 32 bit address mode for hyperRAM
        if (xspi_is_32bit_address_enable(config))
        {
            sfacr |= XSPI_SFACR_WA_4B_EN_MASK;
        }

        // In X16 mode, the 10th address bit will be forced to ZERO
        if (!xspi_is_x16_force_a10_enable(config))
        {
            sfacr |= XSPI_SFACR_FORCE_A10_MASK;
        }

        sfacr |= XSPI_SFACR_CAS(config->columnAddressWidth) |
                 XSPI_SFACR_X16_DLLA_SLVFINE_OFFSET(config->x16DllaSlvFineOffset);
        base->SFACR = sfacr;

        // Configure AHB buffer
        status = xspi_config_ahb_buffers(base, config);
        if (status != kStatus_Success)
        {
            break;
        }

        // Configure Flash control registers
        base->FLSHCR = XSPI_FLSHCR_TCSS(config->csSetupTime) | XSPI_FLSHCR_TCSH(config->csHoldTime);
        if (xspi_is_ddr_mode_enable(config))
        {
            base->FLSHCR |= XSPI_FLSHCR_TDH(1UL);
        }

        // Program TOP address for SFLASH A1,A2
        base->SFAD[0][0] = xspi_get_amba_addr_with_offset(instance, config->sflashA1Size);
        base->SFAD[0][1] = base->SFAD[0][0] + config->sflashA2Size;

        // Program SMPR
        uint32_t smpr;
        if (config->readSampleClkSrc == kxSpiReadSampleClk_ExternalInputFromDqsPad)
        {
            // Sample at falling edge when in SDR mode
            smpr = xspi_is_ddr_mode_enable(config) ?
                       XSPI_SMPR_DLLFSMPFA(4U) :
                       xspi_is_dqs_aligned_sdr_enable(config) ? XSPI_SMPR_DLLFSMPFA(6U) :
                                                                XSPI_SMPR_FSPHS_MASK | XSPI_SMPR_DLLFSMPFA(6U);
        }
        else if (config->readSampleClkSrc == kxSpiReadSampleClk_LoopbackFromDqsPad)
        {
            smpr = XSPI_SMPR_DLLFSMPFA(3);
        }
        else
        {
            smpr = XSPI_SMPR_DLLFSMPFA(7U);
        }

        // Override the SPMR setting by Customizable value
        smpr = (config->smprVal != 0UL) ? config->smprVal : smpr;

        base->SMPR = smpr;

        // Enable xSpi before updating LUT.
        base->MCR &= ~XSPI_MCR_MDIS_MASK;

        // Configure DLLCR
        status = xspi_configure_dll(instance, config);
        if (status != kStatus_Success)
        {
            break;
        }

        // Reset all registers except control registers
        xspi_swreset(base);

        // Perform the device mode configuration sequence if needed
        if (config->deviceModeCfgEnable > 0U)
        {
            status = xspi_device_workmode_config_all_chips(instance, config);
            if (status != kStatus_Success)
            {
                break;
            }
        }

        // Perform the device cmd configuration sequence if needed
        if (config->configCmdEnable > 0U)
        {
            status = xspi_device_cmd_config_all_chips(instance, config);
            if (status != kStatus_Success)
            {
                break;
            }
        }

        // Restore clock
        if (need_safe_freq)
        {
            /*
             *  !!! Important !!!
             *  The module clock must be disabled during clock switch in order to avoid glitch
             */
            base->MCR |= XSPI_MCR_MDIS_MASK;
            // Re-configure xSpi Serial clock frequency in order to acheive high performance.
            uint32_t sampleClkMode = xspi_is_ddr_mode_enable(config) ? kxSpiClk_DDR : kxSpiClk_SDR;
            xspi_clock_config(instance, config->serialClkFreq, sampleClkMode);
            base->MCR &= ~XSPI_MCR_MDIS_MASK;

            // Re-configure DLLCR and SMPR
            status = xspi_configure_dll(instance, config);
            if (status != kStatus_Success)
            {
                break;
            }
        }

        status = kStatus_Success;

    } while (false);

    return status;
}

//!@brief Update the specified XSPI LUT entry
status_t xspi_update_lut(uint32_t instance, uint32_t seqIndex, const uint32_t *lutBase, uint32_t numberOfSeq)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);

        if ((base == NULL) || (lutBase == NULL) || (((uint64_t)seqIndex + numberOfSeq) > 16U))
        {
            break;
        }

        status = xspi_wait_until_ip_idle(base);
        if (status != kStatus_Success)
        {
            break;
        }

        uint32_t start_index = 5U * seqIndex;
        uint32_t end_index = 5U * (seqIndex + numberOfSeq);
        volatile uint32_t *xspiLutPtr = &base->LUT[start_index];
        xspi_unlock_lut(base);
        while (start_index++ < end_index)
        {
            *xspiLutPtr++ = *lutBase++;
        }

        xspi_lock_lut(base);

        status = kStatus_Success;

    } while (false);

    return status;
}

/* !@brief Find the LUT write size
 *
 *  Return the write size if there is a LUT write command
 *
 *
 */
static uint32_t get_data_size_from_lut(XSPI_Type *base, uint32_t seqId)
{
    uint32_t lut_data_size = 0;
    if (seqId >= XSPI_LUT_SEQ_REG_INDEX_MAX / XSPI_LUT_SEQ_REG_MASK)
    {
        return lut_data_size;
    }
    register volatile uint16_t *lut_seq_reg = (uint16_t *)&base->LUT[XSPI_LUT_SEQ_REG_MASK * seqId];

    for (uint32_t i = 0; i < 10U; i++)
    {
        uint32_t lut_command = (lut_seq_reg[i] & XSPI_LUT_INSTR0_MASK) >> XSPI_LUT_INSTR0_SHIFT;
        if (lut_command == CMD_STOP)
        {
            break;
        }

        if ((lut_command == WRITE_SDR) || (lut_command == WRITE_DDR))
        {
            lut_data_size = (lut_seq_reg[i] & XSPI_LUT_OPRND0_MASK) >> XSPI_LUT_OPRND0_SHIFT;
            break;
        }
    }

    return lut_data_size;
}

/* !@brief Perform XSPI config operation
 *
 *  The config operation may contains a data write, it's size is in LUT
 *
 *
 */
static status_t xspi_xfer_config(uint32_t instance, xspi_xfer_t *xfer)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if ((base == NULL) || (xfer == NULL) || (xfer->seqNum == 0))
        {
            break;
        }
        for (uint32_t i = 0; i < xfer->seqNum; i++)
        {
            uint32_t ipcr = XSPI_SFP_TG_IPCR_SEQID(xfer->seqId + i);

            xspi_clear_error_status(base);

            // Clear FIFO before write
            xspi_clear_ip_txfifo(base);

            uint32_t txSize = get_data_size_from_lut(base, xfer->seqId + i);

            ipcr |= XSPI_SFP_TG_IPCR_IDATSZ(txSize);

#if XSPI_FEATURE_HAS_PARALLEL_MODE
            ipcr |= XSPI_SFP_TG_IPCR_PAR_EN(xfer->isParallelModeEnable);
#endif
            // Check the TG queue that is selected for transfer is empty
            status = xspi_wait_busy(&base->TGSFARS, XSPI_TGSFARS_VLD_MASK);
            if (status != kStatus_Success)
            {
                break;
            }

            base->SFP_TG_SFAR = xspi_get_amba_addr_with_offset(instance, xfer->baseAddress);

            base->SFP_TG_IPCR = ipcr;

            if (IS_NONZERO(txSize))
            {
                register int32_t xferRemainingSize = (int32_t)txSize;
                register const uint32_t *xferBufferPtr = xfer->txBuffer;

                // Set 4bytes as Watermark size
                base->TBCT = XSPI_TBCT_WMRK(1U);

                while (xferRemainingSize > 0)
                {
                    // Make sure the TXFIFO is not full before write
                    if (IS_BITMASK_SET(base->SR, XSPI_SR_TXFULL_MASK))
                    {
                        continue;
                    }

                    base->FR = XSPI_FR_TBFF_MASK;
                    if (!IS_BITMASK_SET(base->FR, XSPI_FR_TBFF_MASK))
                    {
                        continue;
                    }

                    base->TBDR = *xferBufferPtr++;

                    xferRemainingSize -= 4U;

                    // Ensure no error occurs during write
                    if (IS_BITMASK_SET(base->FR, XSPI_FR_ILLINE_MASK))
                    {
                        break;
                    }
                }
            }

            status = xspi_wait_until_ip_idle(base);
            if (status != kStatus_Success)
            {
                break;
            }

            // Check if all data has been sent
            if (IS_NONZERO(txSize))
            {
                uint32_t trctr = (base->TBSR & XSPI_TBSR_TRCTR_MASK) >> XSPI_TBSR_TRCTR_SHIFT;
                if ((ALIGN_UP(txSize, 4U) / 4U) != trctr)
                {
                    debug_printf("Bootloader: %s, Faild to write data. txSize = %u, trctr = %u.\n", __func__, txSize,
                                 trctr * 4U);
                    status = kStatus_Fail;
                    break;
                }
            }
        }
    } while (false);

    return status;
}

/* !@brief Perform XSPI write operation
 *
 *  The Write operation contains a data write operation
 *
 *
 */
static status_t xspi_xfer_write(uint32_t instance, xspi_xfer_t *xfer)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if (base == NULL)
        {
            break;
        }

        uint32_t baseAddress = xspi_get_amba_addr_with_offset(instance, xfer->baseAddress);
        int32_t txSize = (int32_t)xfer->txSize;
        const uint32_t *xferBufferPtr = xfer->txBuffer;
        uint32_t seqId = xfer->seqId;
        xspi_xfer_t cmdXfer = *xfer;

        // Assumpt the last sequence is write if seqNum more than one
        if (xfer->seqNum > 1U)
        {
            cmdXfer.seqNum = xfer->seqNum - 1U;
            seqId = xfer->seqId + cmdXfer.seqNum;
        }

        while (txSize > 0)
        {
            if (xfer->seqNum > 1U)
            {
                xspi_xfer_cmd(instance, &cmdXfer);
            }

            uint32_t ipcr = XSPI_SFP_TG_IPCR_SEQID(seqId);
            uint32_t txRoundSize = (txSize >= XSPI_IPS_WRITE_BUFFER_SIZE) ? XSPI_IPS_WRITE_BUFFER_SIZE : txSize;

            xspi_clear_error_status(base);

            // Clear FIFO before write
            xspi_clear_ip_txfifo(base);

            // Set the TXSIZE
            ipcr |= XSPI_SFP_TG_IPCR_IDATSZ(txRoundSize);

            // To avoid underrun, program the watermark accordingly for size of the data to be transferred
            uint32_t watermark = (XSPI_IPS_WRITE_BUFFER_SIZE - ALIGN_DOWN(txRoundSize, 4U)) / 4U + 1U;

#if XSPI_FEATURE_HAS_PARALLEL_MODE
            ipcr |= XSPI_SFP_TG_IPCR_PAR_EN(xfer->isParallelModeEnable);
#endif
            // Check the TG queue that is selected for transfer is empty
            status = xspi_wait_busy(&base->TGSFARS, XSPI_TGSFARS_VLD_MASK);
            if (status != kStatus_Success)
            {
                break;
            }

            base->SFP_TG_SFAR = baseAddress;
            base->SFP_TG_IPCR = ipcr;
            base->TBCT = XSPI_TBCT_WMRK(watermark);

            register int32_t xferRemainingSize = (int32_t)txRoundSize;
            while (xferRemainingSize > 0)
            {
                // Make sure the TXFIFO is not full before write
                if (IS_BITMASK_SET(base->SR, XSPI_SR_TXFULL_MASK))
                {
                    continue;
                }

                base->FR = XSPI_FR_TBFF_MASK;
                if (!IS_BITMASK_SET(base->FR, XSPI_FR_TBFF_MASK))
                {
                    continue;
                }

                base->TBDR = *xferBufferPtr++;

                xferRemainingSize -= 4U;

                // Ensure no error occurs during write
                if (IS_BITMASK_SET(base->FR, XSPI_FR_ILLINE_MASK))
                {
                    break;
                }
            }

            status = xspi_wait_until_ip_idle(base);
            if (status != kStatus_Success)
            {
                break;
            }

            // Check if all data has been sent
            uint32_t trctr = (base->TBSR & XSPI_TBSR_TRCTR_MASK) >> XSPI_TBSR_TRCTR_SHIFT;
            if ((ALIGN_UP(txRoundSize, 4U) / 4U) != trctr)
            {
                debug_printf("Bootloader: %s, Faild to write data. txSize = %u, trctr = %u.\n", __func__, txRoundSize,
                             trctr * 4U);
                status = kStatus_Fail;
                break;
            }

            baseAddress += txRoundSize;
            txSize -= txRoundSize;
        }
    } while (false);

    return status;
}

//!@brief Execute the XSPI read operation
static status_t xspi_xfer_read(uint32_t instance, xspi_xfer_t *xfer)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if (base == NULL)
        {
            break;
        }

        uint32_t baseAddress = xfer->baseAddress;
        int32_t rxSize = (int32_t)xfer->rxSize;
        register uint32_t *xferBufferPtr = xfer->rxBuffer;
        uint32_t seqId = xfer->seqId;
        xspi_xfer_t cmdXfer = *xfer;

        // Assumpt the last sequence is read if seqNum more than one
        if (xfer->seqNum > 1U)
        {
            cmdXfer.seqNum = xfer->seqNum - 1U;
            seqId = xfer->seqId + cmdXfer.seqNum;
        }

        while (rxSize > 0)
        {
            if (xfer->seqNum > 1U)
            {
                xspi_xfer_cmd(instance, &cmdXfer);
            }

            uint32_t rxRoundSize = (rxSize >= XSPI_IPS_READ_BUFFER_SIZE) ? XSPI_IPS_READ_BUFFER_SIZE : rxSize;
            uint32_t ipcr = XSPI_SFP_TG_IPCR_IDATSZ(ALIGN_UP(rxRoundSize, 2U)) | XSPI_SFP_TG_IPCR_SEQID(seqId);
#if XSPI_FEATURE_HAS_PARALLEL_MODE
            ipcr |= XSPI_SFP_TG_IPCR_PAR_EN(xfer->isParallelModeEnable);
#endif
            register int32_t xferRemainingSize = (int32_t)rxRoundSize;
            // Set Half RX FIFO size as Watermark size
            uint32_t watermark = sizeof(base->RBDR) / sizeof(base->RBDR[0]) / 2U;
            uint32_t burst_rx_size = sizeof(base->RBDR) / 2U;

            // RX buffer content is read using the IP bus registers
            base->RBCT = XSPI_RBCT_WMRK(watermark - 1U);

            xspi_clear_error_status(base);

            // Clear FIFO before read
            xspi_clear_ip_rxfifo(base);

            // Check the TG queue that is selected for transfer is empty
            status = xspi_wait_busy(&base->TGSFARS, XSPI_TGSFARS_VLD_MASK);
            if (status != kStatus_Success)
            {
                break;
            }

            base->SFP_TG_SFAR = xspi_get_amba_addr_with_offset(instance, baseAddress);

            // Start Read
            base->SFP_TG_IPCR = ipcr;

            // Fast read
            while (xferRemainingSize >= burst_rx_size)
            {
                register const volatile uint32_t *rx_fifo_reg = &base->RBDR[0];
                register uint32_t burst_rx_round = burst_rx_size / sizeof(uint32_t);
                // Make sure the RX FIFO contains valid data before read
                if (IS_BITMASK_SET(base->FR, XSPI_FR_RBDF_MASK))
                {
                    while (burst_rx_round-- > 0U)
                    {
                        *xferBufferPtr++ = *rx_fifo_reg++;
                    }
                    xferRemainingSize -= burst_rx_size;
                    // Pop up data to RXFIFO for next read.
                    base->FR = XSPI_FR_RBDF_MASK;
                }
                else
                {
                    // IP command is finished, and no data needs to be received
                    if (!IS_BITMASK_SET(base->SR, XSPI_SR_BUSY_MASK) && !IS_BITMASK_SET(base->FR, XSPI_FR_RBDF_MASK))
                    {
                        break;
                    }
                }
            }

            status = xspi_wait_until_ip_idle(base);
            if (status != kStatus_Success)
            {
                break;
            }

            status = kStatus_Fail;
            // Ensure no error occurs during read
            if ((xferRemainingSize >= burst_rx_size) || IS_BITMASK_SET(base->FR, XSPI_FR_RBOF_MASK) ||
                IS_BITMASK_SET(base->FR, XSPI_FR_ILLINE_MASK))
            {
                break;
            }

            if (xferRemainingSize > 0U)
            {
                register const volatile uint32_t *rx_fifo_reg = &base->RBDR[0];
                // FIFO size must equal to / greater than the remaining size
                uint32_t fifoSize = (4U * ((base->RBSR & XSPI_RBSR_RDBFL_MASK) >> XSPI_RBSR_RDBFL_SHIFT));
                if (fifoSize >= xferRemainingSize)
                {
                    while (xferRemainingSize >= 4U)
                    {
                        *xferBufferPtr++ = *rx_fifo_reg++;
                        xferRemainingSize -= 4U;
                    }
                    // Handle the remaining bytes
                    if (xferRemainingSize > 0U)
                    {
                        uint32_t buf = *rx_fifo_reg;
                        uint8_t *src = (uint8_t *)&buf;
                        uint8_t *dst = (uint8_t *)xferBufferPtr;
                        for (uint32_t index = 0; index < xferRemainingSize; index++)
                        {
                            *dst++ = *src++;
                        }
                    }
                    xferRemainingSize = 0U;
                }
                else
                {
                    break;
                }
            }

            baseAddress += rxRoundSize;
            rxSize -= rxRoundSize;
        }

        // Clear the RX buffer, otherwise qspi_busy_sfm will be always 1
        xspi_clear_ip_rxfifo(base);

        if (rxSize > 0)
        {
            break;
        }

        status = kStatus_Success;

    } while (false);

    return status;
}

//! @brief Set the command via XSPI
static status_t xspi_xfer_cmd(uint32_t instance, xspi_xfer_t *xfer)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if (base == NULL)
        {
            break;
        }

        for (uint32_t i = 0; i < xfer->seqNum; i++)
        {
            xspi_clear_error_status(base);

            uint32_t ipcr = XSPI_SFP_TG_IPCR_SEQID(xfer->seqId + i);
#if XSPI_FEATURE_HAS_PARALLEL_MODE
            ipcr |= XSPI_SFP_TG_IPCR_PAR_EN(xfer->isParallelModeEnable);
#endif
            // Check the TG queue that is selected for transfer is empty
            status = xspi_wait_busy(&base->TGSFARS, XSPI_TGSFARS_VLD_MASK);
            if (status != kStatus_Success)
            {
                break;
            }

            base->SFP_TG_SFAR = xspi_get_amba_addr_with_offset(instance, xfer->baseAddress);

            base->SFP_TG_IPCR = ipcr;

            status = xspi_wait_until_ip_idle(base);
            if (status != kStatus_Success)
            {
                break;
            }
        }
    } while (false);

    return status;
}

//!@brief Perform xSpi command
status_t xspi_command_xfer(uint32_t instance, xspi_xfer_t *xfer)
{
    status_t status = kStatus_InvalidArgument;
    XSPI_Type *base = xspi_get_module_base(instance);

    do
    {
        if ((base == NULL) || (xfer == NULL) || (xfer->operation >= kxSpiOperation_End) ||
            ((xfer->operation == kxSpiOperation_Read) && !IS_ALIGNED(xfer->rxBuffer, sizeof(uint32_t))) ||
            ((xfer->operation == kxSpiOperation_Write) && !IS_ALIGNED(xfer->txBuffer, sizeof(uint32_t))))
        {
            break;
        }

        status = xspi_wait_until_ip_idle(base);
        if (status != kStatus_Success)
        {
            break;
        }

        switch (xfer->operation)
        {
            case kxSpiOperation_Read:
                status = xspi_xfer_read(instance, xfer);
                break;
            case kxSpiOperation_Write:
                status = xspi_xfer_write(instance, xfer);
                break;
            case kxSpiOperation_Config:
                status = xspi_xfer_config(instance, xfer);
                break;
            case kxSpiOperation_Command:
                status = xspi_xfer_cmd(instance, xfer);
                break;
            default:
                // Never reach here
                status = kStatus_InvalidArgument;
                break;
        }
    } while (false);

    return status;
}

//!@brief Wait until XSPI IP is idle
status_t xspi_wait_idle(uint32_t instance)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if (base == NULL)
        {
            break;
        }

        // Wait until xSpi controller becomes idle
        status = xspi_wait_busy(&base->SR, XSPI_SR_BUSY_MASK);

    } while (false);

    return status;
}

//!@brief Clear the XSPI buffers
void xspi_clear_cache(uint32_t instance)
{
    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if (base == NULL)
        {
            break;
        }

        // Reset the buffers
        xspi_swreset(base);

    } while (false);
}

#if defined(XSPI_FEATURE_HAS_PARALLEL_MODE) && (XSPI_FEATURE_HAS_PARALLEL_MODE > 0)
//!@brief Extract the data in parallel mode
static status_t xspi_extract_parallel_data(uint32_t *dst0, uint32_t *dst1, uint32_t *src, uint32_t length)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        uint8_t *dst0Byte = (uint8_t *)dst0;
        uint8_t *dst1Byte = (uint8_t *)dst1;
        uint8_t *srcByte = (uint8_t *)src;
        if ((length < 1U) || (length % 2 != 0U) || (dst0 == NULL) || (dst1 == NULL))
        {
            break;
        }

        while (length > 0U)
        {
            *dst0Byte++ = *srcByte++;
            *dst1Byte++ = *srcByte++;
            length -= 2U;
        }
        status = kStatus_Success;

    } while (false);

    return status;
}
#endif // XSPI_FEATURE_HAS_PARALLEL_MODE

//!@brief Wait while the Device is in busy state
status_t xspi_device_wait_busy(uint32_t instance, xspi_mem_config_t *config, bool isParallelMode, uint32_t baseAddr)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        if (config == NULL)
        {
            break;
        }
        uint32_t statusDataBuffer[2] = { 0, 0 };
#if XSPI_FEATURE_HAS_PARALLEL_MODE
        uint32_t status0, status1;
#endif // XSPI_FEATURE_HAS_PARALLEL_MODE
        xspi_xfer_t flashXfer;
        memset(&flashXfer, 0x0, sizeof(xspi_xfer_t));

        uint32_t busyMask = XSPI_BITMASK(config->busyOffset);
        uint32_t busyPolarity = config->busyBitPolarity;

        // Always try to find out the base address  for the parameter "baseAddr"
        uint32_t baseAddrTmp = 0U;
        for (uint32_t i = 0; i < 4U; i++)
        {
            uint32_t lastAddr = baseAddrTmp;
            baseAddrTmp += config->flashArray[i];
            if (baseAddr < baseAddrTmp)
            {
                baseAddr = lastAddr;
                break;
            }
        }

        flashXfer.baseAddress = baseAddr;
        flashXfer.operation = kxSpiOperation_Read;
        flashXfer.seqNum = 1U;
        flashXfer.seqId = CMD_LUT_SEQ_IDX_READSTATUS;
        flashXfer.rxBuffer = &statusDataBuffer[0];
#if XSPI_FEATURE_HAS_PARALLEL_MODE
        flashXfer.rxSize = sizeof(statusDataBuffer);
        flashXfer.isParallelModeEnable = isParallelMode;
#else
        flashXfer.rxSize = sizeof(statusDataBuffer[0]);
#endif

        if (config->busyOffset < 16u)
        {
            flashXfer.rxSize /= 2U;
        }

        // Get the customized Read Status LUT if needed
        if ((config->lutCustomSeqEnable > 0U) && (config->lutCustomSeq[CMD_INDEX_READSTATUS].seqNum > 0U))
        {
            flashXfer.seqId = config->lutCustomSeq[CMD_INDEX_READSTATUS].seqId;
            flashXfer.seqNum = config->lutCustomSeq[CMD_INDEX_READSTATUS].seqNum;
        }
        status =
            xspi_update_lut(instance, flashXfer.seqId, &config->lookupTable[5U * flashXfer.seqId], flashXfer.seqNum);
        if (status != kStatus_Success)
        {
            break;
        }

        // Get the timeout in milliseconds, this function reports timeout if the polling FLASH idle status operation
        // exceeds the timeout threshold
        bool enableTimeoutCheck = (config->timeoutInMs > 0U);
        int64_t remainingUs = config->timeoutInMs * 1000U;

        // Poll the FLASH status register until it is idle
        bool isBusy = false;
        do
        {
            status = xspi_command_xfer(instance, &flashXfer);
            if (status != kStatus_Success)
            {
                break;
            }

#if XSPI_FEATURE_HAS_PARALLEL_MODE
            if (isParallelMode)
            {
                // Extract parallel data to serial data
                xspi_extract_parallel_data(&status0, &status1, statusDataBuffer, sizeof(statusDataBuffer));

                if (busyPolarity == kPolarity_BusyIsLow)
                {
                    isBusy = (IS_BITMASK_SET(~status0, busyMask) || IS_BITMASK_SET(~status1), busyMask);
                }
                else
                {
                    isBusy = (IS_BITMASK_SET(status0, busyMask) || IS_BITMASK_SET(status1, busyMask));
                }
            }
            else
#endif // XSPI_FEATURE_HAS_PARALLEL_MODE
            {
                // Busy bit is 0 if polarity is 1
                if (busyPolarity == kPolarity_BusyIsLow)
                {
                    if (config->busyOffset < 16U)
                    {
                        uint16_t tmp = (uint16_t)statusDataBuffer[0] & 0xffffU;
                        statusDataBuffer[0] = tmp;
                    }
                    isBusy = IS_BITMASK_SET(~statusDataBuffer[0], busyMask);
                }
                else
                {
                    isBusy = IS_BITMASK_SET(statusDataBuffer[0], busyMask);
                }
            }

            if (isBusy && enableTimeoutCheck)
            {
                if (remainingUs > 0U)
                {
                    xspi_sw_delay_us(10U);
                    remainingUs = remainingUs - 10U;
                }
                else
                {
                    status = kStatus_XSPI_DeviceTimeout;
                    break;
                }
            }

        } while (isBusy);

    } while (false);

    return status;
}

//!@brief Update Read Sampling Clock source
void xspi_update_read_clock_source(uint32_t instance, uint32_t src)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);

        if (base == NULL)
        {
            break;
        }

        status = xspi_wait_until_ip_idle(base);
        if (status != kStatus_Success)
        {
            break;
        }

        // Set the RXCLKSRC to the specified source
        base->MCR = (base->MCR & ~XSPI_MCR_DQS_FA_SEL_MASK) | XSPI_MCR_DQS_FA_SEL(src);

        xspi_swreset(base);

    } while (false);
}

//!@brief Set AHB Read Alignment restriction
void xspi_set_ahb_read_alignment(uint32_t instance, ahb_read_alignment_t option)
{
    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if (base == NULL)
        {
            break;
        }

        base->BFGENCR = (base->BFGENCR & ~XSPI_BFGENCR_ALIGN_MASK) | XSPI_BFGENCR_ALIGN((uint32_t)option);

    } while (false);
}

//!@brief Set Page program boundary
void xspi_set_page_program_boundary(uint32_t instance, uint32_t page_size)
{
    do
    {
        XSPI_Type *base = xspi_get_module_base(instance);
        if (base == NULL)
        {
            break;
        }

        // Calculate log2 size
        uint32_t log2 = 0U;
        while (page_size >>= 1)
        {
            log2++;
        }

        base->SFACR = (base->SFACR & ~XSPI_SFACR_PPWB_MASK) | XSPI_SFACR_PPWB(log2);

    } while (false);
}
