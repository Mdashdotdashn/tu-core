#pragma once

#include <cstddef>
#include <cstdint>
#include <array>

#include "tu/hal/storage.h"

namespace tu::calibration {

static constexpr uint32_t kMagic   = 0x54554C31u;  // TUL1
static constexpr uint16_t kVersion = 1;
static constexpr uint32_t kStorageAddress = 0;

static constexpr size_t kAdcChannelCount          = 4;
static constexpr size_t kAdcCalibrationPointCount = 8;

/// Target voltages (V) at each ADC calibration capture point.
static constexpr int kAdcCalibrationVoltages[kAdcCalibrationPointCount] = {
    -3, -2, -1, 0, 1, 2, 3, 4
};

struct ADCCalibrationData {
    /// Smoothed raw ADC reading captured at each calibration voltage, per channel.
    std::array<std::array<uint16_t, kAdcCalibrationPointCount>, kAdcChannelCount> points;
};

struct CalibrationData {
    uint32_t magic;
    uint16_t version;
    uint16_t size;

    ADCCalibrationData adc;

    uint8_t  display_offset;
    uint8_t  reserved0[3];
    uint32_t reserved1;
};

CalibrationData make_default_data();
const CalibrationData& data();
CalibrationData& mutable_data();
bool is_valid(const CalibrationData& calibration_data);
void reset_to_defaults();
bool load(hal::StorageInterface* storage);
bool save(hal::StorageInterface* storage);

template <typename Platform>
void initialize(Platform& hw) {
    if (!load(hw.storage())) {
        reset_to_defaults();
    }
    hw.apply_calibration(data());
}

} // namespace tu::calibration
