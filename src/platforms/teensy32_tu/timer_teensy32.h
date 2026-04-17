#pragma once
#include "tu/hal/timer.h"

/// T_U Timer implementation — wraps Teensy IntervalTimer.

namespace tu::platform::teensy32 {

class TimerImpl : public hal::TimerInterface {
public:
    void start(uint32_t interval_us, hal::ISRHandler handler)    override;
    void start_ui(uint32_t interval_us, hal::ISRHandler handler) override;
    void stop()    override;
    void stop_ui() override;
};

} // namespace tu::platform::teensy32
