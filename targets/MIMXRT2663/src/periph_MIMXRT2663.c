/*
 * Copyright 2022 NXP
 *
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "bl_context.h"
#include "bl_peripheral_interface.h"
#include "packet/serial_packet.h"

extern void uart_pinmux_config(uint32_t instance, pinmux_type_t pinmux);
extern void spi_pinmux_config(uint32_t instance, pinmux_type_t pinmux);
extern void sdio_slave_pinmux_config(uint32_t instance, pinmux_type_t pinmux);
extern void sai_pinmux_config(uint32_t instance, pinmux_type_t pinmux);

////////////////////////////////////////////////////////////////////////////////
// Variables
////////////////////////////////////////////////////////////////////////////////

#if !BL_CONFIG_LPUART && !BL_CONFIG_LPSPI && !BL_CONFIG_HS_USB_HID
#error At least one peripheral must be enabled!
#endif

//! @brief Peripheral array for MIMXRT1051.
const peripheral_descriptor_t g_peripherals[] = {
#if BL_CONFIG_LPUART_0
    // LPUART0
    { .typeMask = kPeripheralType_UART,
      .instance = 0,
      .pinmuxConfig = uart_pinmux_config,
      .controlInterface = &g_lpuartControlInterface,
      .byteInterface = &g_lpuartByteInterface,
      .packetInterface = &g_framingPacketInterface },
#endif // BL_CONFIG_LPUART_0
#if BL_CONFIG_LPSPI_0
    // LPSPI0
    {
        .typeMask = kPeripheralType_SPISlave,
        .instance = 0,
        .pinmuxConfig = spi_pinmux_config,
        .controlInterface = &g_lpspiControlInterface,
        .byteInterface = &g_lpspiByteInterface,
        .packetInterface = &g_framingPacketInterface,
#if BL_FEATURE_IRQ_NOTIFIER_PIN
        .irqNotifierInterface = &g_irqNotifierInterface,
#endif
    },
#endif // BL_CONFIG_LPSPI_0
#if (BL_CONFIG_HS_USB_HID)
    // USB HID
    { .typeMask = kPeripheralType_USB_HID,
      .instance = 0,
      .pinmuxConfig = NULL,
      .controlInterface = &g_usbHidControlInterface,
      .byteInterface = NULL,
      .packetInterface = &g_usbHidPacketInterface },
#endif    // BL_CONFIG_USB_HID
    { 0 } // Terminator
};

////////////////////////////////////////////////////////////////////////////////
// EOF
////////////////////////////////////////////////////////////////////////////////
