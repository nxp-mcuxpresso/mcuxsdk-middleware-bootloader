/*
 * Copyright 2018 - 2019 NXP
 *
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

//#include "bl_semc.h"
#include "bootloader.h"
#include "fsl_iomuxc.h"
#include "fsl_llc.h"
#include "fusemap.h"
#include "memory_config.h"
#include "peripherals_pinmux.h"
//#include "fsl_sentinel401.h"
#if BL_FEATURE_EDGELOCK_MODULE
#include "fsl_edgelock.h"
#endif

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
static void update_memory_map(void);

/*******************************************************************************
 * Codes
 ******************************************************************************/
//!@brief Configure IOMUX for SEMC Peripheral

bool is_boot_pin_asserted(void)
{
    // Boot pin for Flash only target
    return false;
}

#if __ICCARM__

size_t __write(int handle, const unsigned char *buf, size_t size)
{
    return size;
}

#endif // __ICCARM__

void update_available_peripherals()
{
    // Flashloader always uses NXP Kboot PID and VID.
}

void init_hardware(void)
{
    // Configure Clocks
    configure_clocks(kClockOption_EnterBootloader);

    llc_config_t llc;
    LLC_GetDefaultConfig(&llc);
    LLC_Init(CMPT__LLC, &llc);

    update_memory_map();

    // SENTINEL_Init(SxMU);

    //    CLOCK_EnableClock(kCLOCK_Usb);
}

void deinit_hardware(void)
{
    // CLOCK_DisableClock(kCLOCK_Usb);
}

void update_memory_map(void)
{
    g_memoryMap[kIndexOCRAM].endAddress += SIZE_224KB;
    g_memoryMap[kIndexOCRAM_NS].endAddress += SIZE_224KB;
}

//!@brief Get the hab status.
habstatus_option_t get_hab_status()
{
    if (FUSE_XSPI_NOR_ENC_XIP_EN_VALUE)
    {
        return kHabStatus_Close;
    }
    else
    {
        return kHabStatus_Open;
    }
}

////////////////////////////////////////////////////////////////////////////////
// EOF
////////////////////////////////////////////////////////////////////////////////
