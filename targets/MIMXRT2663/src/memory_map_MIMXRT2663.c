/*
 * Copyright 2018 - 2019, 2024 NXP
 *
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "bootloader.h"
#include "memory/memory.h"
#include "memory_config.h"

////////////////////////////////////////////////////////////////////////////////
// Variables
////////////////////////////////////////////////////////////////////////////////
//! @brief Memory map for RT105x.
//!
//! This map is not const because it is updated at runtime with the actual sizes of
//! flash and RAM for the chip we're running on.
//! @note Do not change the index of Flash, SRAM, or QSPI (see memory.h).
memory_map_entry_t g_memoryMap[] = {
    // M85 ITCM SRAM(256KB)
    { .startAddress = M85_ITCM_START_ADDRESS_IN_M85,
      .endAddress = M85_ITCM_END_ADDRESS_IN_M85,
      .memoryProperty = kMemoryIsExecutable | kMemoryType_RAM,
      .memoryId = kMemoryInternal,
      .memoryInterface = &g_normalMemoryInterface },

    // M85 ITCM NS SRAM(256KB)
    { .startAddress = M85_ITCM_NS_START_ADDRESS_IN_M85,
      .endAddress = M85_ITCM_NS_END_ADDRESS_IN_M85,
      .memoryProperty = kMemoryIsExecutable | kMemoryType_RAM,
      .memoryId = kMemoryInternal,
      .memoryInterface = &g_normalMemoryInterface },

    // M85 DTCM SRAM(256KB)
    { .startAddress = M85_DTCM_START_ADDRESS_IN_M85,
      .endAddress = M85_DTCM_END_ADDRESS_IN_M85,
      .memoryProperty = kMemoryIsExecutable | kMemoryType_RAM,
      .memoryId = kMemoryInternal,
      .memoryInterface = &g_normalMemoryInterface },

    // M85 DTCM NS SRAM(256KB)
    { .startAddress = M85_DTCM_NS_START_ADDRESS_IN_M85,
      .endAddress = M85_DTCM_NS_END_ADDRESS_IN_M85,
      .memoryProperty = kMemoryIsExecutable | kMemoryType_RAM,
      .memoryId = kMemoryInternal,
      .memoryInterface = &g_normalMemoryInterface },

    // OCRAM SRAM
    { .startAddress = OCRAM_START_ADDRESS,
      .endAddress = OCRAM_END_ADDRESS, /* Flexible size which will be filled during ROM initialization. */
      .memoryProperty = kMemoryIsExecutable | kMemoryType_RAM,
      .memoryId = kMemoryInternal,
      .memoryInterface = &g_normalMemoryInterface },

    // OCRAM NS SRAM
    { .startAddress = OCRAM_NS_START_ADDRESS,
      .endAddress = OCRAM_NS_END_ADDRESS, /* Flexible size which will be filled during ROM initialization. */
      .memoryProperty = kMemoryIsExecutable | kMemoryType_RAM,
      .memoryId = kMemoryInternal,
      .memoryInterface = &g_normalMemoryInterface },

    // XSPI0
    { .startAddress = XSPI0_START_ADDRESS,
      /* Flexible size which will be filled after XSPI0 initialization. */
      .endAddress = XSPI0_END_ADDRESS,
      .memoryProperty = kMemoryNotExecutable,
      .memoryId = kMemoryxSpiNor,
      .memoryInterface = &g_xspiMemoryInterface },

    // XSPI0 NS
    { .startAddress = XSPI0_NS_START_ADDRESS,
      /* Flexible size which will be filled after XSPI0 initialization. */
      .endAddress = XSPI0_NS_END_ADDRESS,
      .memoryProperty = kMemoryNotExecutable,
      .memoryId = kMemoryxSpiNor,
      .memoryInterface = &g_xspiMemoryInterface },

#if BL_FEATURE_XSPI_ALIAS_AREA
    // XSPI0 Alias
    { .startAddress = XSPI0_ALIAS_START_ADDRESS,
      /* Flexible size which will be filled after XSPI0 initialization. */
      .endAddress = XSPI0_ALIAS_END_ADDRESS,
      .memoryProperty = kMemoryNotExecutable,
      .memoryId = kMemoryxSpiNor,
      .memoryInterface = &g_xspiAliasAreaInterface },

    // XSPI0 Alias NS
    { .startAddress = XSPI0_NS_ALIAS_START_ADDRESS,
      /* Flexible size which will be filled after XSPI0 initialization. */
      .endAddress = XSPI0_NS_ALIAS_END_ADDRESS,
      .memoryProperty = kMemoryNotExecutable,
      .memoryId = kMemoryxSpiNor,
      .memoryInterface = &g_xspiAliasAreaInterface },
#endif
    // Terminator
    { 0 }

};

#if BL_FEATURE_EXPAND_MEMORY
external_memory_map_entry_t g_externalMemoryMap[] = {
#if BL_FEATURE_SPINAND_MODULE
    // SPI NAND memory
    { .memoryId = kMemorySpiNand,
      .status = kStatus_Success,
      .basicUnitCount = 0x10000,
      .basicUnitSize = 2048,
      .memoryInterface = &g_spiNandMemoryInterface },
#endif // BL_FEATURE_SPINAND_MODULE
#if BL_FEATURE_SPI_NOR_EEPROM_MODULE
    // Serial NOR/EEPROM memory
    { .memoryId = kMemorySpiNorEeprom,
      .status = kStatus_Success,
      .basicUnitCount = 0x10000,
      .basicUnitSize = 256,
      .memoryInterface = &g_spiNorEepromMemoryInterface },
#endif // BL_FEATURE_SPI_NOR_EEPROM_MODULE
#if BL_FEATURE_SD_MODULE
    // SD card memory
    { .memoryId = kMemorySDCard,
      .status = kStatus_Success,
      .basicUnitCount = 0,
      .basicUnitSize = 512,
      .memoryInterface = &g_sdMemoryInterface },
#endif // BL_FEATURE_SD_MODULE
#if BL_FEATURE_MMC_MODULE
    // MMC card memory
    { .memoryId = kMemoryMMCCard,
      .status = kStatus_Success,
      .basicUnitCount = 0,
      .basicUnitSize = 512,
      .memoryInterface = &g_mmcMemoryInterface },
#endif // BL_FEATURE_MMC_MODULE
#if BL_FEATURE_SEMC_NAND_MODULE
    // SEMC NAND memory
    { .memoryId = kMemorySemcNand,
      .status = kStatus_Success,
      .basicUnitCount = 0x10000,
      .basicUnitSize = 2048,
      .memoryInterface = &g_semcNandMemoryInterface },
#endif    // BL_FEATURE_SEMC_NAND_MODULE
    { 0 } // Terminator
};
#endif // #if BL_FEATURE_EXPAND_MEMORY

/*******************************************************************************
 * memory_space_MIMXRT2660.c
 ******************************************************************************/
/*
 * Copyright 2021 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "memory_config.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
#define __memory_space_const

typedef struct _memory_space_convert
{
    uint32_t startAddress; /*!< Start address for a memory region.(closed interval) */
    uint32_t endAddress;   /*!< End address for a memory region.(open interval, better for shift operation) */
                           /*
                            * Note: if offset + address is overflow, that means real address < origin address.
                            */
    uint32_t offset;       /*!< Offset of the real address accoring the memory region. */
} memory_space_convert_t;

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
static status_t memory_space_convert(
    memory_space_convert_t *table, uint32_t tableSlot, uint32_t *realAddress, uint32_t origAddress, uint32_t size);

/*******************************************************************************
 * Variables
 ******************************************************************************/
__memory_space_const memory_space_convert_t s_memorySpaceConvertTable[] = {
    { M85_ITCM_START_ADDRESS_IN_M85, M85_ITCM_END_ADDRESS_IN_M85 + 1 /* Open interval. */,
      M85_ITCM_SECURE_ADDRESS_START_IN_S110 }, /* M85 CODE ITCM S */
    { M85_DTCM_START_ADDRESS_IN_M85, M85_DTCM_END_ADDRESS_IN_M85 + 1 /* Open interval. */,
      M85_DTCM_SECURE_ADDRESS_START_IN_S110 }, /* M85 CODE DTCM TCM S */
#if BL_FEATURE_ROMPATCH
    /* Add three empty lines for ROMPATCH to cover the missed regions. */
    { 0x0, 0x0, 0x0 },
    { 0x0, 0x0, 0x0 },
    { 0x0, 0x0, 0x0 },
#endif
};

/*******************************************************************************
 * Code
 ******************************************************************************/
status_t memory_space_convert_m33_to_other(uint32_t *realAddress, uint32_t origAddress, uint32_t size)
{
    return memory_space_convert(s_memorySpaceConvertTable, ARRAY_SIZE(s_memorySpaceConvertTable), realAddress,
                                origAddress, size);
}

static status_t memory_space_convert(
    memory_space_convert_t *table, uint32_t tableSlot, uint32_t *realAddress, uint32_t origAddress, uint32_t size)
{
    // First convert to nonsecure address. In this way, the entries of the table can be reduced.
    uint32_t address = address_to_nonsecure_address(origAddress);

    for (int i = 0; i < tableSlot; i++)
    {
#if BL_FEATURE_ROMPATCH
        if ((table[i].startAddress == 0) && (table[i].endAddress == 0) && (table[i].offset == 0))
        {
            /* Terminate for empty lines. */
            break;
        }
#endif
        if ((address >= table[i].startAddress) && ((address + size) <= table[i].endAddress))
        {
            address += table[i].offset;
            break;
        }
        /*
         * Note: For i.MXRT1170, M7 ITCM and M4 ROMCP alia, M7 DTCM and M4 DTCM are overlapped. If the operation is
         * crossing memory boundaries, return error.
         */
        else if ((address < table[i].endAddress) && ((address + size) > table[i].endAddress))
        {
            return kStatusMemoryRangeInvalid;
        }
        else if ((address < table[i].startAddress) && ((address + size) > table[i].startAddress))
        {
            return kStatusMemoryRangeInvalid;
        }
    }

    *realAddress = address;

    debug_printf("Bootloader: %s, convert address %x to %x, size is %x.\n", __func__, origAddress, address, size);

    return kStatus_Success;
}

////////////////////////////////////////////////////////////////////////////////
// EOF
////////////////////////////////////////////////////////////////////////////////
