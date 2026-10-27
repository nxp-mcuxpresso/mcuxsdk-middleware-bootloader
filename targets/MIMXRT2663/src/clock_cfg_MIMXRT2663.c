/*
 * Copyright 2018 - 2019, 2025 NXP
 *
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

//#include "bl_semc.h"
#include "fsl_clock_boot.h"
#include "fsl_clock.h"
#include "fusemap.h"
#include "microseconds.h"
#include "property.h"

////////////////////////////////////////////////////////////////////////////////
// Definitions
////////////////////////////////////////////////////////////////////////////////
#define FREQ_1MHz (1000000UL)
#define FREQ_12MHz (12UL * FREQ_1MHz)
#define FREQ_24MHz (24UL * FREQ_1MHz)
#define FREQ_192MHz (192UL * FREQ_1MHz)
#define FREQ_500MHz (500UL * FREQ_1MHz)

////////////////////////////////////////////////////////////////////////////////
// Prototypes
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Code
////////////////////////////////////////////////////////////////////////////////
// See bootloader_common for documentation on this function.
void configure_clocks(bootloader_clock_option_t option)
{
#ifndef BL_TARGET_FPGA
    if (option == kClockOption_EnterBootloader)
    {
        debug_printf("%s: enter bootloader\n", __func__);
        // Power on COMM domain
        SYSCON__PDCON->MDCTRL |= PDCON_MDCTRL_SW(1 << 5u);
        SYSCON__PDCON->PDRUNCFG &= ~PDCON_PDRUNCFG_PDCFG5_MASK; // Power on domain for COMM (PDCFG5)
        SYSCON__PDCON->SWCTRL |= PDCON_SWCTRL_SWTRG(1 << 5u);
        while ((SYSCON__PDCON->PDST & (PDCON_PDST_PDS5_MASK | PDCON_PDST_PDB5_MASK)))
            ;

        SystemCoreClock = CLOCK_GetCoreSysClkFreq();
        SYSCON__POWERCON_SOC_CTRL->CSRCCFG_ACTIVE |=
            POWERCON_SOC_CTRL_CSRCCFG_ACTIVE_CFG_ACTIVE(1 << 5u); // Enable syspll
        SYSCON__POWERCON_SOC_CTRL->SOC_CTRL_STATUS |= POWERCON_SOC_CTRL_SOC_CTRL_STATUS_P_TRG_MASK;
        while (!(SYSCON__CGUANA->CGUA_SYSPLL_STS & CGUANA_CGUA_SYSPLL_STS_SYSPLL_READY_MASK))
            ;
        // Enable SYSPLL_DIV5 output
        SYSCON__CGUANA->CGUA_SYSPLL_PLL1_REG |= 1 << 3u;

        // 200MHz fcuntion clock for uSDHC
        clock_config_t usdhc0_fclk = {
            .clockOff = kCLOCK_On,
            .div = 1,
            .mux = 3, // SYSPLL_DIV5 = 400MHz
        };
        CLOCK_SetRootClock_boot(kCLOCK_COMM_USDHC0_FCLK, &usdhc0_fclk);
        debug_printf("set syspll_div5 to the source of usdhc0_flck\n");
        CLOCK_EnableClock_boot(kCLKGATE_HSP_GPIO0);
        CLOCK_EnableClock_boot(kCLKGATE_HSP_GPIO1);
        CLOCK_EnableClock_boot(kCLKGATE_HSP_GPIO2);
        CLOCK_EnableClock_boot(kCLKGATE_HSP_GPIO3);
    }
    else
    {
        debug_printf("%s: exit bootloader\n", __func__);

        /*
         *  NOTE: Do not restore the clock setting for PLL, CORE, BUS, because the setting impacts the boot
         performance.
         *        The timing impact to other modules during the restoration is also unknown
         */

        // Note: The register restoration for XSPI and uSDHC is complicated, they are not supported
    }
#else
    SystemCoreClock = FPGA_FREQ_CORE;
    SYSCON__PDCON->MDCTRL |= PDCON_MDCTRL_SW(1 << 5u);
    SYSCON__PDCON->PDRUNCFG &= ~PDCON_PDRUNCFG_PDCFG5_MASK; // Power on domain for COMM (PDCFG5)
    SYSCON__PDCON->SWCTRL |= PDCON_SWCTRL_SWTRG(1 << 5u);
    while (SYSCON__PDCON->PDST & (PDCON_PDST_PDS5_MASK | PDCON_PDST_PDB5_MASK))
        ;

    CLOCK_EnableClock(kCLKGATE_HSP_RGPIO0);
    CLOCK_EnableClock(kCLKGATE_HSP_RGPIO1);
    CLOCK_EnableClock(kCLKGATE_HSP_RGPIO2);
    CLOCK_EnableClock(kCLKGATE_HSP_RGPIO3);
    // Enable clock for USDHC0 RESET GPIO
    CLOCK_EnableClock(kCLKGATE_HSP_RGPIO4);
#endif
}

bool usb_clock_init(void)
{
    uint32_t pll_sic = 2u; // Assume default 24MHz XTAL is used
    debug_printf("Bootloader: usb_clock_init()---- Start.\n");

    if (FUSE_USB0_DISABLE_VALUE)
    {
        return false;
    }

    // Enable sxosc with external XTAL as input, Read the xtal configuration from otp shadow and configure the SXOSC
    // Freq
    SYSCON__CGUANA->CGUA_SXOSC_CTRL_REG &= ~CGUANA_CGUA_SXOSC_CTRL_REG_SXOSC_GM_SEL_MASK;
    switch (FUSE_MISC2_XTAL_FREQ_OPT_VALUE)
    {
        case 1u: // 19.2MHz
            pll_sic = 5u;
            SYSCON__CGUANA->CGUA_SXOSC_CTRL_REG |= CGUANA_CGUA_SXOSC_CTRL_REG_SXOSC_GM_SEL(2u);
            break;
        case 2u: // 32MHz
            pll_sic = 0u;
            SYSCON__CGUANA->CGUA_SXOSC_CTRL_REG |= CGUANA_CGUA_SXOSC_CTRL_REG_SXOSC_GM_SEL(4u);
            break;
        case 3u:          // 40MHz
            return false; // Can't be supported.
            // SYSCON__CGUANA->CGUA_SXOSC_CTRL_REG |= CGUANA_CGUA_SXOSC_CTRL_REG_SXOSC_GM_SEL(5u);
            break;
        default:
            pll_sic = 2u;
            SYSCON__CGUANA->CGUA_SXOSC_CTRL_REG |= CGUANA_CGUA_SXOSC_CTRL_REG_SXOSC_GM_SEL(3u);
            break;
    }
    SYSCON__POWERCON_SOC_CTRL->CSRCCFG_ACTIVE |= POWERCON_SOC_CTRL_CSRCCFG_ACTIVE_CFG_ACTIVE(1 << 7u); // Enable SXOSC
    SYSCON__POWERCON_SOC_CTRL->SOC_CTRL_STATUS |= POWERCON_SOC_CTRL_SOC_CTRL_STATUS_P_TRG_MASK;
    SYSCON__CGUANA->CGUA_SXOSC_CTRL_REG |=
        CGUANA_CGUA_SXOSC_CTRL_REG_SXOSC_ACK_FORCE_ON_MASK; // CGUA_SXOSC_CTRL_REG : assert SXOSC_ACK_FORCE_ON to make
                                                            // SXOSC READY go high faster
    // Wait for sxosc ready
    while (!(SYSCON__CGUANA->CGUA_SXOSC_STS & CGUANA_CGUA_SXOSC_STS_SXOSC_READY_MASK))
        ;

    // Set SXOSC as src of OSC_24M
    MAIN__MODCON->IP[67].CFG[0] = 1U; // CLK24M_SEL_CFG to set SXOSC as source of OSC_24M
    debug_printf("cfg address is %x\n", (uint32_t)(&MAIN__MODCON->IP[67].CFG[0]));

    // Enable the USB0 Clock
    CLOCK_EnableClock_boot(kCLKGATE_USB0);

    // PLL_DIV_SEL use default the value 20, which assume 24MHz XOSC is supplied
    // Set the PLL divider
    COMM__USBPHY->PLL_SIC_CLR |= USBPHY_PLL_SIC_PLL_BYPASS_MASK | USBPHY_PLL_SIC_PLL_DIV_SEL_MASK;
    COMM__USBPHY->PLL_SIC_SET |= USBPHY_PLL_SIC_PLL_DIV_SEL(pll_sic);
    // Fit for ticket TKT0610110 update
    COMM__USBPHY->PLL_SIC_SET |= USBPHY_PLL_SIC_PLL_MISC2_CONTROL0_MASK;

    // Enable PLL and regulator
    COMM__USBPHY->PLL_SIC_SET |=
        USBPHY_PLL_SIC_PLL_ENABLE_MASK | USBPHY_PLL_SIC_PLL_REG_ENABLE_MASK | USBPHY_PLL_SIC_PLL_EN_USB_CLKS_MASK;

    // Enable PLL_Power
    COMM__USBPHY->PLL_SIC_SET |= USBPHY_PLL_SIC_PLL_POWER_MASK;
    // Wait for the PLL lock bit, maxium 2ms which is long enough
    while (!(COMM__USBPHY->PLL_SIC & USBPHY_PLL_SIC_PLL_LOCK_MASK))
        ;
    debug_printf("usb0 phy pll is locked successfully. pll_sic = %x\n", COMM__USBPHY->PLL_SIC);

    // clear UTMI CLKGATE, to run the clocks
    COMM__USBPHY->CTRL_CLR |= USBPHY_CTRL_SFTRST_MASK;
    COMM__USBPHY->CTRL_CLR |= USBPHY_CTRL_CLKGATE_MASK;
    // Set to normal mode
    COMM__USBPHY->PWD = 0;
    COMM__USBPHY->CTRL_SET |= USBPHY_CTRL_ENUTMILEVEL2_MASK | USBPHY_CTRL_ENUTMILEVEL3_MASK;
    COMM__USBPHY->CTRL_SET |= USBPHY_CTRL_ENAUTOCLR_CLKGATE_MASK | USBPHY_CTRL_ENAUTOCLR_PHY_PWD_MASK;
    debug_printf("Bootloader: usb_clock_init()---- End.\n");

    return true;
}

//! @brief Gets the clock value used for microseconds driver
uint32_t microseconds_get_clock(void)
{
#ifndef BL_TARGET_FPGA
    return FREQ_192MHz;
#else
    return FPGA_FREQ_BUS;
#endif
}

//! @brief Return uart clock frequency according to instance
uint32_t get_uart_clock(uint32_t instance)
{
#ifndef BL_TARGET_FPGA
    return FREQ_192MHz;
#else
    return FPGA_FREQ_UART;
#endif
}

void spi_clock_gate_enable(uint32_t instance)
{
    // Note: This function is no longer needed, empty function is created to satisfy the memory interface
}

////////////////////////////////////////////////////////////////////////////////
// EOF
////////////////////////////////////////////////////////////////////////////////
