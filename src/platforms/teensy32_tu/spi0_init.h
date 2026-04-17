/// Shared SPI0 bus initialization for T_U on Teensy 3.2 @ 120 MHz.
///
/// The SH1106 OLED (CS=pin10) is the only SPI device — T_U has no external DAC.
/// Must be called ONCE before the display is initialized.
///
/// F_BUS = 60 MHz @ 120 MHz (F_CPU/2).
/// Rate  = (60/2) * ((1+1)/2) = 30 MHz — within SH1106 spec.

#pragma once

#include <Arduino.h>
#include <kinetis.h>

namespace tu::platform::teensy32 {

// F_BUS = 60 MHz for Teensy 3.2 at 120 MHz (F_CPU/2).
// PBR(0)=2, BR(0)=2, DBR=divide-by-1 → clock = F_BUS / (PBR*BR) * DBR ≈ 30 MHz.
static constexpr uint32_t kSpiClock =
    SPI_CTAR_PBR(0) | SPI_CTAR_BR(0) | SPI_CTAR_DBR;

inline void spi0_init() {
    SIM_SCGC6 |= SIM_SCGC6_SPI0;

    CORE_PIN11_CONFIG = PORT_PCR_DSE | PORT_PCR_MUX(2);  // MOSI
    CORE_PIN14_CONFIG = PORT_PCR_DSE | PORT_PCR_MUX(2);  // SCK (PTD1, SPI0_SCK alternate — pin13=butR)

    const uint32_t ctar0 = kSpiClock | SPI_CTAR_FMSZ(7);   // 8-bit
    const uint32_t ctar1 = kSpiClock | SPI_CTAR_FMSZ(15);  // 16-bit

    SPI0_MCR = SPI_MCR_MSTR | SPI_MCR_PCSIS(0x1F);
    SPI0_MCR |= SPI_MCR_CLR_RXF | SPI_MCR_CLR_TXF;

    uint32_t mcr = SPI0_MCR;
    if (mcr & SPI_MCR_MDIS) {
        SPI0_CTAR0 = ctar0;
        SPI0_CTAR1 = ctar1;
    } else {
        SPI0_MCR = mcr | SPI_MCR_MDIS | SPI_MCR_HALT;
        SPI0_CTAR0 = ctar0;
        SPI0_CTAR1 = ctar1;
        SPI0_MCR = mcr;
    }
}

} // namespace tu::platform::teensy32
