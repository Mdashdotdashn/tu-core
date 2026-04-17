#include "tu/calibration.h"

namespace tu::calibration {

namespace {

constexpr uint8_t kDefaultDisplayOffset = 2;

// Estimated raw ADC counts at calibration voltages -3V..+4V.
// T_U input conditioning is similar to O_C: 0V ≈ 2730, ≈455 counts/V.
// Replaced by real measurements during calibration.
constexpr uint16_t kDefaultAdcPoints[kAdcCalibrationPointCount] = {
    4095, 3640, 3185, 2730, 2275, 1820, 1365, 910
};

CalibrationData current_data = make_default_data();

} // namespace

CalibrationData make_default_data() {
    CalibrationData d{};
    d.magic   = kMagic;
    d.version = kVersion;
    d.size    = sizeof(CalibrationData);

    for (auto& ch_pts : d.adc.points) {
        for (size_t i = 0; i < kAdcCalibrationPointCount; ++i) {
            ch_pts[i] = kDefaultAdcPoints[i];
        }
    }

    d.display_offset  = kDefaultDisplayOffset;
    d.reserved0[0]    = 0;
    d.reserved0[1]    = 0;
    d.reserved0[2]    = 0;
    d.reserved1       = 0;
    return d;
}

const CalibrationData& data()         { return current_data; }
CalibrationData&       mutable_data() { return current_data; }

bool is_valid(const CalibrationData& d) {
    return d.magic == kMagic && d.version == kVersion && d.size == sizeof(CalibrationData);
}

void reset_to_defaults() {
    current_data = make_default_data();
}

bool load(hal::StorageInterface* storage) {
    if (!storage || storage->capacity() < sizeof(CalibrationData)) return false;
    CalibrationData persisted{};
    storage->read(kStorageAddress, &persisted, sizeof(persisted));
    if (!is_valid(persisted)) return false;
    current_data = persisted;
    return true;
}

bool save(hal::StorageInterface* storage) {
    if (!storage || storage->capacity() < sizeof(CalibrationData)) return false;
    current_data.magic   = kMagic;
    current_data.version = kVersion;
    current_data.size    = sizeof(CalibrationData);
    storage->write(kStorageAddress, &current_data, sizeof(current_data));
    return true;
}

} // namespace tu::calibration
