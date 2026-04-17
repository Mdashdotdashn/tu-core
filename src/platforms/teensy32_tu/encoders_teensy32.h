#pragma once
#include "tu/hal/encoders.h"
#include <cstdint>

/// T_U encoder implementation.
/// Same pin layout as O_C:
///   LEFT  encoder: A=22, B=21, SW=23
///   RIGHT encoder: A=16, B=15, SW=14
/// All active-low, INPUT_PULLUP.

namespace tu::platform::teensy32 {

class EncodersImpl : public hal::EncodersInterface {
public:
    void init();
    void scan() override;
    hal::EncoderEvent get(uint8_t idx) const override;

private:
    struct EncoderState {
        uint8_t pin_a;
        uint8_t pin_b;
        uint8_t pin_sw;
        uint8_t state_a  = 0xFF;
        uint8_t state_b  = 0xFF;
        uint8_t state_sw = 0xFF;
        int8_t  delta    = 0;
    };

    // A<->B swapped on LEFT to correct physical rotation direction.
    EncoderState enc_[kCount] = {
        {21, 22, 23},  // LEFT:  pins swapped vs schematic to get CW→+1
        {16, 15, 13},  // RIGHT: SW=13=butR (pin14=SPI0_SCK alternate)
    };
};

} // namespace tu::platform::teensy32
