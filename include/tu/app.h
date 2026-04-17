#pragma once
#include <cstdint>
#include <array>
#include "tu/hal/display.h"

/// tu-core: User Application Interface
///
/// The only header a user algorithm needs to include.
///
///   audio_callback(in, out)  — real-time ISR, every ~60µs (~16 kHz)
///   idle()                   — background, while(1)
///   draw(display)            — background OLED render
///
/// T_U hardware summary:
///   in.cv[0..3]    — 4 CV inputs (millivolts, calibrated)
///   in.gate[0..1]  — 2 trigger/clock inputs (TR1, TR2)
///   in.gate_edges  — bitmask of rising edges this cycle
///   in.buttons[0]  — TOP button, [1] = BOT button
///   in.encoders[0] — LEFT encoder, [1] = RIGHT encoder
///   out.clk[0..5]  — 6 digital clock/trigger outputs (CLK1–CLK6)
///   out.dac        — 12-bit DAC value for CLK4/A14 when used as CV

namespace tu {

struct ButtonState {
    bool pressed;
    bool just_pressed;
    bool just_released;
};

struct AudioIn {
    /// Calibrated CV inputs in millivolts (e.g. 0 = 0V, 1000 = 1V).
    std::array<int32_t, 4> cv;

    /// Raw 12-bit ADC readings (0–4095).
    std::array<uint32_t, 4> cv_raw;

    /// Logic level of each trigger input (true = high). TR1=[0], TR2=[1].
    std::array<bool, 2> gate;

    /// Bitmask of trigger inputs with a rising edge this cycle.
    uint32_t gate_edges;

    /// TOP=[0], BOT=[1] push-buttons.
    std::array<ButtonState, 2> buttons;

    struct EncoderState {
        int8_t delta;
        bool   click_pressed;
        bool   click_just_pressed;
        bool   click_just_released;
    };
    /// LEFT=[0], RIGHT=[1] encoders.
    std::array<EncoderState, 2> encoders;
};

struct AudioOut {
    /// Digital clock/trigger outputs CLK1–CLK6. true = HIGH, false = LOW.
    std::array<bool, 6> clk;

    /// 12-bit DAC value for CLK4/A14 when used as CV output (0–4095).
    uint16_t dac;
};

/// Base class for user algorithms.
class Application {
public:
    virtual ~Application() = default;

    virtual void init() {}

    /// Called every ~60µs from the hardware ISR (~16 kHz).
    /// MUST be deterministic and complete well under 60µs.
    virtual void audio_callback(const AudioIn& in, AudioOut& out) = 0;

    /// Called from while(1). Safe for UI, Serial, display.
    virtual void idle() {}

    /// Optional OLED drawing hook.
    virtual void draw(hal::DisplayInterface* /*display*/) {}
};

} // namespace tu
