#pragma once
#include <cstdint>

/// tu-core Hardware Abstraction Layer
/// Encoders Interface
///
/// 2 rotary encoders (LEFT / RIGHT) with clickable switches.
/// same 2-bit state machine + 8-bit click debounce as oc-core.

namespace tu::hal {

struct EncoderEvent {
    int8_t delta;               ///< +1 CW, -1 CCW, 0 none
    bool   click_pressed;
    bool   click_just_pressed;
    bool   click_just_released;
};

class EncodersInterface {
public:
    virtual ~EncodersInterface() = default;

    virtual void         scan()              = 0;
    virtual EncoderEvent get(uint8_t idx) const = 0;

    static constexpr int kCount = 2;
};

} // namespace tu::hal
