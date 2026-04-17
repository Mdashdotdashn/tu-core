#pragma once
#include <cstdint>

/// tu-core Hardware Abstraction Layer
/// Storage Interface (EEPROM)
///
/// Used for calibration data load/save at startup.
/// Not called from the audio ISR.

namespace tu::hal {

class StorageInterface {
public:
    virtual ~StorageInterface() = default;

    virtual void     read(uint32_t address, void* data, uint32_t size) = 0;
    virtual void     write(uint32_t address, const void* data, uint32_t size) = 0;
    virtual uint32_t capacity() const = 0;
};

} // namespace tu::hal
