#pragma once
#include <cstdint>

/// tu-core Hardware Abstraction Layer
/// GPIO (Trigger/Gate Inputs) Interface
///
/// T_U has 2 trigger/clock inputs: TR1 (pin 0) and TR2 (pin 1).
/// Edge detection is performed in scan() accumulating a rising-edge bitmask.

namespace tu::hal {

class GPIOInterface {
public:
    virtual ~GPIOInterface() = default;

    /// Snapshot all digital inputs and detect rising edges.
    /// Called once per audio callback before audio_callback().
    virtual void scan() = 0;

    /// Current logic level of a trigger input (true = high).
    virtual bool read_input(uint8_t channel) const = 0;

    /// Bitmask of channels with a rising edge since last scan().
    /// Bit N set = channel N triggered. Cleared each scan().
    virtual uint32_t get_edge_mask() const = 0;

    static constexpr int kChannels = 2;
};

} // namespace tu::hal
