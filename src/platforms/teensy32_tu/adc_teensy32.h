#pragma once
#include "tu/hal/adc.h"
#include "tu/calibration.h"
#include <cstdint>
#include <array>

/// T_U ADC implementation.
/// CV inputs: CV1=A3(17), CV2=A6(20), CV3=A5(19), CV4=A4(18)
/// Round-robin scan, exponential smoothing, piecewise linear calibration.

namespace tu::platform::teensy32 {

class ADCImpl : public hal::ADCInterface {
public:
    ADCImpl();

    void init();

    void     scan()                          override;
    uint32_t read_raw(uint8_t ch)      const override;
    uint32_t get_smoothed(uint8_t ch)  const override;
    int32_t  get_calibrated(uint8_t ch) const override;

    void set_calibration_points(uint8_t channel, const uint16_t* points, size_t count) override;

private:
    static constexpr int kSmoothing = 4;

    // T_U CV pin mapping: CV1=A3=17, CV2=A6=20, CV3=A5=19, CV4=A4=18
    static constexpr uint8_t kPins[4] = {17, 20, 19, 18};

    uint8_t current_channel_ = 0;
    std::array<uint32_t, 4> raw_;
    std::array<uint32_t, 4> smoothed_accumulator_;
    std::array<uint32_t, 4> smoothed_value_;
    std::array<int32_t,  4> calibrated_;
    std::array<std::array<uint16_t, calibration::kAdcCalibrationPointCount>, 4> points_;

    int32_t interpolate_mv(uint8_t ch, uint32_t raw) const;
};

} // namespace tu::platform::teensy32
