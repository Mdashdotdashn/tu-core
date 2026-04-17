#pragma once
#include "tu/hal/gpio.h"
#include <cstdint>

/// T_U GPIO / trigger input implementation.
/// TR1 = pin 0, TR2 = pin 1. Active-low (INPUT_PULLUP).

namespace tu::platform::teensy32 {

class GPIOImpl : public hal::GPIOInterface {
public:
    GPIOImpl();

    void init();
    void     scan()                         override;
    bool     read_input(uint8_t ch)  const  override;
    uint32_t get_edge_mask()         const  override;

private:
    static constexpr uint8_t kPins[2] = {0, 1};  // TR1=0, TR2=1

    uint8_t  last_state_mask_    = 0;
    uint8_t  current_state_mask_ = 0;
    uint32_t edge_mask_          = 0;
};

} // namespace tu::platform::teensy32
