#pragma once
#include "tu/hal/buttons.h"
#include <cstdint>

/// T_U button implementation.
/// TOP=pin3 (but_top), BOT=pin12 (but_bot). Active-low, INPUT_PULLUP.
/// 8-bit shift-register debounce.

namespace tu::platform::teensy32 {

class ButtonsImpl : public hal::ButtonsInterface {
public:
    void init();
    void scan() override;
    hal::ButtonEvent get(uint8_t idx) const override;

private:
    static constexpr uint8_t kPins[kCount] = {3, 12};  // TOP=3, BOT=12

    uint8_t state_[kCount] = {0xFF, 0xFF};
};

} // namespace tu::platform::teensy32
