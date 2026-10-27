/*
 * Copyright 2023-2025 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __FSL_XSPI_H__
#define __FSL_XSPI_H__

#include "fsl_common.h"

/**********************************************************************************************************************
 * Definitions
 *********************************************************************************************************************/
#define XSPI_MASTER_ID_DUMMY 0x3F //

#define XSPI_IPS_WRITE_BUFFER_SIZE (1024UL)
#define XSPI_IPS_READ_BUFFER_SIZE (512UL)

#define XSPI_AHB_READ_BUFFER_SIZE (1024UL)
#define XSPI_AHB_READ_BUFFER_SIZE_MIN (8UL)

/* XSPI memory config block related defintions */
#define XSPI_CFG_BLK_TAG (0x42464346UL)     // ascii "FCFB" Big Endian
#define XSPI_CFG_BLK_VERSION (0x56010000UL) // V1.0.0
#define XSPI_CFG_BLK_SIZE (768)

#define kxSpiLowDllDelayCellUnit_Min (65UL)  // 65ps
#define kxSpiLowDllDelayCellUnit_Max (195UL) // 195ps
#define kxSpiHighdllDelayCellUnit_Min (35UL) // 35ps
#define kxSpiHighdllDelayCellUnit_Max (85UL) // 85ps

/* XSPI Feature related definitions */
// #define XSPI_FEATURE_HAS_PARALLEL_MODE 1

/* Lookup table related defintions */
#define CMD_INDEX_READ 0U
#define CMD_INDEX_READSTATUS 1U
#define CMD_INDEX_WRITEENABLE 2U
#define CMD_INDEX_WRITE 4U

#define CMD_LUT_SEQ_IDX_READ 0U
#define CMD_LUT_SEQ_IDX_READSTATUS 1U
#define CMD_LUT_SEQ_IDX_WRITEENABLE 3U
#define CMD_LUT_SEQ_IDX_WRITE 9U

/********* XSPI CMD definitions ***************************/
#define CMD_SDR 0x01U
#define RADDR_SDR 0x02U
#define DUMMY_CYCLE 0x03U
#define MODE8_SDR 0x04U
#define MODE2_SDR 0x05U
#define MODE4_SDR 0x06U
#define READ_SDR 0x07U
#define WRITE_SDR 0x08U
#define JMP_ON_CS 0x09U
#define RADDR_DDR 0x0AU
#define MODE8_DDR 0x0BU
#define MODE2_DDR 0x0CU
#define MODE4_DDR 0x0DU
#define READ_DDR 0x0EU
#define WRITE_DDR 0x0FU
#define DATA_LEARN 0x10U
#define CMD_DDR 0x11U
#define CADDR_SDR 0x12U
#define CADDR_DDR 0x13U
#define JMP_TO_SEQ 0x14U
#define CMD_STOP 0U

/********* XSPI PAD definitions ************/
#define XSPI_1PAD 0U
#define XSPI_2PAD 1U
#define XSPI_4PAD 2U
#define XSPI_8PAD 3U

//!@brief Generate XSPI LUT sequence
#define XSPI_LUT_SEQ(cmd0, pad0, op0, cmd1, pad1, op1)                                                                 \
    (XSPI_LUT_OPRND0(op0) | XSPI_LUT_PAD0(pad0) | XSPI_LUT_INSTR0(cmd0) | XSPI_LUT_OPRND1(op1) | XSPI_LUT_PAD1(pad1) | \
     XSPI_LUT_INSTR1(cmd1))

#define XSPI_LUT_SEQ_REG_MASK (5U)
#define XSPI_LUT_SEQ_REG_INDEX_MAX (80U)

#define XSPI_MAX_CMD_SEQ_NUM (3U)

//!@brief Defintions for XSPI Serial Clock Frequency
enum
{
    kxSpiSerialClk_SafeFreq = 1U,
};

//!@brief XSPI clock configuration type
enum
{
    kxSpiClk_SDR, //!< Clock configure for SDR mode
    kxSpiClk_DDR, //!< Clock configurat for DDR mode
};

//!@brief XSPI Read Sample Clock Source definition
typedef enum _FlashReadSampleClkSource
{
    kxSpiReadSampleClk_LoopbackInternally = 0,
    kxSpiReadSampleClk_LoopbackFromDummyPad = 1,
    kxSpiReadSampleClk_LoopbackFromDqsPad = 2,
    kxSpiReadSampleClk_ExternalInputFromDqsPad = 3,
} xspi_read_sample_clk_t;

//!@brief XSPI IP Error codes
typedef enum _xSpiIpCmdError
{
    kxSpiIpCmdError_NoError = 0,
    kxSpiIpCmdError_DataSizeNotEvenUnderParallelMode = 1,
    kxSpiIpCmdError_JumpOnCsInIpCmd = 2,
    kxSpiIpCmdError_UnknownOpCode = 3,
    kxSpiIpCmdError_SdrDummyInDdrSequence = 4,
    kxSpiIpCmdError_DDRDummyInSdrSequence = 5,
    kxSpiIpCmdError_InvalidAddress = 6,
    kxSpiIpCmdError_SequenceExecutionTimeout = 0x0E,
    kxSpiIpCmdError_FlashBoundaryAcrosss = 0x0F
} xspi_ipcmd_error_t;

/* status code for xspi */
enum _xspi_status
{
    kStatus_XSPI_SequenceExecutionTimeout =
        MAKE_STATUS(kStatusGroup_XSPI, 0),                            //!< Status for Sequence Execution timeout
    kStatus_XSPI_InvalidSequence = MAKE_STATUS(kStatusGroup_XSPI, 1), //!< Status for Invalid Sequence
    kStatus_XSPI_DeviceTimeout = MAKE_STATUS(kStatusGroup_XSPI, 2),   //!< Status for Device timeout
};

//!@brief Misc feature bit definitions
enum
{
    kxSpiMiscOffset_DiffClkEnable = 0,            //!< Bit for Differential clock enable
    kxSpiMiscOffset_Ck2Enable = 1,                //!< Bit for CK2 enable
    kxSpiMiscOffset_ParallelEnable = 2,           //!< Bit for Parallel mode enable
    kxSpiMiscOffset_WordAddressableEnable = 3,    //!< Bit for Word Addressable enable
    kxSpiMiscOffset_SafeConfigFreqEnable = 4,     //!< Bit for Safe Configuration Frequency enable
    kxSpiMiscOffset_PadSettingOverrideEnable = 5, //!< Bit for Pad setting override enable
    kxSpiMiscOffset_DdrModeEnable = 6,            //!< Bit for DDR clock confiuration indication.
    kxSpiMiscOffset_UseValidTimeForAllFreq = 7,   //!< Bit for DLLCR settings under all modes
    kxSpiMiscOffset_SecondPinMux = 8,             //!< Bit for Second Pinmux group
    kxSpiMiscOffset_SecondDqsPinMux = 9,          //!< Bit for Second DQS Pin mux
    kxSpiMiscOffset_WriteMaskEnable = 10,         //!< Bit for Write Mask Enable
    kxSpiMiscOffset_VaribleLatency = 11,          //!< Bit for Hyperram variable latency
    kxSpiMiscOffset_ByteSwap = 12,                //!< Bit for Byte swap
    kxSpiMiscOffset_X16Enable = 13U,              //!< Bit for 16 bit PSRAM
    kxSpiMiscOffset_X16DBCAEnable = 14U,          //!< Bit for 16 bit CA(command-address)
    kxSpiMiscOffset_32BitAddressEnable = 15U,     //!< Bit for 32 bit address mode
    kxSpiMiscOffset_X16ForceA10 = 16U,            //!< Bit for x16 10th address ZERO forcing
    kxSpiMiscOffset_DqsAlignedSdr = 17U,          //!< Bit for DQS aligned with data in SDR mode
};

//!@brief Flash Type Definition
enum
{
    kxSpiDeviceType_SerialNOR = 1,       //!< Flash devices are Serial NOR
    kxSpiDeviceType_SerialNAND = 2,      //!< Flash devices are Serial NAND
    kxSpiDeviceType_SerialRAM = 3,       //!< Flash devices are Serial RAM/HyperFLASH
    kxSpiDeviceType_MCP_NOR_NAND = 0x12, //!< Flash device is MCP device, A1 is Serial NOR, A2 is Serial NAND
    kxSpiDeviceType_MCP_NOR_RAM = 0x13,  //!< Flash deivce is MCP device, A1 is Serial NOR, A2 is Serial RAMs
};

//!@brief Flash Pad Definitions
enum
{
    kSerialFlash_1Pad = 1,
    kSerialFlash_2Pads = 2,
    kSerialFlash_4Pads = 4,
    kSerialFlash_8Pads = 8,
};
//!@brief Polarity of the Busy bit
#define kPolarity_BusyIsHigh (0U)
#define kPolarity_BusyIsLow (1U)

typedef enum _ahb_read_alignment
{
    kxSpiAlignmentNolimit = 0u,
    kxSpiAlignment256B = 1u,
    kxSpiAlignment512B = 2u,
    kxSpiAlignment1KB = 3u,
} ahb_read_alignment_t;

//!@brief XSPI LUT Sequence structure
typedef struct _lut_sequence
{
    uint8_t seqNum; //!< Sequence Number, valid number: 1-16
    uint8_t seqId;  //!< Sequence Index, valid number: 0-15
    uint16_t reserved;
} xspi_lut_seq_t;

//!@brief Flash Configuration Command Type
enum
{
    kDeviceConfigCmdType_Generic,    //!< Generic command, for example: configure dummy cycles, drive strength, etc
    kDeviceConfigCmdType_QuadEnable, //!< Quad Enable command
    kDeviceConfigCmdType_Spi2Xpi,    //!< Switch from SPI to DPI/QPI/OPI mode
    kDeviceConfigCmdType_Xpi2Spi,    //!< Switch from DPI/QPI/OPI to SPI mode
    kDeviceConfigCmdType_Spi2NoCmd,  //!< Switch to 0-4-4/0-8-8 mode
    kDeviceConfigCmdType_Reset,      //!< Reset device command
};

typedef struct
{
    uint8_t time_100ps;  // Data valid time, in terms of 100ps
    uint8_t delay_cells; // Data valid time, in terms of delay cells
} xspi_dll_time_t;

//!@brief XSPI Memory Configuration Block
typedef struct _xSPIConfig
{
    uint32_t tag;               //!< [0x000-0x003] Tag, fixed value 0x42464346UL
    uint32_t version;           //!< [0x004-0x007] Version,[31:24] -'V', [23:16] - Major, [15:8] - Minor, [7:0] - bugfix
    uint32_t reserved0;         //!< [0x008-0x00b] Reserved for future use
    uint8_t readSampleClkSrc;   //!< [0x00c-0x00c] Read Sample Clock Source, valid value: 0/1/3
    uint8_t csHoldTime;         //!< [0x00d-0x00d] CS hold time, default value: 3
    uint8_t csSetupTime;        //!< [0x00e-0x00e] CS setup time, default value: 3
    uint8_t columnAddressWidth; //!< [0x00f-0x00f] Column Address with, for HyperBus protocol, it is fixed to 3, For
    //! Serial NAND, need to refer to datasheet
    uint8_t deviceModeCfgEnable; //!< [0x010-0x010] Device Mode Configure enable flag, 1 - Enable, 0 - Disable
    uint8_t deviceModeType; //!< [0x011-0x011] Specify the configuration command type:Quad Enable, DPI/QPI/OPI switch,
    //! Generic configuration, etc.
    uint16_t waitTimeCfgCommands; //!< [0x012-0x013] Wait time for all configuration commands, unit: 100us, Used for
    //! DPI/QPI/OPI switch or reset command
    xspi_lut_seq_t deviceModeSeq; //!< [0x014-0x017] Device mode sequence info, [7:0] - LUT sequence id, [15:8] - LUt
    //! sequence number, [31:16] Reserved
    uint32_t deviceModeArg;    //!< [0x018-0x01b] Argument/Parameter for device configuration
    uint8_t configCmdEnable;   //!< [0x01c-0x01c] Configure command Enable Flag, 1 - Enable, 0 - Disable
    uint8_t configModeType[3]; //!< [0x01d-0x01f] Configure Mode Type, similar as deviceModeTpe
    xspi_lut_seq_t
        configCmdSeqs[3]; //!< [0x020-0x02b] Sequence info for Device Configuration command, similar as deviceModeSeq
    uint8_t
        dis_wren; //!< [0x02c-0x02c] Disable Write enable sequence for some device such as PSRAM in case time violation
    uint8_t x16DllaSlvFineOffset; //!< [0x02d-0x02d] Fine Offset Delay Elements in Incoming DQS1
    uint8_t maxCsLowInterval;     //!< [0x02e-0x02e] Configure psram tcsm, unit 0.1us
    uint8_t ahbAlignment;      //!< [0x02f-0x02f] //!< AHB Alignment, 00b - No limit, 01b - 256B, 10b - 512B, 11b - 1KB
    uint32_t configCmdArgs[3]; //!< [0x030-0x03b] Arguments/Parameters for device Configuration commands
    uint8_t ahbSplitEn;        //!< [0x03c-0x03c] Enable AHB Transaction Split for PSRAM
    uint8_t reserved2[3];      //!< [0x03d-0x03f] Reserved for future use
    uint32_t controllerMiscOption; //!< [0x040-0x043] Controller Misc Options, see Misc feature bit definitions for more
    //! details
    uint8_t deviceType;    //!< [0x044-0x044] Device Type:  See Flash Type Definition for more details
    uint8_t sflashPadType; //!< [0x045-0x045] Serial Flash Pad Type: 1 - Single, 2 - Dual, 4 - Quad, 8 - Octal
    uint8_t serialClkFreq; //!< [0x046-0x046] Serial Flash Frequencey, device specific definitions, See System Boot
    //! Chapter for more details
    uint8_t lutCustomSeqEnable; //!< [0x047-0x047] LUT customization Enable, it is required if the program/erase cannot
    //! be done using 1 LUT sequence, currently, only applicable to HyperFLASH
    uint32_t reserved3[2]; //!< [0x048-0x04f] Reserved for future use
    union
    {
        uint32_t flashArray[4];
        struct
        {
            uint32_t sflashA1Size; //!< [0x050-0x053] Size of Flash connected to A1
            uint32_t sflashA2Size; //!< [0x054-0x057] Size of Flash connected to A2
            uint32_t sflashB1Size; //!< [0x058-0x05b] Size of Flash connected to B1
            uint32_t sflashB2Size; //!< [0x05c-0x05f] Size of Flash connected to B2
        };
    };
    uint32_t csPadSettingOverride;    //!< [0x060-0x063] CS pad setting override value
    uint32_t sclkPadSettingOverride;  //!< [0x064-0x067] SCK pad setting override value
    uint32_t dataPadSettingOverride;  //!< [0x068-0x06b] data pad setting override value
    uint32_t dqsPadSettingOverride;   //!< [0x06c-0x06f] DQS pad setting override value
    uint32_t timeoutInMs;             //!< [0x070-0x073] Timeout threshold for read status command
    uint32_t commandInterval;         //!< [0x074-0x077] CS deselect interval between two commands
    xspi_dll_time_t dataValidTime[2]; //!< [0x078-0x07b] CLK edge to data valid time for PORT A and PORT B
    uint16_t busyOffset;              //!< [0x07c-0x07d] Busy offset, valid value: 0-31
    uint16_t busyBitPolarity; //!< [0x07e-0x07f] Busy flag polarity, 0 - busy flag is 1 when flash device is busy, 1 -
    //! busy flag is 0 when flash device is busy
    uint32_t lookupTable[90];        //!< [0x080-0x1e7] Lookup table holds Flash command sequences
    xspi_lut_seq_t lutCustomSeq[12]; //!< [0x1e8-0x217] Customizable LUT Sequences
    uint32_t dllCrVal;               //!> [0x218-0x21b] Customizable DLLCR setting
    uint32_t smprVal;                //!> [0x21c-0x21f] Customizable SMPR setting
    uint32_t reserved8[2];           //!< [0x220-0x227] Reserved for future use
} xspi_mem_config_t;

typedef enum _xSPIOperationType
{
    kxSpiOperation_Command, //!< XSPI operation: Only command, both TX and
    //! RX buffer are ignored.
    kxSpiOperation_Config, //!< XSPI operation: Configure device mode, the
    //! TX FIFO size is fixed in LUT.
    kxSpiOperation_Write, //!< XSPI operation: Write,  only TX buffer is
    //! effective
    kxSpiOperation_Read, //!< XSPI operation: Read, only Rx Buffer is
    //! effective.
    kxSpiOperation_End,
} xspi_operation_t;

//!@brief XSPI Transfer Context
typedef struct _xSpiXfer
{
    xspi_operation_t operation; //!< XSPI operation
    uint32_t baseAddress;       //!< XSPI operation base address
    uint32_t seqId;             //!< Sequence Id
    uint32_t seqNum;            //!< Sequence Number
    bool isParallelModeEnable;  //!< Is a parallel transfer
    const uint32_t *txBuffer;   //!< Tx buffer
    uint32_t txSize;            //!< Tx size in bytes
    uint32_t *rxBuffer;         //!< Rx buffer
    uint32_t rxSize;            //!< Rx size in bytes
} xspi_xfer_t;

//!@brief XSPI Clock Type
typedef enum
{
    kxSpiClock_CoreClock,       //!< ARM Core Clock
    kxSpiClock_AhbClock,        //!< AHB clock
    kxSpiClock_SerialRootClock, //!< Serial Root Clock
    kxSpiClock_IpgClock,        //!< IPG clock
} xspi_clock_type_t;

//!@brief Generate bit mask
#define XSPI_BITMASK(bit_offset) (1UL << (bit_offset))

#define IS_BIT_SET(value, bit) (0UL != ((uint32_t)(value) & (1UL << (bit))))
#define IS_BITMASK_SET(value, mask) ((uint32_t)(mask) == ((uint32_t)(value) & (uint32_t)(mask)))
#define SET_BITMASK(expr, mask) ((expr) |= (uint32_t)(mask))
#define CLR_BITMASK(expr, mask) ((expr) &= ~(uint32_t)(mask))
#define IS_ALIGNED(value, alignment) (((uint32_t)(value) % (uint32_t)(alignment)) == 0U)
#define IS_ZERO(expr) ((uint32_t)(expr) == 0U)
#define IS_NONZERO(expr) ((uint32_t)(expr) != 0U)

#ifndef XSPI_ENABLE_OCTAL_FLASH_SUPPORT
#define XSPI_ENABLE_OCTAL_FLASH_SUPPORT (1)
#endif

#ifndef XSPI_ENABLE_NO_CMD_MODE_SUPPORT
#define XSPI_ENABLE_NO_CMD_MODE_SUPPORT (1)
#endif

/**********************************************************************************************************************
 * API
 *********************************************************************************************************************/

#ifdef __cplusplus
extern "C"
{
#endif
    //!@brief Initialize xSPI
    status_t xspi_init(uint32_t instance, xspi_mem_config_t *config);

    //!@brief Send Write enable command to Serial Memory device
    status_t xspi_device_write_enable(uint32_t instance,
                                      xspi_mem_config_t *config,
                                      bool isParallelMode,
                                      uint32_t baseAddr);

    //!@brief Wait until device is idle
    status_t xspi_device_wait_busy(uint32_t instance,
                                   xspi_mem_config_t *config,
                                   bool isParallelMode,
                                   uint32_t baseAddr);

    //!@brief Configure xSPI Lookup table
    status_t xspi_update_lut(uint32_t instance, uint32_t seqIndex, const uint32_t *lutBase, uint32_t numberOfSeq);

    //!@brief Perform xSPI command
    status_t xspi_command_xfer(uint32_t instance, xspi_xfer_t *xfer);

    //!@brief Wait until xSPI controller becomes idle
    status_t xspi_wait_idle(uint32_t instance);

    //!@brief Update Read Sampling Clock source
    void xspi_update_read_clock_source(uint32_t instance, uint32_t src);

    //!@brief Clear xSPI cache
    void xspi_clear_cache(uint32_t instance);

    //!@brief Check whether Pad Setting Override feature is enabled.
    bool xspi_is_padsetting_override_enable(xspi_mem_config_t *config);

    //!@brief Check whether Differential clock feature is enabled.
    bool xspi_is_differential_clock_enable(xspi_mem_config_t *config);

    //!@brief Check whether DDR mode feature is enabled.
    bool xspi_is_ddr_mode_enable(xspi_mem_config_t *config);

    //!@brief CHeck whether the PSRAM x16 mode is enabled or not
    bool xspi_is_x16_psram_enable(xspi_mem_config_t *config);

    //!@brief Check whether Parallel mode feature is enabled.
    bool xspi_is_parallel_mode(xspi_mem_config_t *config);

    //!@brief Check whether device works under word addressable mode
    bool xspi_is_word_addressable(xspi_mem_config_t *config);

    //!@brief Configure xSPI DLL register
    status_t xspi_configure_dll(uint32_t instance, xspi_mem_config_t *config);

    //!@brief Set AHB read page boundary alignment
    void xspi_set_ahb_read_alignment(uint32_t instance, ahb_read_alignment_t option);

    //!@brief Set Page program boundary
    void xspi_set_page_program_boundary(uint32_t instance, uint32_t page_size);

    ////////////////////////////////////////////////////////////////////////////////////////////////
    //
    //          Below APIs are the HAL APIs, which are chip-specific
    //
    ///////////////////////////////////////////////////////////////////////////////////////////////

    //!@brief Get xSPI Clock frequency
    extern status_t xspi_get_clock(uint32_t instance, xspi_clock_type_t type, uint32_t *freq);

    //!@brief Enable clock gate of xSPI
    extern void xspi_clock_gate_enable(uint32_t instance);

    //!@brief Disable clock gate of xSPI
    extern void xspi_clock_gate_disable(uint32_t instance);

    //!@brief Configure IOMUX for xSPI
    extern void xspi_iomux_config(uint32_t instance, xspi_mem_config_t *config);

    //!@brief Update Clock source for XSPI
    extern status_t xspi_update_clock_source(uint32_t instance, uint32_t source);

    //!@brief Configure Clock for xSPI
    extern void xspi_clock_config(uint32_t instance, uint32_t freqOption, uint32_t sampleClkMode);

    //!@brief Set Failfase setting info
    extern status_t xspi_set_failsafe_setting(uint32_t instance, xspi_mem_config_t *config);

    //!@brief Get Maximumn clock frequency
    extern status_t xspi_get_max_supported_freq(uint32_t instance, uint32_t *freq, uint32_t clkMode);

    //!@brief Microsecond delay routines
    extern void xspi_sw_delay_us(uint64_t us);

    //!@brief Update XSPI pad settings
    extern void xspi_update_padsetting(uint32_t instance, xspi_mem_config_t *config, uint32_t driveStrength);

    //!@brief Check whether XSPI clock is enabled or not
    extern bool is_xspi_clock_enabled(uint32_t instance);

    //!@brief Return amba address with offset
    extern uint32_t xspi_get_amba_addr_with_offset(uint32_t instance, uint32_t offset);

#ifdef __cplusplus
}
#endif

#endif
