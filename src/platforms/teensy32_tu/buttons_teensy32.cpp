#include "buttons_teensy32.h"
#include <Arduino.h>

namespace tu::platform::teensy32 {

void ButtonsImpl::init() {
    for (int i = 0; i < kCount; ++i) {
        pinMode(kPins[i], INPUT_PULLUP);
        state_[i] = 0xFF;
    }
}

void ButtonsImpl::scan() {
    for (int i = 0; i < kCount; ++i) {
        state_[i] = (state_[i] << 1) | static_cast<uint8_t>(digitalReadFast(kPins[i]));
    }
}

hal::ButtonEvent ButtonsImpl::get(uint8_t idx) const {
    const uint8_t s = state_[idx];
    return {
        s == 0x00,          // pressed: all 8 samples pressed
        s == 0x80,          // just_pressed
        s == 0x7F,          // just_released
    };
}

} // namespace tu::platform::teensy32
