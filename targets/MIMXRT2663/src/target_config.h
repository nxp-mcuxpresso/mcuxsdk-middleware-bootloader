/*
 * Copyright 2018 NXP
 *
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#if !defined(__TARGET_CONFIG_H__)
#define __TARGET_CONFIG_H__

#include "fsl_clock_boot.h"
////////////////////////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////////////////////////
//! FPGA frequency definition
#define FPGA_FREQ_CORE (12000000UL)
#define FPGA_FREQ_BUS (12000000UL)
#define FPGA_FREQ_UART (12000000UL)

//! @brief microseconds configuration.
#define LPIT HSP__LPIT_0
#define kCLOCK_Lpit kCLKGATE_HSP_LPIT0

#define SxMU SENTINEL_MU_APP
#define SxMU_Type SENTINEL_MU_Type

//! @brief Constants for XSPI features.
enum
{
    kxSpi_AhbMemoryMaxSizeMB = (256u * 1024u * 1024u),
};

//!@brief Unique ID constants
enum _uid_constrants
{
    kUniqueId_SizeInBytes = 16,
};

//! @brief Version constants for the target.
enum _target_version_constants
{
    kTarget_Version_Name = 'T',
    kTarget_Version_Major = 1,
    kTarget_Version_Minor = 0,
    kTarget_Version_Bugfix = 0
};

//!@brief PIT backward compatible defintion
#define kCLOCK_Pit kCLOCK_Pit1

//!@brief XSPI clock definitions
enum
{
    kxSpiSerialClk_30MHz = 1,
    kxSpiSerialClk_50MHz = 2,
    kxSpiSerialClk_60MHz = 3,
    kxSpiSerialClk_80MHz = 4,
    kxSpiSerialClk_100MHz = 5,
    kxSpiSerialClk_120MHz = 6,
    kxSpiSerialClk_133MHz = 7,
    kxSpiSerialClk_166MHz = 8,
    kxSpiSerialClk_200MHz = 9,
};

//!@brief XSPI instnaces
enum
{
    kxSpiInstance_0 = 0,
    kxSpiInstance_1 = 1,
};

//!@brief XSPI Boot Clock Source
enum
{
    kxSpiBootClkcSrc = 4,
};

enum
{
    kProduct_USB_PID = 0x0073,
    kProduct_USB_VID = 0x15a2,
};

//!@brief Memory index definitions
enum
{
    kIndexITCM = 0,
    kIndexITCM_NS = 1,
    kIndexDTCM = 2,
    kIndexDTCM_NS = 3,
    kIndexOCRAM = 4,
    kIndexOCRAM_NS = 5,
    kIndexXSPI = 6,
    kIndexXSPI_NS = 7,
    kIndexXSPI_Alias = 8,
    kIndexXSPI_Alias_NS = 9,
};

#define XSPI_FLASH_DUMMY_CYCLE_PROBE_OFFSET (0x400)

//!@brief IMXRT SOC System ID
#define IMXRT_SOC_SYSTEM_ID (0x2661UL)

// #define BUGFIX_INC_VER_RETRIEVER               \
//     {                                          \
//         0x68004801u, 0x47701e40u, 0x575184e8u, \
//     }

#endif // __TARGET_CONFIG_H__
////////////////////////////////////////////////////////////////////////////////
// EOF
////////////////////////////////////////////////////////////////////////////////
