/*
 * Copyright (c) 2015 Freescale Semiconductor, Inc.
 * Copyright 2016-2020 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#if !defined(__XSPINOR_MEMORY_H__)
#define __XSPINOR_MEMORY_H__

#include "memory.h"
#include "xspi_nor_flash.h"

#if BL_FEATURE_XSPI_NOR_MODULE
////////////////////////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////////////////////////
enum
{
    //! @brief Max page size used to create a page buffer
    kxSpiNorMemory_MaxPageSize = 1024U,
    //! @brief Max total size of NOR FLASH supported by FlexSPI
    kxSpiNorMemory_MaxSize = 256U * 1024 * 1024,
    //! @brief Max Size of SPI NOR alias memory
    kxSpiNorAliasAreaMaxSize = 0x04000000U, // 64MB

    kxSpiNorProgramConfigBlock_Tag = 0x0F,
};

#define MAGIC_NUMBER_XSPI_NOR_PROGRAM_CFG \
    (((uint32_t)kxSpiNorProgramConfigBlock_Tag << 28) | kxSpiNorProgramConfigBlock_Tag)

#define MAGIC_NUMBER_XSPI_NOR_PRECFG \
    (0xcf9 | (kSerialNorCfgOption_Tag << 8) & (kSerialNorCfgOption_Tag << 8))

typedef enum _xspi_nor_property
{
    kxSpiNorProperty_InitStatus = 0,
    kxSpiNorProperty_StartAddress = 1,           //!< Tag used to retrieve start address
    kxSpiNorProperty_TotalFlashSizeInKBytes = 2, //!< Tag used to retrieve total flash size in terms of KByte
    kxSpiNorProperty_PageSize = 3,               //!< Tag used to retrieve page size in terms of byte
    kxSpiNorProperty_SectorSize = 4,             //!< Tag used to retrieve sector size in term of byte
    kxSpiNorProperty_BlockSize = 5,              //!< Tag used to retrieve block size in terms of byte

    kxSpiNorProperty_TotalFlashSize = 0x10, //!< Tag used to retrieve total flash size in terms of byte
} xspi_nor_property_t;

////////////////////////////////////////////////////////////////////////////////
// Prototypes
////////////////////////////////////////////////////////////////////////////////
#if defined(__cplusplus)
extern "C" {
#endif // __cplusplus

//! @name FlexSPI NOR memory
//@{

//! @brief Initialize SPI NOR memory
status_t xspi_nor_mem_init(void);

//! @brief configure SPI NOR memory
status_t xspi_nor_mem_config(uint32_t *config);

//! @brief Read SPI NOR memory.
status_t xspi_nor_mem_read(uint32_t address, uint32_t length, uint8_t *buffer);

//! @brief Write SPI NOR memory.
status_t xspi_nor_mem_write(uint32_t address, uint32_t length, const uint8_t *buffer);

//! @brief Fill SPI NOR memory with a word pattern.
status_t xspi_nor_mem_fill(uint32_t address, uint32_t length, uint32_t pattern);

//! @brief Erase SPI NOR memory
status_t xspi_nor_mem_erase(uint32_t address, uint32_t length);

//! @brief flush cached data to SPI NOR memory
status_t xspi_nor_mem_flush(void);

#if BL_FEATURE_XSPI_ALIAS_AREA
//! @brief Initialize SPI NOR alias
status_t xspi_nor_alias_init(void);

//! @brief Write SPI NOR alias.
status_t xspi_nor_alias_write(uint32_t address, uint32_t length, const uint8_t *buffer);

//! @brief Fill SPI NOR alias with a word pattern.
status_t xspi_nor_alias_fill(uint32_t address, uint32_t length, uint32_t pattern);

//! @brief  Erase SPI NOR alias
status_t xspi_nor_alias_erase(uint32_t address, uint32_t length);
#endif // #if BL_FEATURE_XSPI_ALIAS_AREA

//@}

#if defined(__cplusplus)
}
#endif // __cplusplus

#endif // BL_FEATURE_XSPI_NOR_MODULE
#endif // __XSPINOR_MEMORY_INTERFACE_H__
////////////////////////////////////////////////////////////////////////////////
// EOF
////////////////////////////////////////////////////////////////////////////////
