#pragma once
#include <cstdint>

/// tu-core Hardware Abstraction Layer
/// Display Interface (SH1106 OLED 128×64)
///
/// Double-buffered framebuffer. The ISR calls flush()+update() every cycle
/// to DMA one 128-byte page. A full refresh takes 8 ISR cycles.

namespace tu::hal {

class DisplayInterface {
public:
    virtual ~DisplayInterface() = default;

    /// ISR: finish the previous DMA page transfer.
    virtual void flush()  = 0;

    /// ISR: start the next DMA page transfer.
    virtual void update() = 0;

    /// idle: acquire a writable framebuffer. Returns false if no buffer available.
    virtual bool begin_frame() = 0;

    /// idle: submit the rendered frame for ISR transfer.
    virtual void end_frame() = 0;

    /// Pointer to the current writable framebuffer (valid between begin/end_frame).
    virtual uint8_t* frame_buffer() = 0;

    /// Adjust the SH1106 vertical display offset (hardware register).
    virtual void set_offset(uint8_t /*offset*/) {}
};

} // namespace tu::hal
