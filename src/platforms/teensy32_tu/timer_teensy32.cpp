#include "timer_teensy32.h"
#include <IntervalTimer.h>

namespace tu::platform::teensy32 {

namespace {
    IntervalTimer core_timer_;
    IntervalTimer ui_timer_;
}

void TimerImpl::start(uint32_t interval_us, hal::ISRHandler handler) {
    core_timer_.begin(handler, interval_us);
    core_timer_.priority(80);   // Match TU_CORE_TIMER_PRIO from TU_config.h
}

void TimerImpl::start_ui(uint32_t interval_us, hal::ISRHandler handler) {
    ui_timer_.begin(handler, interval_us);
    ui_timer_.priority(128);
}

void TimerImpl::stop()    { core_timer_.end(); }
void TimerImpl::stop_ui() { ui_timer_.end();   }

} // namespace tu::platform::teensy32
