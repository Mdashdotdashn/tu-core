#include "encoders_teensy32.h"
#include <Arduino.h>

namespace tu::platform::teensy32 {

void EncodersImpl::init() {
    for (auto& enc : enc_) {
        pinMode(enc.pin_a,  INPUT_PULLUP);
        pinMode(enc.pin_b,  INPUT_PULLUP);
        pinMode(enc.pin_sw, INPUT_PULLUP);
    }
}

void EncodersImpl::scan() {
    for (auto& enc : enc_) {
        const uint8_t prev_a = enc.state_a;
        enc.state_a  = (enc.state_a  << 1) | static_cast<uint8_t>(digitalReadFast(enc.pin_a));
        enc.state_b  = (enc.state_b  << 1) | static_cast<uint8_t>(digitalReadFast(enc.pin_b));
        enc.state_sw = (enc.state_sw << 1) | static_cast<uint8_t>(digitalReadFast(enc.pin_sw));

        enc.delta = 0;
        // Rising edge on A (active-low: transition from pressed to not-pressed = LSB goes 0→1)
        const bool rising_a = (prev_a & 0x1) && !(enc.state_a & 0x1);
        if (rising_a) {
            enc.delta = (enc.state_b & 0x1) ? +1 : -1;
        }
    }
}

hal::EncoderEvent EncodersImpl::get(uint8_t idx) const {
    const auto& enc = enc_[idx];
    const uint8_t s = enc.state_sw;
    return {
        enc.delta,
        s == 0x00,   // click_pressed
        s == 0x80,   // click_just_pressed
        s == 0x7F,   // click_just_released
    };
}

} // namespace tu::platform::teensy32
