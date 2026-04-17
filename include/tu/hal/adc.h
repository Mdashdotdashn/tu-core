#pragma once
#include <cstddef>
#include <cstdint>

/// tu-core Hardware Abstraction Layer
/// ADC (Analog-to-Digital Converter) Interface
///
/// 4 CV input channels sampled at the ISR rate (~16 kHz).
/// scan() is called from the audio ISR; all methods are ISR-safe.

namespace tu::hal {

class ADCInterface {
public:
    virtual ~ADCInterface() = default;

    /// Advance one step of the round-robin channel scan.
    virtual void scan() = 0;

    /// Raw 12-bit ADC reading (0–4095), no smoothing or calibration.
    virtual uint32_t read_raw(uint8_t channel) const = 0;

    /// Smoothed raw reading (internal EMA — still 0–4095 range).
    virtual uint32_t get_smoothed(uint8_t channel) const = 0;

    /// Calibrated value in millivolts via piecewise linear interpolation.
    virtual int32_t get_calibrated(uint8_t channel) const = 0;

    /// Load multi-point calibration table for one channel.
    /// points: raw ADC readings at each kAdcCalibrationVoltages[] point.
    virtual void set_calibration_points(uint8_t channel, const uint16_t* points, size_t count) {}

    static constexpr int kChannels = 4;
};

} // namespace tu::hal
