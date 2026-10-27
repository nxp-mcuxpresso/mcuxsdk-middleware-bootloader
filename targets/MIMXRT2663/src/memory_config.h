/*
 * Copyright 2018, 2024-2025 NXP
 *
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#if !defined(__MEMORY_MAP_H__)
#define __MEMORY_MAP_H__

#include "bootloader_config.h"

////////////////////////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////////////////////////

/* ======================== Size definitions ================================= */
#define SIZE_64B 0x00000040u
#define SIZE_512B 0x0000200u
#define SIZE_1KB 0x00000400u
#define SIZE_4KB (SIZE_1KB * 4u)
#define SIZE_8KB (SIZE_1KB * 8u)
#define SIZE_32KB (SIZE_1KB * 32u)
#define SIZE_40KB (SIZE_1KB * 40u)
#define SIZE_48KB (SIZE_1KB * 48u)
#define SIZE_56KB (SIZE_1KB * 56u)
#define SIZE_64KB (SIZE_1KB * 64u)
#define SIZE_72KB (SIZE_1KB * 72u)
#define SIZE_96KB (SIZE_1KB * 96u)
#define SIZE_128KB (SIZE_1KB * 128u)
#define SIZE_160KB (SIZE_1KB * 160u)
#define SIZE_192KB (SIZE_1KB * 192u)
#define SIZE_224KB (SIZE_1KB * 224u)
#define SIZE_256KB (SIZE_1KB * 256u)
#define SIZE_384KB (SIZE_1KB * 384u)
#define SIZE_448KB (SIZE_1KB * 448u)
#define SIZE_512KB (SIZE_1KB * 512u)
#define SIZE_768KB (SIZE_1KB * 768u)
#define SIZE_1MB (SIZE_1KB * 1024u)
#define SIZE_2MB (SIZE_1MB * 2u)
#define SIZE_4MB (SIZE_1MB * 4u)
#define SIZE_8MB (SIZE_1MB * 8u)
#define SIZE_16MB (SIZE_1MB * 16u)
#define SIZE_32MB (SIZE_1MB * 16u)
#define SIZE_64MB (SIZE_1MB * 64u)
#define SIZE_128MB (SIZE_1MB * 128u)
#define SIZE_256MB (SIZE_1MB * 256u)
#define SIZE_504MB (SIZE_1MB * 504u)
#define SIZE_512MB (SIZE_1MB * 512u)
#define SIZE_1GB (SIZE_1MB * 1024u)

/* ======================== ROM region definitions ================================= */
#define ROM_SIZE (SIZE_192KB)
#define ROM_NS_START_ADDRESS_IN_M85 (0x00800000U)
#define ROM_NS_END_ADDRES_IN_M85 (ROM_NS_START_ADDRESS_IN_M85 + ROM_SIZE - 1U)

#define ROM_START_ADDRESS_IN_M85 (0x10800000U)
#define ROM_END_ADDRESS_IN_M85 (ROM_START_ADDRESS_IN_M85 + ROM_SIZE - 1U)

/* ======================== RAM region definitions ================================= */
/* M85 ITCM */
#define M85_ITCM_SIZE (SIZE_256KB)
#define M85_ITCM_NS_START_ADDRESS_IN_M85 (0x00000000)
#define M85_ITCM_NS_END_ADDRESS_IN_M85 (M85_ITCM_NS_START_ADDRESS_IN_M85 + M85_ITCM_SIZE - 1U)

#define M85_ITCM_START_ADDRESS_IN_M85 (0x10000000)
#define M85_ITCM_END_ADDRESS_IN_M85 (M85_ITCM_START_ADDRESS_IN_M85 + M85_ITCM_SIZE - 1U)

#define M85_ITCM_START_ADDRESS_IN_S110 (0x201C0000)
#define M85_ITCM_END_ADDRESS_IN_S110 (M85_ITCM_START_ADDRESS_IN_S401 + M85_ITCM_SIZE - 1U)
#define M85_ITCM_SECURE_ADDRESS_START_IN_S110 (0x310C0000)

/* M85 DTCM */
#define M85_DTCM_SIZE (SIZE_256KB)
#define M85_DTCM_NS_START_ADDRESS_IN_M85 (0x20000000)
#define M85_DTCM_NS_END_ADDRESS_IN_M85 (M85_DTCM_NS_START_ADDRESS_IN_M85 + M85_DTCM_SIZE - 1U)

#define M85_DTCM_START_ADDRESS_IN_M85 (0x30000000)
#define M85_DTCM_END_ADDRESS_IN_M85 (M85_DTCM_START_ADDRESS_IN_M85 + M85_DTCM_SIZE - 1U)

#define M85_DTCM_START_ADDRESS_IN_S110 (0x21100000)
#define M85_DTCM_END_ADDRESS_IN_S110 (M85_DTCM_START_ADDRESS_IN_S401 + M85_DTCM_SIZE - 1U)
#define M85_DTCM_SECURE_ADDRESS_START_IN_S110 (0x31100000)

/* OCRAM */
#define OCRAM_SIZE (SIZE_768KB)
#define OCRAM_NS_START_ADDRESS (0x22000000U)
#define OCRAM_NS_END_ADDRESS (OCRAM_NS_START_ADDRESS + OCRAM_SIZE - 1U)

#define OCRAM_START_ADDRESS (0x32000000U)
#define OCRAM_END_ADDRESS (OCRAM_START_ADDRESS + OCRAM_SIZE - 1U)

/* XSPI0 */
#define XSPI0_SIZE (SIZE_128MB)
#define XSPI0_NS_START_ADDRESS (0x60000000U)
#define XSPI0_NS_END_ADDRESS (XSPI0_NS_START_ADDRESS + XSPI0_SIZE - 1U)

#define XSPI0_START_ADDRESS (0x70000000U)
#define XSPI0_END_ADDRESS (XSPI0_START_ADDRESS + XSPI0_SIZE - 1U)

/* XSPI0 Alias */
#define XSPI0_ALIAS_SIZE (SIZE_128MB)
#define XSPI0_NS_ALIAS_START_ADDRESS (0x68000000U)
#define XSPI0_NS_ALIAS_END_ADDRESS (XSPI0_NS_ALIAS_START_ADDRESS + XSPI0_ALIAS_SIZE - 1U)

#define XSPI0_ALIAS_START_ADDRESS (0x78000000U)
#define XSPI0_ALIAS_END_ADDRESS (XSPI0_ALIAS_START_ADDRESS + XSPI0_ALIAS_SIZE - 1U)

#endif // __MEMORY_MAP_H__

////////////////////////////////////////////////////////////////////////////////
// EOF
////////////////////////////////////////////////////////////////////////////////
