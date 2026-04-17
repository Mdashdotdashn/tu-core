#include "outputs_teensy32.h"
#include <Arduino.h>

namespace tu::platform::teensy32 {

OutputsImpl::OutputsImpl() = default;

void OutputsImpl::init() {
    // CLK1–CLK3, CLK5, CLK6 are plain GPIO outputs
    for (int i = 0; i < 6; ++i) {
        if (i == 3) continue;  // CLK4/A14 handled by DAC
        pinMode(kPins[i], OUTPUT);
        digitalWriteFast(kPins[i], LOW);
    }

    // CLK4/A14: enable Teensy internal 12-bit DAC
    analogWriteResolution(12);
    analogWrite(26, 0);  // pin 26 = A14 (DAC0)
}

void OutputsImpl::write(uint8_t ch, bool state) {
    if (ch >= 6) return;
    if (ch == 3) {
        // Route digital writes on ch3 through the internal DAC
        write_dac(state ? hal::OutputsInterface::kDacMax : 0);
        return;
    }
    digitalWriteFast(kPins[ch], state ? HIGH : LOW);
    last_digital_[ch] = state;
}

void OutputsImpl::write_dac(uint16_t value) {
    last_dac_ = value;
    analogWrite(26, value);  // pin 26 = A14 (DAC0)
}

} // namespace tu::platform::teensy32
