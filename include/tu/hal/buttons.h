#pragma once
#include <cstdint>

/// tu-core Hardware Abstraction Layer
/// Buttons Interface
///
/// 2 front-panel push-buttons (TOP / BOT) with 8-bit shift-register debounce.

namespace tu::hal {

struct ButtonEvent {
    bool pressed;        ///< True while held
    bool just_pressed;   ///< True for one cycle on press edge
    bool just_released;  ///< True for one cycle on release edge
};

class ButtonsInterface {
public:
    virtual ~ButtonsInterface() = default;

    virtual void        scan()              = 0;
    virtual ButtonEvent get(uint8_t idx)  const = 0;

    static constexpr int kCount = 2;
};

} // namespace tu::hal
