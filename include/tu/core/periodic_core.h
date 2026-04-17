#pragma once
#include <cstdint>
#include <array>
#include "tu/hal/adc.h"
#include "tu/hal/gpio.h"
#include "tu/hal/outputs.h"

/// tu-core: PeriodicCore
///
/// Coordinates hardware scan and state capture each ISR cycle.
/// Call isr_cycle() at the start of every audio ISR.

namespace tu::core {

struct CoreState {
    uint32_t tick;

    struct {
        std::array<int32_t,  4> cv;
        std::array<uint32_t, 4> cv_raw;
        std::array<bool,     2> gate;    ///< TR1=[0], TR2=[1]
        uint32_t                edges;
    } inputs;
};

class PeriodicCore {
public:
    PeriodicCore();

    void init(hal::ADCInterface*     adc,
              hal::OutputsInterface* outputs,
              hal::GPIOInterface*    gpio);

    /// Advance one audio cycle: scan ADC + GPIO, update CoreState, increment tick.
    void isr_cycle();

    const CoreState& get_state() const { return state_; }
    uint32_t         ticks()     const { return state_.tick; }

private:
    hal::ADCInterface*     adc_     = nullptr;
    hal::OutputsInterface* outputs_ = nullptr;
    hal::GPIOInterface*    gpio_    = nullptr;

    CoreState state_{};
};

} // namespace tu::core
