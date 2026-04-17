#pragma once
#include "tu/hal/outputs.h"
#include <cstdint>
#include <array>

/// T_U digital output implementation.
/// CLK1=5, CLK2=6, CLK3=7, CLK4=A14(DAC), CLK5=8, CLK6=2
///
/// CLK4/A14 is dual-purpose: driven as a GPIO digital output (write())
/// OR as the Teensy 3.x internal 12-bit DAC (write_dac()). Only use one
/// at a time. Digital writes on ch 3 are passed through to the GPIO
/// pin as a 4095/0 DAC value for compatibility.

namespace tu::platform::teensy32 {

class OutputsImpl : public hal::OutputsInterface {
public:
    OutputsImpl();

    void init();

    void write(uint8_t ch, bool state) override;
    void write_dac(uint16_t value)     override;

private:
    // CLK1–CLK6 pin assignments (T_U REV1+)
    // CLK4 = A14 = pin 26 on Teensy 3.2 (internal DAC0)
    static constexpr uint8_t kPins[6] = {5, 6, 7, 26, 8, 2};

    bool     last_digital_[6] = {};
    uint16_t last_dac_         = 0;
};

} // namespace tu::platform::teensy32
