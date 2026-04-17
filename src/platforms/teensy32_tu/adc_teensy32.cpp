#include "adc_teensy32.h"
#include <ADC.h>

namespace tu::platform::teensy32 {

namespace {
    ADC adc_obj_;
}

ADCImpl::ADCImpl() {
    raw_.fill(0);
    smoothed_accumulator_.fill(0);
    smoothed_value_.fill(0);
    calibrated_.fill(0);
    for (auto& ch : points_) { ch.fill(2048); }
}

void ADCImpl::init() {
    adc_obj_.adc0->setAveraging(4);
    adc_obj_.adc0->setResolution(12);
    adc_obj_.adc0->setConversionSpeed(ADC_CONVERSION_SPEED::HIGH_SPEED);
    adc_obj_.adc0->setSamplingSpeed(ADC_SAMPLING_SPEED::HIGH_SPEED);
    adc_obj_.startSingleRead(kPins[0], ADC_0);
}

void ADCImpl::scan() {
    if (adc_obj_.adc0->isComplete()) {
        const uint32_t raw = static_cast<uint32_t>(adc_obj_.readSingle(ADC_0));
        raw_[current_channel_] = raw;
        smoothed_accumulator_[current_channel_] =
            smoothed_accumulator_[current_channel_] -
            (smoothed_accumulator_[current_channel_] >> kSmoothing) + raw;
        const uint32_t smoothed = smoothed_accumulator_[current_channel_] >> kSmoothing;
        smoothed_value_[current_channel_] = smoothed;
        calibrated_[current_channel_] = interpolate_mv(current_channel_, smoothed);
    }
    current_channel_ = (current_channel_ + 1) & 0x3;
    adc_obj_.startSingleRead(kPins[current_channel_], ADC_0);
}

uint32_t ADCImpl::read_raw(uint8_t ch)     const { return raw_[ch]; }
uint32_t ADCImpl::get_smoothed(uint8_t ch) const { return smoothed_value_[ch]; }
int32_t  ADCImpl::get_calibrated(uint8_t ch) const { return calibrated_[ch]; }

void ADCImpl::set_calibration_points(uint8_t channel, const uint16_t* points, size_t count) {
    if (channel >= 4) return;
    const size_t n = count < calibration::kAdcCalibrationPointCount
                   ? count : calibration::kAdcCalibrationPointCount;
    for (size_t i = 0; i < n; ++i) points_[channel][i] = points[i];
    calibrated_[channel] = interpolate_mv(channel, smoothed_value_[channel]);
}

int32_t ADCImpl::interpolate_mv(uint8_t ch, uint32_t raw) const {
    const auto& pts = points_[ch];
    constexpr size_t N = calibration::kAdcCalibrationPointCount;

    if (raw >= static_cast<uint32_t>(pts[0])) {
        const int32_t seg = static_cast<int32_t>(pts[0]) - static_cast<int32_t>(pts[1]);
        if (seg <= 0) return 0;
        return -(static_cast<int32_t>(raw) - static_cast<int32_t>(pts[0])) * 1000 / seg;
    }

    if (raw < static_cast<uint32_t>(pts[N - 1])) {
        const int32_t seg = static_cast<int32_t>(pts[N - 2]) - static_cast<int32_t>(pts[N - 1]);
        if (seg <= 0) return calibration::kAdcCalibrationVoltages[N - 1] * 1000;
        const int32_t delta = static_cast<int32_t>(pts[N - 1]) - static_cast<int32_t>(raw);
        return calibration::kAdcCalibrationVoltages[N - 1] * 1000 + delta * 1000 / seg;
    }

    for (size_t i = 0; i < N - 1; ++i) {
        if (raw <= static_cast<uint32_t>(pts[i]) && raw >= static_cast<uint32_t>(pts[i + 1])) {
            const int32_t seg = static_cast<int32_t>(pts[i]) - static_cast<int32_t>(pts[i + 1]);
            if (seg == 0) return calibration::kAdcCalibrationVoltages[i] * 1000;
            const int32_t delta = static_cast<int32_t>(pts[i]) - static_cast<int32_t>(raw);
            const int32_t dV = (calibration::kAdcCalibrationVoltages[i + 1]
                               - calibration::kAdcCalibrationVoltages[i]) * 1000;
            return calibration::kAdcCalibrationVoltages[i] * 1000 + delta * dV / seg;
        }
    }
    return 0;
}

} // namespace tu::platform::teensy32
