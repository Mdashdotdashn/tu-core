#include "tu/core/periodic_core.h"

namespace tu::core {

PeriodicCore::PeriodicCore() = default;

void PeriodicCore::init(hal::ADCInterface*     adc,
                        hal::OutputsInterface* outputs,
                        hal::GPIOInterface*    gpio) {
    adc_     = adc;
    outputs_ = outputs;
    gpio_    = gpio;
    state_   = {};
}

void PeriodicCore::isr_cycle() {
    adc_->scan();
    gpio_->scan();

    for (int i = 0; i < 4; ++i) {
        state_.inputs.cv[i]     = adc_->get_calibrated(i);
        state_.inputs.cv_raw[i] = adc_->get_smoothed(i);
    }
    for (int i = 0; i < 2; ++i) {
        state_.inputs.gate[i] = gpio_->read_input(i);
    }
    state_.inputs.edges = gpio_->get_edge_mask();

    ++state_.tick;
}

} // namespace tu::core
