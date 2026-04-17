#pragma once
#include "adc_teensy32.h"
#include "buttons_teensy32.h"
#include "display_teensy32.h"
#include "encoders_teensy32.h"
#include "gpio_teensy32.h"
#include "outputs_teensy32.h"
#include "spi0_init.h"
#include "timer_teensy32.h"
#include "storage_teensy32.h"
#include "tu/calibration.h"
#include "tu/hal/adc.h"
#include "tu/hal/buttons.h"
#include "tu/hal/display.h"
#include "tu/hal/encoders.h"
#include "tu/hal/gpio.h"
#include "tu/hal/outputs.h"
#include "tu/hal/timer.h"
#include "tu/hal/storage.h"

/// T_U hardware platform bundle for Teensy 3.2 @ 120 MHz.
///
/// Call init_all() once from main() before starting the timer.
///
///   HardwarePlatform hw;
///   hw.init_all();
///   runtime.init(hw, app);

namespace tu::platform::teensy32 {

class HardwarePlatform {
public:
    void init_base() {
        spi0_init();  // SPI0 must come first (shared by OLED)
        adc_.init();
        gpio_.init();
        outputs_.init();
        buttons_.init();
        encoders_.init();
    }

    void init_display() {
        display_.init();
    }

    void init_all() {
        init_base();
        init_display();
    }

    void apply_calibration(const tu::calibration::CalibrationData& cal) {
        for (size_t i = 0; i < tu::calibration::kAdcChannelCount; ++i) {
            adc_.set_calibration_points(i,
                cal.adc.points[i].data(),
                tu::calibration::kAdcCalibrationPointCount);
        }
        display_.set_offset(cal.display_offset);
    }

    /// Sample button state before the UI timer starts. Use for boot-time
    /// wizard detection (e.g. hold TOP at power-on to enter calibration).
    /// idx: 0=TOP, 1=BOT
    bool button_held_at_boot(uint8_t idx) {
        for (int i = 0; i < 8; ++i) buttons_.scan();
        return buttons_.get(idx).pressed;
    }

    hal::ADCInterface*      adc()      { return &adc_;      }
    hal::OutputsInterface*  outputs()  { return &outputs_;  }
    hal::GPIOInterface*     gpio()     { return &gpio_;     }
    hal::ButtonsInterface*  buttons()  { return &buttons_;  }
    hal::EncodersInterface* encoders() { return &encoders_; }
    hal::DisplayInterface*  display()  { return &display_;  }
    hal::TimerInterface*    timer()    { return &timer_;    }
    hal::StorageInterface*  storage()  { return &storage_;  }

private:
    ADCImpl      adc_;
    GPIOImpl     gpio_;
    OutputsImpl  outputs_;
    ButtonsImpl  buttons_;
    EncodersImpl encoders_;
    DisplayImpl  display_;
    TimerImpl    timer_;
    StorageImpl  storage_;
};

} // namespace tu::platform::teensy32
