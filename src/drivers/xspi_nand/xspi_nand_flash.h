/*
 * Copyright 2014-2016 Freescale Semiconductor, Inc.
 * Copyright 2016-2019, 2024-2025 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __XSPI_NAND_FLASH_H__
#define __XSPI_NAND_FLASH_H__

#include "bl_xspi.h"
#include "bootloader_common.h"
#include "fsl_common.h"

/**********************************************************************************************************************
 * Definitions
 *********************************************************************************************************************/

/*! @brief Status for XSPI NAND driver */
enum _serial_nand_status
{
    kStatus_XSPINAND_ReadPageFail = MAKE_STATUS(kStatusGroup_xSPINAND, 0),    /*! < XSPI NAND Read Page Failure */
    kStatus_XSPINAND_ReadCacheFail = MAKE_STATUS(kStatusGroup_xSPINAND, 1),   /*! < XSPI NAND Read Cache Failure */
    kStatus_XSPINAND_EccCheckFail = MAKE_STATUS(kStatusGroup_xSPINAND, 2),    /*! < XSPI NAND ECC Cehck Failure */
    kStatus_XSPINAND_PageLoadFail = MAKE_STATUS(kStatusGroup_xSPINAND, 3),    /*! < XSPI NAND Page Load Failure */
    kStatus_XSPINAND_PageExecuteFail = MAKE_STATUS(kStatusGroup_xSPINAND, 4), /*! < XSPI NAND Page Execute Failure */
    kStatus_XSPINAND_EraseBlockFail = MAKE_STATUS(kStatusGroup_xSPINAND, 5),  /*! < XSPI NAND Erase Block Failure */
    kStatus_XSPINAND_WaitTimeout = MAKE_STATUS(kStatusGroup_xSPINAND, 6),     /*! < XSPI NAND Write Timeout */

    kStatus_XSPINAND_NotSupported = MAKE_STATUS(kStatusGroup_xSPINAND, 7), // PageSize over the max buffer size
    kStatus_XSPINAND_FcbUpdateFail = MAKE_STATUS(kStatusGroup_xSPINAND, 8),
    kStatus_XSPINAND_DbbtUpdateFail = MAKE_STATUS(kStatusGroup_xSPINAND, 9),
    kStatus_XSPINAND_WriteAlignmentError = MAKE_STATUS(kStatusGroup_xSPINAND, 10),
    kStatus_XSPINAND_NotFound = MAKE_STATUS(kStatusGroup_xSPINAND, 11),
};

/*
 *  NAND Command index used for customized LUT entries.
 */
#define NAND_CMD_INDEX_READCHACHE CMD_INDEX_READ
#define NAND_CMD_INDEX_READSTATUS CMD_INDEX_READSTATUS
#define NAND_CMD_INDEX_WRITEENABLE CMD_INDEX_WRITEENABLE
#define NAND_CMD_INDEX_ERASEBLOCK 3
#define NAND_CMD_INDEX_PROGRAMLOAD CMD_INDEX_WRITE
#define NAND_CMD_INDEX_READPAGE 5
#define NAND_CMD_INDEX_READECCSTAT 6
#define NAND_CMD_INDEX_PROGRAMEXECUTE 7
#define NAND_CMD_INDEX_READCACHE_ODD 8
#define NAND_CMD_INDEX_PROGRAMLOAD_ODD 9

/*
 * NAND LUT sequence index used for default LUT assignment
 * NOTE:
 *      The will take effect if the lut sequences are not customized.
 */
/* LUT sequence index for READ cache sequence  */
#define NAND_CMD_LUT_SEQ_IDX_READCACHE CMD_LUT_SEQ_IDX_READ //!< 0
/* LUT sequence index for Read Status sequence */
#define NAND_CMD_LUT_SEQ_IDX_READSTATUS CMD_LUT_SEQ_IDX_READSTATUS //!< 1
/* LUT sequence index for write enable sequence */
#define NAND_CMD_LUT_SEQ_IDX_WRITEENABLE CMD_LUT_SEQ_IDX_WRITEENABLE //!< 3
/* LUT sequence index for Read cache for odd blocks */
#define NAND_CMD_LUT_SEQ_IDX_READCACHE_ODD 4 //!< 4
/* LUT sequence index for erase block */
#define NAND_CMD_LUT_SEQ_IDX_ERASEBLOCK 5 //!< 5
/* LUT sequence index for program load */
#define NAND_CMD_LUT_SEQ_IDX_PROGRAMLOAD CMD_LUT_SEQ_IDX_WRITE //!< 9
/* LUT sequence index for program load for odd blocks */
#define NAND_CMD_LUT_SEQ_IDX_PROGRAMLOAD_ODD 10 //!< 10
/**/
#define NAND_CMD_LUT_SEQ_IDX_READPAGE 11 //!< 11
/* LUT sequence index for read ecc status  */
#define NAND_CMD_LUT_SEQ_IDX_READECCSTAT 13 //!< 13
/* LUT sequence index for program execute */
#define NAND_CMD_LUT_SEQ_IDX_PROGRAMEXECUTE 14 //!< 14

#define NAND_CMD_LUT_FOR_IP_CMD 1 //!< 1 Dedicated LUT Sequence IP for NAND IP Command

//!@brief Serial NAND Command Definitions
enum
{
    kSerialNandCmd_WriteEnable = 0x06,
    kSerialNandCmd_SetFeatures = 0x1F,
    kSerialNandCmd_GetFeatures = 0x0F,
    kSerialNandCmd_PageRead = 0x13,
    kSerialNandCmd_ReadFromCache = 0x0B,
    kSerialNandCmd_ReadFromCacheX4 = 0x6B,
    kSerialNandCmd_ReadId = 0x9F,
    kSerialNandCmd_BlockErase = 0xD8,
    kSerialNandCmd_ProgramLoad = 0x02,
    kSerialNandCmd_ProgramLoadX4 = 0x32,
    kSerialNandCmd_ProgramExecute = 0x10,
};

/*
 *   NAND flash config block over XSPI
 */
typedef struct _xspi_nand_config
{
    xspi_mem_config_t memConfig; //!< [0x000-0x227] Generic Memory configuration block over XSPI
    uint32_t pageDataSize;       //!< [0x228-0x22b] Data Size in one page, usually it is 2048 or 4096
    uint32_t pageTotalSize;      //!< [0x22c-0x22f] Total size in one page, usually, it equals 2 ^ width of column address
    uint32_t pagesPerBlock;      //!< [0x230-0x233] Pages per block
    uint8_t bypassReadStatus;    //!< [0x234-0x234] Bypass Read Status
    uint8_t bypassEccRead;       //!< [0x235-0x235] Bypass ECC check
    uint8_t hasMultiPlanes;      //!< [0x236-0x236] Has multiple planes
    uint8_t skipOddBlocks;       //!< [0x237-0x237] Skip odd blocks
    uint8_t eccCheckCustomEnable; //!< [0x238-0x238] Determine if use the customized ECC check related masks
    uint8_t ipCmdSerialClkFreq;   //!< [0x239-0x239] IP Command Serial Clock Frequency, keep 0
    uint16_t readPageTimeUs;     //!< [0x23a-0x23b] Time needed for read page to cache, effective when bypassReadStatus=1
    uint32_t eccStatusMask;      //!< [0x23c-0x23f] ECC status mask
    uint32_t eccFailureMask;     //!< [0x240-0x243] ECC failure mask
    uint32_t blocksPerDevice;    //!< [0x244-0x247] Blocks per device, not used in ROM
    uint32_t reserved1[8];       //!< [0x248-0x267] Reserved for future use.
} xspi_nand_config_t;

enum
{
    kSerialNandPagesPerBlock_64 = 0,
    kSerialNandPagesPerBlock_128 = 1,
    kSerialNandPagesPerBlock_256 = 2,
    kSerialNandPagesPerBlock_32 = 3,
};

enum
{
    kSerialNandSearchStridePages_64 = 0,
    kSerialNandSearchStridePages_128 = 1,
    kSerialNandSearchStridePages_256 = 2,
    kSerialNandSearchStridePages_32 = 3,
};

enum
{
    kSerialNandPageSize_2KB = 2,
    kSerialNandPageSize_4KB = 4,
};

enum
{
    kSerialNandCfgOption_DeviceType_Quad = 0,
    kSerialNandCfgOption_DeviceType_Octal = 1
};

enum
{
    kSerialNand_ManufacturerID_Micron = 0x2C,
    kSerialNand_ManufacturerID_Macronix = 0xC2,
    kSerialNand_ManufacturerID_Winbond = 0xEF,
};

enum
{
    kSerialNandOption_Tag = 0x0C,
};

enum
{
    kSerialNand_EccCheckMask = 0x30,   // ECC Mask in status register
    kSerialNand_EccFailureMask = 0x20, // ECC failure Mask in status register

    kSerialNandStatus_BusyOffset = 0,
    kSerialNandStatus_EraseFailureOffset = 2,
    kSerialNandStatus_ProgramFailureOffset = 3,
    kSerialNand_MaxPageSize = 8192,
};

typedef struct
{
    union
    {
        struct
        {
            uint32_t max_freq : 4;        //!< Device specific definitions, see System Boot Chapter for more details
            uint32_t page_size_in_kb : 4; //!< 2 - 2048bytes, 4 - 4096 Bytes
            uint32_t pages_per_block : 4; //!< 0 - 64, 1 - 128, 2 - 256, 3 - 32
            uint32_t has_multiplanes : 4; //!< 0 - no , 1 - yes
            uint32_t flash_size : 4;      //!< 0 - 512Mbit, 1 - 1Gbit, 2 - 2Gbit, 4 - 4Gbit, 8 - 8Gbit
            uint32_t device_type : 4;     //!< Device type, 0 - Quad, 1 - Octal
            uint32_t option_size : 4;     //!< Option size : (option_size + 1) * 4 bytes
            uint32_t tag : 4;             //!< Fixed to 0x0C
        } B;
        uint32_t U;
    } option0;

    union
    {
        struct
        {
            uint32_t manufacturer_id : 8; //!< Manufacturer ID
            uint32_t eccFailureMask : 8;  //!< Ecc Failure Mask
            uint32_t eccCheckMask : 8;    //!< Ecc Check Mask
            uint32_t reserved : 8;        //!< Reserved for future use.
        } B;
        uint32_t U;
    } option1;
} serial_nand_config_option_t;

#ifdef __cplusplus
extern "C"
{
#endif

    /**********************************************************************************************************************
     * API
     *********************************************************************************************************************/

    /*
     * !@brief Initialize Serial NAND connected via XSPI
     *
     * This function intializes the Serial NAND deices with specified config parameters
     *
     * @param instance XSPI instance
     * @param config Serial NAND configuration paramters via XSPI
     */
    status_t xspi_nand_init(uint32_t instance, xspi_nand_config_t *config);

    /*
     * !@brief Read content from specified page via XSPI
     *
     * This function reads content from specified page
     *
     * @param instance XSPI instance
     * @param config Serial NAND configuration paramters via XSPI
     * @param pageId Specified page Index
     * @param buffer destination buffer for page read
     * @param length specified length of data to be read
     */
    status_t xspi_nand_read_page(
        uint32_t instance, xspi_nand_config_t *config, uint32_t pageId, uint32_t *buffer, uint32_t length);

    /*
     * !@brief Erase a block from Serial NAND via XSPI
     *
     * This function erase specified block from Serial NAND
     *
     * @param instance XSPI instance
     * @param config Serial NAND configuration paramters via XSPI
     * @param blockId Specified block Index
     */
    //!@brief Erase a Serial NAND Block via XSPI
    status_t xspi_nand_erase_block(uint32_t instance, xspi_nand_config_t *config, uint32_t blockId);

    /*
     * !@brief Erase several pages from Serial NAND via XSPI
     *
     * This function erase specified block from Serial NAND
     *
     * @param instance XSPI instance
     * @param config Serial NAND configuration paramters via XSPI
     * @param pageStart Specified the first page to be erased
     * @param pages Total page counts to be erased.
     */
    status_t xspi_nand_erase(uint32_t instance, xspi_nand_config_t *config, uint32_t pageStart, uint32_t pages);

    /*
     * !@brief Program data to specified page via XSPI
     *
     * This function program content to specified page
     *
     * @param instance XSPI instance
     * @param config Serial NAND configuration paramters via XSPI
     * @param pageId Specified page Index
     * @param src Start pointer for data to be programmed.
     * @param length specified length of data to be programmed
     */
    //!@brief Program data to specified Serial NAND page via XSPI
    status_t xspi_nand_program_page(
        uint32_t instance, xspi_nand_config_t *config, uint32_t pageId, uint32_t *src, uint32_t length);

    //
    status_t xspi_nand_get_fcb_search_cfg(uint32_t *searchCount, uint32_t *searchStride);

    status_t xspi_nand_get_default_cfg_blk(xspi_nand_config_t *config);

    status_t xspi_nand_get_config(uint32_t instance, xspi_nand_config_t *config, serial_nand_config_option_t *option);

    status_t xspi_nand_software_reset(uint32_t instance, xspi_nand_config_t *config, serial_nand_config_option_t *option);

#ifdef __cplusplus
}
#endif

#endif // __XSPI_NAND_FLASH_H__
