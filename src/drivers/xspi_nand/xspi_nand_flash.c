/*
 * Copyright 2014-2016 Freescale Semiconductor, Inc.
 * Copyright 2016-2019, 2024-2025 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdbool.h>
#include <stdlib.h>
#include "xspi_nand_flash.h"

////////////////////////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Local variables
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Local prototypes
////////////////////////////////////////////////////////////////////////////////
// NAND Check ECC status
static status_t xspi_nand_check_ecc_status(uint32_t instance,
                                           xspi_nand_config_t *config,
                                           uint32_t baseAddress,
                                           bool *isPassed);
// NAND Write Enable
static status_t xspi_nand_write_enable(uint32_t instance, xspi_nand_config_t *config, uint32_t baseAddress);

// NAND Check ID
static status_t xspi_nand_verify_id(uint32_t instance, serial_nand_config_option_t *option, uint8_t *manufacturer_id);

// Check Error status
static status_t xspi_nand_check_error_status(uint32_t instance, xspi_nand_config_t *config, uint32_t baseAddress);

////////////////////////////////////////////////////////////////////////////////
// Codes
////////////////////////////////////////////////////////////////////////////////

status_t xspi_nand_check_ecc_status(uint32_t instance,
                                    xspi_nand_config_t *config,
                                    uint32_t baseAddress,
                                    bool *isCheckPassed)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        if ((config == NULL) || (isCheckPassed == NULL))
        {
            break;
        }
        xspi_xfer_t flashXfer;
        uint32_t eccStatus;
        uint32_t eccCheckMask, eccFailureMask;
        flashXfer.operation = kxSpiOperation_Read;
        flashXfer.seqNum = 1;
        flashXfer.seqId = NAND_CMD_LUT_SEQ_IDX_READECCSTAT;
        flashXfer.isParallelModeEnable = false;

        flashXfer.baseAddress = baseAddress;
        if (config->memConfig.lutCustomSeqEnable)
        {
            flashXfer.seqId = config->memConfig.lutCustomSeq[NAND_CMD_INDEX_READECCSTAT].seqId;
            flashXfer.seqNum = config->memConfig.lutCustomSeq[NAND_CMD_INDEX_READECCSTAT].seqNum;
        }
        flashXfer.rxBuffer = &eccStatus;
        flashXfer.rxSize = 4;

        *isCheckPassed = false;
        xspi_update_lut(instance, NAND_CMD_LUT_FOR_IP_CMD, &config->memConfig.lookupTable[5 * flashXfer.seqId],
                        flashXfer.seqNum);
        flashXfer.seqId = NAND_CMD_LUT_FOR_IP_CMD;
        status = xspi_command_xfer(instance, &flashXfer);
        if (status == kStatus_Success)
        {
            if (config->eccCheckCustomEnable)
            {
                eccCheckMask = config->eccStatusMask;
                eccFailureMask = config->eccFailureMask;
            }
            else
            {
                eccCheckMask = kSerialNand_EccCheckMask;
                eccFailureMask = kSerialNand_EccFailureMask;
            }
            if ((eccStatus & eccCheckMask) != eccFailureMask)
            {
                *isCheckPassed = true;
            }
        }
    } while (0);

    return status;
}

status_t xspi_nand_check_error_status(uint32_t instance, xspi_nand_config_t *config, uint32_t baseAddress)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        if (config == NULL)
        {
            break;
        }
        xspi_xfer_t flashXfer;
        uint32_t statusRegister = 0;
        flashXfer.operation = kxSpiOperation_Read;
        flashXfer.seqNum = 1;
        flashXfer.seqId = NAND_CMD_LUT_SEQ_IDX_READSTATUS;
        flashXfer.isParallelModeEnable = false;

        flashXfer.baseAddress = baseAddress;
        flashXfer.rxBuffer = &statusRegister;
        flashXfer.rxSize = 4;

        xspi_update_lut(instance, NAND_CMD_LUT_FOR_IP_CMD, &config->memConfig.lookupTable[5 * flashXfer.seqId],
                        flashXfer.seqNum);
        flashXfer.seqId = NAND_CMD_LUT_FOR_IP_CMD;
        status = xspi_command_xfer(instance, &flashXfer);
        if (status != kStatus_Success)
        {
            break;
        }

        if (statusRegister & (1 << kSerialNandStatus_EraseFailureOffset))
        {
            status = kStatus_XSPINAND_EraseBlockFail;
            break;
        }

        if (statusRegister & (1 << kSerialNandStatus_ProgramFailureOffset))
        {
            status = kStatus_XSPINAND_PageExecuteFail;
            break;
        }

        status = kStatus_Success;

    } while (0);

    return status;
}

status_t xspi_nand_write_enable(uint32_t instance, xspi_nand_config_t *config, uint32_t baseAddress)
{
    return xspi_device_write_enable(instance, &config->memConfig, false, baseAddress);
}

status_t xspi_nand_init(uint32_t instance, xspi_nand_config_t *config)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        if (config == NULL)
        {
            break;
        }
        status = xspi_init(instance, &config->memConfig);
        if (status != kStatus_Success)
        {
            break;
        }

        if (config->pageDataSize > kSerialNand_MaxPageSize)
        {
            status = kStatus_InvalidArgument;
            break;
        }
        // Configure Lookup table for read
        xspi_update_lut(instance, 0, config->memConfig.lookupTable, 1);

        // Configure page program boundary
        xspi_set_page_program_boundary(instance, config->pageDataSize);
    } while (0);

    return status;
}

status_t xspi_nand_read_page(
    uint32_t instance, xspi_nand_config_t *config, uint32_t pageId, uint32_t *buffer, uint32_t length)
{
    status_t status = kStatus_InvalidArgument;
    do
    {
        if ((config == NULL) || (buffer == NULL) || (length < 1) || (length > config->pageDataSize))
        {
            break;
        }
        uint32_t baseAddress;
        xspi_xfer_t flashXfer;
        bool isEccCheckPass;
        xspi_mem_config_t *xspiConfig = &config->memConfig;
        baseAddress = pageId * config->pageTotalSize;
        flashXfer.baseAddress = baseAddress;
        flashXfer.seqId = NAND_CMD_LUT_SEQ_IDX_READPAGE;
        flashXfer.seqNum = 1;
        if (xspiConfig->lutCustomSeqEnable && xspiConfig->lutCustomSeq[NAND_CMD_INDEX_READPAGE].seqNum)
        {
            flashXfer.seqId = xspiConfig->lutCustomSeq[NAND_CMD_INDEX_READPAGE].seqId;
            flashXfer.seqNum = xspiConfig->lutCustomSeq[NAND_CMD_INDEX_READPAGE].seqNum;
        }
        flashXfer.isParallelModeEnable = false;
        flashXfer.operation = kxSpiOperation_Command;
        xspi_update_lut(instance, NAND_CMD_LUT_FOR_IP_CMD, &config->memConfig.lookupTable[5 * flashXfer.seqId],
                        flashXfer.seqNum);
        flashXfer.seqId = NAND_CMD_LUT_FOR_IP_CMD;
        status = xspi_command_xfer(instance, &flashXfer);
        if (status != kStatus_Success)
        {
            status = kStatus_XSPINAND_ReadPageFail;
            break;
        }

        if (config->bypassReadStatus)
        {
            // Delay several microseconds
            xspi_sw_delay_us(config->readPageTimeUs);
        }
        else
        {
            status = xspi_device_wait_busy(instance, xspiConfig, false, baseAddress);
            if (status != kStatus_Success)
            {
                break;
            }
        }

        xspi_clear_cache(instance);

        if (!config->bypassEccRead)
        {
            status = xspi_nand_check_ecc_status(instance, config, baseAddress, &isEccCheckPass);
            if (status != kStatus_Success)
            {
                break;
            }

            if (!isEccCheckPass)
            {
                status = kStatus_XSPINAND_EccCheckFail;
                break;
            }
        }
        bool need_switch_read_lut = false;
        // Check if the page is in odd blocks if there are multiple planes in the Serial NAND device
        if (config->hasMultiPlanes)
        {
            // Odd blocks, in the plane2
            if ((pageId / config->pagesPerBlock) & 1)
            {
                // Update Read Cache command for page read in Odd blocks
                need_switch_read_lut = true;
                xspi_update_lut(instance, NAND_CMD_LUT_SEQ_IDX_READCACHE,
                                &config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READCACHE_ODD], 1);
            }
        }

        flashXfer.baseAddress = baseAddress;
        flashXfer.isParallelModeEnable = false;
        flashXfer.operation = kxSpiOperation_Read;
        flashXfer.rxBuffer = buffer;
        flashXfer.rxSize = length;
        flashXfer.seqId = NAND_CMD_LUT_SEQ_IDX_READCACHE;
        flashXfer.seqNum = 1;
        status = xspi_command_xfer(instance, &flashXfer);
        if (status != kStatus_Success)
        {
            break;
        }

        if (need_switch_read_lut)
        {
            // Restore Read Cache command for page read in Even blocks
            xspi_update_lut(instance, NAND_CMD_LUT_SEQ_IDX_READCACHE,
                            &config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READCACHE], 1);
        }
    } while (0);

    return status;
}

status_t xspi_nand_erase_block(uint32_t instance, xspi_nand_config_t *config, uint32_t blockId)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        if (config == NULL)
        {
            break;
        }

        uint32_t baseAddress;
        xspi_xfer_t flashXfer;
        bool isEccCheckPassed = false;
        xspi_mem_config_t *xspiConfig = &config->memConfig;

        if (blockId >= config->blocksPerDevice)
        {
            status = kStatus_InvalidArgument;
            break;
        }

        baseAddress = blockId * config->pagesPerBlock * config->pageTotalSize;

        status = xspi_nand_write_enable(instance, config, baseAddress);
        if (status != kStatus_Success)
        {
            break;
        }

        flashXfer.operation = kxSpiOperation_Command;
        flashXfer.isParallelModeEnable = false;
        flashXfer.seqId = NAND_CMD_LUT_SEQ_IDX_ERASEBLOCK;
        flashXfer.seqNum = 1;
        if (xspiConfig->lutCustomSeqEnable && xspiConfig->lutCustomSeq[NAND_CMD_INDEX_ERASEBLOCK].seqNum)
        {
            flashXfer.seqId = xspiConfig->lutCustomSeq[NAND_CMD_INDEX_ERASEBLOCK].seqId;
            flashXfer.seqNum = xspiConfig->lutCustomSeq[NAND_CMD_INDEX_ERASEBLOCK].seqNum;
        }
        flashXfer.baseAddress = baseAddress;
        xspi_update_lut(instance, NAND_CMD_LUT_FOR_IP_CMD, &config->memConfig.lookupTable[5 * flashXfer.seqId],
                        flashXfer.seqNum);
        flashXfer.seqId = NAND_CMD_LUT_FOR_IP_CMD;
        status = xspi_command_xfer(instance, &flashXfer);
        if (status != kStatus_Success)
        {
            status = kStatus_XSPINAND_EraseBlockFail;
            break;
        }

        status = xspi_device_wait_busy(instance, xspiConfig, false, baseAddress);
        if (status != kStatus_Success)
        {
            break;
        }

        status = xspi_nand_check_error_status(instance, config, baseAddress);
        if (status != kStatus_Success)
        {
            break;
        }

        if (!config->bypassEccRead)
        {
            status = xspi_nand_check_ecc_status(instance, config, baseAddress, &isEccCheckPassed);
            if (status != kStatus_Success)
            {
                break;
            }

            if (!isEccCheckPassed)
            {
                status = kStatus_XSPINAND_EccCheckFail;
            }
        }

    } while (0);

    return status;
}

status_t xspi_nand_erase(uint32_t instance, xspi_nand_config_t *config, uint32_t pageStart, uint32_t pages)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        uint32_t aligned_block_start = pageStart / config->pagesPerBlock;
        uint32_t aligned_block_end = (pageStart + pages + config->pagesPerBlock - 1) / config->pagesPerBlock;

        while (aligned_block_start < aligned_block_end)
        {
            status = xspi_nand_erase_block(instance, config, aligned_block_start);
            if (status != kStatus_Success)
            {
                return status;
            }

            aligned_block_start += 1;
        }

    } while (0);

    return status;
}

status_t xspi_nand_program_page(
    uint32_t instance, xspi_nand_config_t *config, uint32_t pageId, uint32_t *src, uint32_t length)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        if ((config == NULL) || (src == NULL) || (length < 1))
        {
            break;
        }

        uint32_t baseAddress;
        xspi_xfer_t flashXfer;
        bool isEccCheckPassed = false;
        xspi_mem_config_t *xspiConfig = &config->memConfig;
        baseAddress = pageId * config->pageTotalSize;

        xspi_nand_write_enable(instance, config, baseAddress);

        // Send Page load command
        flashXfer.baseAddress = baseAddress;
        flashXfer.isParallelModeEnable = false;
        flashXfer.txBuffer = src;
        flashXfer.txSize = length;

        flashXfer.operation = kxSpiOperation_Write;
        flashXfer.seqId = NAND_CMD_LUT_SEQ_IDX_PROGRAMLOAD;
        flashXfer.seqNum = 1;
        if (xspiConfig->lutCustomSeqEnable && xspiConfig->lutCustomSeq[NAND_CMD_INDEX_PROGRAMLOAD].seqNum)
        {
            flashXfer.seqId = xspiConfig->lutCustomSeq[NAND_CMD_INDEX_PROGRAMLOAD].seqId;
            flashXfer.seqNum = xspiConfig->lutCustomSeq[NAND_CMD_INDEX_PROGRAMLOAD].seqNum;
        }

        // If device has multiple planes and current page is in odd block
        if (config->hasMultiPlanes && ((pageId / config->pagesPerBlock) & 1))
        {
            flashXfer.seqId = NAND_CMD_LUT_SEQ_IDX_PROGRAMLOAD_ODD;

            if (xspiConfig->lutCustomSeqEnable && xspiConfig->lutCustomSeq[NAND_CMD_INDEX_PROGRAMLOAD_ODD].seqNum)
            {
                flashXfer.seqId = xspiConfig->lutCustomSeq[NAND_CMD_INDEX_PROGRAMLOAD_ODD].seqId;
                flashXfer.seqNum = xspiConfig->lutCustomSeq[NAND_CMD_INDEX_PROGRAMLOAD_ODD].seqNum;
            }
        }

        xspi_update_lut(instance, NAND_CMD_LUT_FOR_IP_CMD, &config->memConfig.lookupTable[5 * flashXfer.seqId],
                        flashXfer.seqNum);
        flashXfer.seqId = NAND_CMD_LUT_FOR_IP_CMD;
        status = xspi_command_xfer(instance, &flashXfer);
        if (status != kStatus_Success)
        {
            status = kStatus_XSPINAND_PageLoadFail;
            break;
        }

        // Send Program Execute command
        flashXfer.operation = kxSpiOperation_Command;
        flashXfer.seqId = NAND_CMD_LUT_SEQ_IDX_PROGRAMEXECUTE;
        flashXfer.seqNum = 1;
        if (xspiConfig->lutCustomSeqEnable)
        {
            flashXfer.seqId = xspiConfig->lutCustomSeq[NAND_CMD_INDEX_PROGRAMEXECUTE].seqId;
            flashXfer.seqNum = xspiConfig->lutCustomSeq[NAND_CMD_INDEX_PROGRAMEXECUTE].seqNum;
        }
        xspi_update_lut(instance, NAND_CMD_LUT_FOR_IP_CMD, &config->memConfig.lookupTable[5 * flashXfer.seqId],
                        flashXfer.seqNum);
        flashXfer.seqId = NAND_CMD_LUT_FOR_IP_CMD;
        status = xspi_command_xfer(instance, &flashXfer);
        if (status != kStatus_Success)
        {
            status = kStatus_XSPINAND_PageExecuteFail;
            break;
        }

        // Wait until the program operation is complete.
        status = xspi_device_wait_busy(instance, xspiConfig, false, baseAddress);
        if (status != kStatus_Success)
        {
            break;
        }

        status = xspi_nand_check_error_status(instance, config, baseAddress);
        if (status != kStatus_Success)
        {
            break;
        }

        if (!config->bypassEccRead)
        {
            status = xspi_nand_check_ecc_status(instance, config, baseAddress, &isEccCheckPassed);
            if (status != kStatus_Success)
            {
                break;
            }

            if (!isEccCheckPassed)
            {
                status = kStatus_XSPINAND_EccCheckFail;
            }
        }

    } while (0);

    return status;
}

status_t xspi_nand_verify_id(uint32_t instance, serial_nand_config_option_t *option, uint8_t *manufacturer_id)
{
    status_t status = kStatus_InvalidArgument;
    uint32_t id = 0;

    xspi_xfer_t flashXfer;
    flashXfer.baseAddress = 0;
    flashXfer.isParallelModeEnable = false;
    flashXfer.operation = kxSpiOperation_Read;
    flashXfer.rxBuffer = &id;
    flashXfer.rxSize = 2;
    flashXfer.seqId = NAND_CMD_LUT_FOR_IP_CMD;
    flashXfer.seqNum = 1;

    do
    {
        status = xspi_command_xfer(instance, &flashXfer);
        if (status != kStatus_Success)
        {
            break;
        }

        *manufacturer_id = (uint8_t)(id & 0xFF);

        status = kStatus_XSPINAND_NotFound;

        if ((*manufacturer_id == 0xFF) || (*manufacturer_id == 0x00))
        {
            break;
        }
        if ((option->option0.B.option_size > 0) && (option->option1.B.manufacturer_id > 0) &&
            (*manufacturer_id != option->option1.B.manufacturer_id))
        {
            break;
        }
        status = kStatus_Success;

    } while (0);

    return status;
}

status_t xspi_nand_get_config(uint32_t instance, xspi_nand_config_t *config, serial_nand_config_option_t *option)
{
    status_t status = kStatus_InvalidArgument;

    do
    {
        if ((config == NULL) || (option == NULL))
        {
            break;
        }

        if (option->option0.B.tag != kSerialNandOption_Tag)
        {
            break;
        }

        memset(config, 0, sizeof(xspi_nand_config_t));

        config->memConfig.tag = XSPI_CFG_BLK_TAG;
        config->memConfig.version = XSPI_CFG_BLK_VERSION;
        config->memConfig.deviceType = kxSpiDeviceType_SerialNAND;
        config->memConfig.csHoldTime = 3;
        config->memConfig.csSetupTime = 3;
        config->memConfig.commandInterval = 50;
        config->memConfig.sflashPadType = kSerialFlash_4Pads;
        config->memConfig.readSampleClkSrc = kxSpiReadSampleClk_LoopbackInternally;
        config->memConfig.serialClkFreq = kxSpiSerialClk_SafeFreq;
        config->memConfig.sflashA1Size = 128U * 1024 * 1024 * 2; // Default size: 1Gbit

        status = xspi_nand_init(instance, config);
        if (status != kStatus_Success)
        {
            break;
        }

        status = xspi_nand_software_reset(instance, config, option);
        if (status != kStatus_Success)
        {
            break;
        }

        // Generate Read ID sequence
        uint32_t readIdSeq[5];
        memset(readIdSeq, 0, sizeof(readIdSeq));
        readIdSeq[0] = XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, kSerialNandCmd_ReadId, CMD_SDR, XSPI_1PAD, 0x0),
        readIdSeq[1] = XSPI_LUT_SEQ(READ_SDR, XSPI_1PAD, 0x02, CMD_STOP, XSPI_1PAD, 0);
        xspi_update_lut(instance, NAND_CMD_LUT_FOR_IP_CMD, readIdSeq, 1);

        // Probe device presence by verifying Manufacturer ID
        uint8_t manufacturer_id = 0;
        status = xspi_nand_verify_id(instance, option, &manufacturer_id);
        if (status != kStatus_Success)
        {
            break;
        }

        status = kStatus_InvalidArgument;

        config->memConfig.readSampleClkSrc = kxSpiReadSampleClk_LoopbackFromDqsPad;
        config->memConfig.serialClkFreq = option->option0.B.max_freq;

        uint32_t page_size_in_kb = option->option0.B.page_size_in_kb;
        if ((page_size_in_kb != kSerialNandPageSize_2KB) && (page_size_in_kb != kSerialNandPageSize_4KB))
        {
            break;
        }
        config->pageDataSize = 1024UL * page_size_in_kb;
        config->pageTotalSize = 2 * config->pageDataSize;
        uint32_t pages_per_block = option->option0.B.pages_per_block;
        switch (pages_per_block)
        {
            case kSerialNandPagesPerBlock_64:
                pages_per_block = 64;
                break;
            case kSerialNandPagesPerBlock_128:
                pages_per_block = 128;
                break;
            case kSerialNandPagesPerBlock_256:
                pages_per_block = 256;
                break;
            case kSerialNandPagesPerBlock_32:
                pages_per_block = 32;
                break;
            default:
                break;
        }
        if (pages_per_block < 32)
        {
            break;
        }
        config->pagesPerBlock = pages_per_block;

        if (config->pageDataSize == 4096)
        {
            config->memConfig.columnAddressWidth = 13;
        }
        else
        {
            config->memConfig.columnAddressWidth = 12;
        }

        uint32_t flash_size = option->option0.B.flash_size;
        switch (flash_size)
        {
            case 0:
                flash_size = 64U * 1024 * 1024; /* 512Mbit, 64MB */
                break;
            case 1:
                flash_size = 128U * 1024 * 1024; /* 1GMbit, 128MB */
                break;
            case 2:
                flash_size = 256U * 1024 * 1024; /* 2Gbit, 256MB */
                break;
            case 4:
                flash_size = 512U * 1024 * 1024; /* 4Gbit, 512MB */
                break;
            case 8:
                flash_size = 1024U * 1024 * 1024; /* 8Gbit, 64MB */
                break;
            default:
                break;
        }
        // Invalid Flash size
        if (flash_size < 512)
        {
            break;
        }
        // The size is the actual size * 2
        config->memConfig.sflashA1Size = flash_size * 2;
        config->blocksPerDevice = config->memConfig.sflashA1Size / config->pageTotalSize / config->pagesPerBlock;

        // Feature configuration. such as Enable ECC, Enable QE, Enable BUF, Disable Continue Read
        // Note: ECC is bit4, shared by all vendors
        //       BUF is bit3, only supported by Winbond
        //       QE  is bit0, supported by Macronix and Winbond
        //       Continue Read is bit0, only supported by Micron
        uint32_t featureConfig = 0x19;
        switch (manufacturer_id)
        {
            case kSerialNand_ManufacturerID_Micron:
                featureConfig = 0x10;
                break;
            case kSerialNand_ManufacturerID_Macronix:
                featureConfig = 0x11;
                break;
            case kSerialNand_ManufacturerID_Winbond:
                featureConfig = 0x19;
                break;
            default:
                break;
        }

        if (option->option0.B.device_type == kSerialNandCfgOption_DeviceType_Octal)
        {
            config->memConfig.sflashPadType = kSerialFlash_8Pads;
            config->memConfig.readSampleClkSrc = kxSpiReadSampleClk_ExternalInputFromDqsPad;
            config->memConfig.controllerMiscOption |= XSPI_BITMASK(kxSpiMiscOffset_DdrModeEnable);

            // Write Enable
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_WRITEENABLE] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_8PAD, 0x06, CMD_STOP, XSPI_8PAD, 0);

            // Read Status
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READSTATUS] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_8PAD, 0x0F, CMD_SDR, XSPI_8PAD, 0xC0);
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READSTATUS + 1] =
                XSPI_LUT_SEQ(DUMMY_CYCLE, XSPI_8PAD, 0x07, READ_DDR, XSPI_8PAD, 0x04);

            // Read Page
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READPAGE] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_8PAD, 0x13, RADDR_DDR, XSPI_8PAD, 0x10);

            // Page Program Execute
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_PROGRAMEXECUTE] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_8PAD, 0x10, RADDR_DDR, XSPI_8PAD, 0x10);

            // Erase Block
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_ERASEBLOCK] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_8PAD, 0xD8, RADDR_DDR, XSPI_8PAD, 0x10);

            // Read ECC status
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READECCSTAT] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_8PAD, 0x0F, CMD_SDR, XSPI_8PAD, 0xC0);
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READECCSTAT + 1] =
                XSPI_LUT_SEQ(DUMMY_CYCLE, XSPI_8PAD, 0x07, READ_DDR, XSPI_8PAD, 0x04);

            // Read cache 8X
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READCACHE] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_8PAD, 0x9D, CADDR_DDR, XSPI_8PAD, 0x10);
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READCACHE + 1] =
                XSPI_LUT_SEQ(DUMMY_CYCLE, XSPI_8PAD, 0x08, READ_DDR, XSPI_8PAD, 0x80);

            // Page Program Load 8x
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_PROGRAMLOAD] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_8PAD, 0xC4, CADDR_DDR, XSPI_8PAD, 0x10);
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_PROGRAMLOAD + 1] =
                XSPI_LUT_SEQ(WRITE_DDR, XSPI_8PAD, 0x40, CMD_STOP, XSPI_8PAD, 0);

            // Enable OPI mode
            config->memConfig.deviceModeCfgEnable = true;
            config->memConfig.deviceModeType = kDeviceConfigCmdType_Spi2Xpi;
            config->memConfig.deviceModeArg = 0xE7; // Octal DDR mode with DS
            config->memConfig.deviceModeSeq.seqId = 7;
            config->memConfig.deviceModeSeq.seqNum = 2;
            config->memConfig.waitTimeCfgCommands = 1;

            // Write enable
            config->memConfig.lookupTable[5 * 7 + 0] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x06, CMD_STOP, XSPI_1PAD, 0U);
            // Write Volatile register
            config->memConfig.lookupTable[5 * 8 + 0] = XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x81, CMD_SDR, XSPI_1PAD, 0x00);
            config->memConfig.lookupTable[5 * 8 + 1] = XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x00, CMD_SDR, XSPI_1PAD, 0x00);
            config->memConfig.lookupTable[5 * 8 + 2] = XSPI_LUT_SEQ(WRITE_SDR, XSPI_1PAD, 0x1, CMD_STOP, XSPI_1PAD, 0);

            // Enable Command Configuration
            config->memConfig.configCmdEnable = true;

            // Disable All protection bits
            config->memConfig.configCmdSeqs[0].seqId = 2;
            config->memConfig.configCmdSeqs[0].seqNum = 1;
            config->memConfig.lookupTable[5 * 2 + 0] = XSPI_LUT_SEQ(CMD_SDR, XSPI_8PAD, 0x1F, CMD_SDR, XSPI_8PAD, 0xA0);
            config->memConfig.lookupTable[5 * 2 + 1] = XSPI_LUT_SEQ(WRITE_SDR, XSPI_8PAD, 0x01, CMD_STOP, XSPI_8PAD, 0);
            config->memConfig.configCmdArgs[0] = 0;

            // Enable ECC, Enable QE, Enable BUF
            // Note: ECC is bit4, shared by all vendors
            //       BUF is bit3, only supported by Winbond
            //       QE  is bit0, only supported by Macronix
            config->memConfig.configCmdSeqs[1].seqId = 6;
            config->memConfig.configCmdSeqs[1].seqNum = 1;
            config->memConfig.lookupTable[5 * 6 + 0] = XSPI_LUT_SEQ(CMD_SDR, XSPI_8PAD, 0x1F, CMD_SDR, XSPI_8PAD, 0xB0);
            config->memConfig.lookupTable[5 * 6 + 1] = XSPI_LUT_SEQ(WRITE_SDR, XSPI_8PAD, 0x01, CMD_STOP, XSPI_8PAD, 0);
            config->memConfig.configCmdArgs[1] = featureConfig;
        }
        else
        {
            // Write Enable
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_WRITEENABLE] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x06, CMD_STOP, XSPI_1PAD, 0);

            // Read Status
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READSTATUS] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x0F, CMD_SDR, XSPI_1PAD, 0xC0);
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READSTATUS + 1] =
                XSPI_LUT_SEQ(READ_SDR, XSPI_1PAD, 0x01, CMD_STOP, XSPI_1PAD, 0);

            // Read Page
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READPAGE] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x13, MODE4_SDR, XSPI_1PAD, 0x0);
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READPAGE + 1] =
                XSPI_LUT_SEQ(MODE2_SDR, XSPI_1PAD, 0x0, RADDR_SDR, XSPI_1PAD, 0x12);

            // Page Program Execute
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_PROGRAMEXECUTE] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x10, MODE4_SDR, XSPI_1PAD, 0x0);
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_PROGRAMEXECUTE + 1] =
                XSPI_LUT_SEQ(MODE2_SDR, XSPI_1PAD, 0x0, RADDR_SDR, XSPI_1PAD, 0x12);

            // Erase Block
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_ERASEBLOCK] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0xD8, MODE4_SDR, XSPI_1PAD, 0x0);
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_ERASEBLOCK + 1] =
                XSPI_LUT_SEQ(MODE2_SDR, XSPI_1PAD, 0x0, RADDR_SDR, XSPI_1PAD, 0x12);

            // Read ECC status
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READECCSTAT] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x0F, CMD_SDR, XSPI_1PAD, 0xC0);
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READECCSTAT + 1] =
                XSPI_LUT_SEQ(READ_SDR, XSPI_1PAD, 0x01, CMD_STOP, XSPI_1PAD, 0);

            // Read cache 4X
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READCACHE] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x6B, CADDR_SDR, XSPI_1PAD, 0x10);
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READCACHE + 1] =
                XSPI_LUT_SEQ(DUMMY_CYCLE, XSPI_4PAD, 0x08, READ_SDR, XSPI_4PAD, 0x80);

            // Page Program Load 4x
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_PROGRAMLOAD] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x34, CADDR_SDR, XSPI_1PAD, 0x10);
            config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_PROGRAMLOAD + 1] =
                XSPI_LUT_SEQ(WRITE_SDR, XSPI_4PAD, 0x40, CMD_STOP, XSPI_1PAD, 0);

            config->hasMultiPlanes = false;
            if (option->option0.B.has_multiplanes)
            {
                // Page Program Load Odd 4x
                config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_PROGRAMLOAD_ODD] =
                    XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x34, MODE4_SDR, XSPI_1PAD, 0x01);
                config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_PROGRAMLOAD_ODD + 1] =
                    XSPI_LUT_SEQ(CADDR_SDR, XSPI_1PAD, 0x0c, WRITE_SDR, XSPI_4PAD, 0x40);
                // Read cache odd 4X
                config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READCACHE_ODD] =
                    XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x6B, MODE4_SDR, XSPI_1PAD, 0x01);
                config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READCACHE_ODD + 1] =
                    XSPI_LUT_SEQ(CADDR_SDR, XSPI_1PAD, 0x0C, DUMMY_CYCLE, XSPI_4PAD, 0x08);
                config->memConfig.lookupTable[5 * NAND_CMD_LUT_SEQ_IDX_READCACHE_ODD + 2] =
                    XSPI_LUT_SEQ(READ_SDR, XSPI_4PAD, 0x80, CMD_STOP, XSPI_1PAD, 0);

                config->hasMultiPlanes = true;
            }

            // Enable Command Configuration
            config->memConfig.configCmdEnable = true;

            // Disable All protection bits
            config->memConfig.configCmdSeqs[0].seqId = 2;
            config->memConfig.configCmdSeqs[0].seqNum = 1;
            config->memConfig.lookupTable[5 * 2 + 0] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x1F, CMD_SDR, XSPI_1PAD, 0xA0);
            config->memConfig.lookupTable[5 * 2 + 1] =
                XSPI_LUT_SEQ(WRITE_SDR, XSPI_1PAD, 0x01, CMD_STOP, XSPI_1PAD, 0);
            config->memConfig.configCmdArgs[0] = 0;

            config->memConfig.configCmdSeqs[1].seqId = 6;
            config->memConfig.configCmdSeqs[1].seqNum = 1;
            config->memConfig.lookupTable[5 * 6 + 0] =
                XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0x1F, CMD_SDR, XSPI_1PAD, 0xB0);
            config->memConfig.lookupTable[5 * 6 + 1] =
                XSPI_LUT_SEQ(WRITE_SDR, XSPI_1PAD, 0x01, CMD_STOP, XSPI_1PAD, 0);
            config->memConfig.configCmdArgs[1] = featureConfig;
        }

        bool use_default_ecc_parameters = true;

        config->eccCheckCustomEnable = true;
        if (option->option0.B.option_size > 0)
        {
            if (option->option1.B.eccCheckMask && option->option1.B.eccFailureMask)
            {
                config->eccStatusMask = option->option1.B.eccCheckMask & 0xFFU;
                config->eccFailureMask = option->option1.B.eccFailureMask & 0xFFU;
                use_default_ecc_parameters = false;
            }
        }

        if (use_default_ecc_parameters)
        {
            config->eccStatusMask = kSerialNand_EccCheckMask;
            config->eccFailureMask = kSerialNand_EccFailureMask;
        }

        config->memConfig.deviceType = kxSpiDeviceType_SerialNAND;

        status = kStatus_Success;

    } while (0);

    if (status == kStatus_Success)
    {
        xspi_set_failsafe_setting(instance, &config->memConfig);
    }

    return status;
}

status_t xspi_nand_software_reset(uint32_t instance, xspi_nand_config_t *config, serial_nand_config_option_t *option)
{
    status_t status = kStatus_InvalidArgument;
    xspi_xfer_t xfer;

    do
    {
        uint32_t lut_seq[8];
        memset(&lut_seq, 0, sizeof(lut_seq));

        xfer.baseAddress = 0;
        xfer.isParallelModeEnable = false;
        xfer.operation = kxSpiOperation_Command;
        xfer.seqId = NAND_CMD_LUT_FOR_IP_CMD;

        if (option->option0.B.device_type == kSerialNandCfgOption_DeviceType_Octal)
        {
            // Restore NAND device to the initial state
            lut_seq[0] = XSPI_LUT_SEQ(CMD_SDR, XSPI_8PAD, 0x66, CMD_STOP, XSPI_8PAD, 0);
            lut_seq[4] = XSPI_LUT_SEQ(CMD_SDR, XSPI_8PAD, 0x99, CMD_STOP, XSPI_8PAD, 0);
            xfer.seqNum = 2;
        }
        else
        {
            lut_seq[0] = XSPI_LUT_SEQ(CMD_SDR, XSPI_1PAD, 0xFF, CMD_STOP, XSPI_1PAD, 0);
            xfer.seqNum = 1;
        }

        xspi_update_lut(instance, xfer.seqId, &lut_seq[0], xfer.seqNum);
        status = xspi_command_xfer(instance, &xfer);

        // Delay several ms until device is restored to SPI protocol
        xspi_sw_delay_us(1000);

    } while (0);

    return status;
}