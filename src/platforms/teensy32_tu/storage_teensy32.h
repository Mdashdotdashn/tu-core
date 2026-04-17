#pragma once
#include "tu/hal/storage.h"
#include <EEPROM.h>

namespace tu::platform::teensy32 {

class StorageImpl : public hal::StorageInterface {
public:
    void     read(uint32_t address, void* data, uint32_t size)        override;
    void     write(uint32_t address, const void* data, uint32_t size) override;
    uint32_t capacity() const                                          override;
};

} // namespace tu::platform::teensy32
