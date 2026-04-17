#pragma once
#include "tu/app.h"
#include "tu/hal/display.h"
#include "drivers/weegfx.h"

/// DisplayTest — shows live encoder, button and trigger input state on the OLED.
///
/// Line 0: "L:<value>   R:<value>"
/// Line 1: "TOP:<0/1>  BOT:<0/1>"
/// Line 2: "LC:<0/1>   RC:<0/1>"
/// Line 3: "TR1:<0/1>  TR2:<0/1>"

class DisplayTest : public tu::Application {
public:
    void init() override {
        left_val_ = right_val_ = 0;
        top_held_ = bot_held_ = false;
        left_click_ = right_click_ = false;
        tr1_ = tr2_ = false;
    }

    void audio_callback(const tu::AudioIn& in, tu::AudioOut& /*out*/) override {
        left_val_   += in.encoders[0].delta;
        right_val_  += in.encoders[1].delta;
        top_held_    = in.buttons[0].pressed;
        bot_held_    = in.buttons[1].pressed;
        left_click_  = in.encoders[0].click_pressed;
        right_click_ = in.encoders[1].click_pressed;
        tr1_         = in.gate[0];
        tr2_         = in.gate[1];
    }

    void idle() override {}

    void draw(tu::hal::DisplayInterface* display) override {
        if (!display->begin_frame()) return;

        gfx_.Begin(display->frame_buffer(), true);

        gfx_.setPrintPos(0, 0);
        gfx_.print("L:");
        gfx_.print(left_val_);
        gfx_.setPrintPos(64, 0);
        gfx_.print("R:");
        gfx_.print(right_val_);

        gfx_.setPrintPos(0, 10);
        gfx_.print("TOP:");
        gfx_.print(top_held_ ? "1" : "0");
        gfx_.setPrintPos(64, 10);
        gfx_.print("BOT:");
        gfx_.print(bot_held_ ? "1" : "0");

        gfx_.setPrintPos(0, 20);
        gfx_.print("LC:");
        gfx_.print(left_click_ ? "1" : "0");
        gfx_.setPrintPos(64, 20);
        gfx_.print("RC:");
        gfx_.print(right_click_ ? "1" : "0");

        gfx_.setPrintPos(0, 30);
        gfx_.print("TR1:");
        gfx_.print(tr1_ ? "1" : "0");
        gfx_.setPrintPos(64, 30);
        gfx_.print("TR2:");
        gfx_.print(tr2_ ? "1" : "0");

        gfx_.End();
        display->end_frame();
    }

private:
    weegfx::Graphics gfx_;
    int32_t left_val_  = 0;
    int32_t right_val_ = 0;
    bool top_held_     = false;
    bool bot_held_     = false;
    bool left_click_   = false;
    bool right_click_  = false;
    bool tr1_          = false;
    bool tr2_          = false;
};
