#pragma once
#include "tu/hal/display.h"
#include "drivers/SH1106_128x64_driver.h"
#include "drivers/framebuffer.h"
#include "drivers/page_display_driver.h"

/// T_U SH1106 OLED display implementation.
/// Same double-buffered DMA paging as oc-core. OLED_CS=10, DC=9, RST=4.

namespace tu::platform::teensy32 {

class DisplayImpl : public hal::DisplayInterface {
public:
    void init() {
        frame_buf_.Init();
        driver_.Init();
    }

    void flush() override {
        if (driver_.Flush())
            frame_buf_.read();
    }

    void update() override {
        if (driver_.frame_valid()) {
            driver_.Update();
        } else if (frame_buf_.readable()) {
            driver_.Begin(frame_buf_.readable_frame());
        }
    }

    bool begin_frame() override {
        current_frame_ = frame_buf_.writeable() ? frame_buf_.writeable_frame() : nullptr;
        return current_frame_ != nullptr;
    }

    void end_frame() override {
        if (current_frame_) {
            frame_buf_.written();
            current_frame_ = nullptr;
        }
    }

    uint8_t* frame_buffer() override { return current_frame_; }

    void set_offset(uint8_t offset) override {
        SH1106_128x64_Driver::AdjustOffset(offset);
    }

private:
    using FrameBuf = FrameBuffer<SH1106_128x64_Driver::kFrameSize, 2>;
    using Driver   = PagedDisplayDriver<SH1106_128x64_Driver>;

    FrameBuf  frame_buf_;
    Driver    driver_;
    uint8_t*  current_frame_ = nullptr;
};

} // namespace tu::platform::teensy32
