/*
 * Copyright 2022 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "bootloader.h"
#include "xspi_nor_flash.h"
#include "xspi_nor_memory.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
extern uint32_t xspi_nor_get_amba_addr();
extern uint32_t xspi_nor_get_alias_addr();
/*******************************************************************************
 * Variables
 ******************************************************************************/

/*******************************************************************************
 * API
 ******************************************************************************/

/*******************************************************************************
 * Code
 ******************************************************************************/
//!@brief Write FlexSPI persistent content
status_t xspi_nor_write_persistent(const uint32_t data)
{
    SYSCON__RESETCON->GPR[2] = data;

    return kStatus_Success;
}
//!@brief Read FlexSPI persistent content
status_t xspi_nor_read_persistent(uint32_t *data)
{
    *data = SYSCON__RESETCON->GPR[2];

    return kStatus_Success;
}

//! @brief Update memory map of xspi NOR Flash
status_t xspi_nor_update_map(void)
{
    status_t status;
    uint32_t totalFlashSize;

    status = xspi_nor_get_property(kxSpiNorProperty_TotalFlashSize, &totalFlashSize);
    if (status != kStatus_Success)
    {
        return status;
    }

    g_memoryMap[kIndexXSPI].memoryProperty = (kMemoryIsExecutable | kMemoryType_FLASH);
    g_memoryMap[kIndexXSPI].startAddress = xspi_nor_get_amba_addr();
    g_memoryMap[kIndexXSPI].endAddress = g_memoryMap[kIndexXSPI].startAddress + totalFlashSize - 1;

    g_memoryMap[kIndexXSPI_NS].memoryProperty = (kMemoryIsExecutable | kMemoryType_FLASH);
    g_memoryMap[kIndexXSPI_NS].startAddress = address_to_nonsecure_address(g_memoryMap[kIndexXSPI].startAddress);
    g_memoryMap[kIndexXSPI_NS].endAddress = address_to_nonsecure_address(g_memoryMap[kIndexXSPI].endAddress);

#if BL_FEATURE_XSPI_ALIAS_AREA
    g_memoryMap[kIndexXSPI_Alias].memoryProperty = kMemoryIsExecutable | kMemoryType_FLASH;
    g_memoryMap[kIndexXSPI_Alias].startAddress = xspi_nor_get_alias_addr();
    g_memoryMap[kIndexXSPI_Alias].endAddress =
        g_memoryMap[kIndexXSPI_Alias].startAddress + MIN(totalFlashSize, kxSpiNorAliasAreaMaxSize) - 1;

    g_memoryMap[kIndexXSPI_Alias_NS].memoryProperty = (kMemoryIsExecutable | kMemoryType_FLASH);
    g_memoryMap[kIndexXSPI_Alias_NS].startAddress =
        address_to_nonsecure_address(g_memoryMap[kIndexXSPI_Alias].startAddress);
    g_memoryMap[kIndexXSPI_Alias_NS].endAddress =
        address_to_nonsecure_address(g_memoryMap[kIndexXSPI_Alias].endAddress);

#endif // #if BL_FEATURE_XSPI_ALIAS_AREA
    return kStatus_Success;
}

#if BL_FEATURE_XSPI_ALIAS_AREA
//! @brief Convert xspi alias address to amba address.
uint32_t xspi_get_map_address(uint32_t aliasAddr)
{
    // Currently for RT1170/RT1160 only
    return aliasAddr + (g_memoryMap[kIndexXSPI].startAddress - g_memoryMap[kIndexXSPI_Alias].startAddress);
}
#endif
