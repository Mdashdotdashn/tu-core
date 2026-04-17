#include "gpio_teensy32.h"
#include <Arduino.h>

namespace tu::platform::teensy32 {

GPIOImpl::GPIOImpl() = default;

void GPIOImpl::init() {
    for (int i = 0; i < 2; ++i) {
        pinMode(kPins[i], INPUT_PULLUP);
    }
}

void GPIOImpl::scan() {
    const uint8_t current =
        (static_cast<uint8_t>(!digitalReadFast(0)) << 0) |
        (static_cast<uint8_t>(!digitalReadFast(1)) << 1);

    current_state_mask_ = current;
    edge_mask_          = static_cast<uint32_t>(current & ~last_state_mask_);
    last_state_mask_    = current;
}

bool     GPIOImpl::read_input(uint8_t ch)  const { return ((current_state_mask_ >> ch) & 0x1u) != 0; }
uint32_t GPIOImpl::get_edge_mask()         const { return edge_mask_; }

} // namespace tu::platform::teensy32
