#pragma once
#include <cstdint>

/// tu-core Hardware Abstraction Layer
/// Timer Interface
///
/// Registers and starts the periodic ISR that drives the audio callback.
/// The callback is a plain function pointer (not std::function) — ISR-safe.

namespace tu::hal {

using ISRHandler = void (*)();

class TimerInterface {
public:
    virtual ~TimerInterface() = default;

    /// Start the periodic core ISR.
    /// interval_us: period in microseconds (e.g. 60 for ~16.6 kHz with T_U).
    virtual void start(uint32_t interval_us, ISRHandler handler) = 0;

    /// Start a lower-rate UI/input housekeeping timer (~1 kHz).
    virtual void start_ui(uint32_t interval_us, ISRHandler handler) = 0;

    /// Stop the core ISR timer.
    virtual void stop() = 0;

    /// Stop the UI timer.
    virtual void stop_ui() = 0;
};

} // namespace tu::hal
