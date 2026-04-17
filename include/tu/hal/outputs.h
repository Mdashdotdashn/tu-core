#pragma once
#include <cstdint>

/// tu-core Hardware Abstraction Layer
/// Digital Outputs Interface
///
/// T_U has 6 clock/trigger outputs:
///   CLK1–CLK5 are plain GPIO (digital high/low at any rate).
///   CLK4 can be overridden with a DAC value (A14 / MK20 DAC0) for CV output.
///
/// write(ch, state) drives a single digital output.
/// write_dac(value) writes to the 12-bit Teensy internal DAC on CLK4/A14.

namespace tu::hal {

class OutputsInterface {
public:
    virtual ~OutputsInterface() = default;

    /// Set a single digital output high (true) or low (false).
    /// ch: 0–5 corresponding to CLK1–CLK6.
    virtual void write(uint8_t ch, bool state) = 0;

    /// Write to the internal 12-bit DAC on the CLK4/A14 pin (ch 3).
    /// value: 0–4095
    virtual void write_dac(uint16_t value) = 0;

    static constexpr int kChannels    = 6;
    static constexpr uint16_t kDacMax = 4095;
};

} // namespace tu::hal
