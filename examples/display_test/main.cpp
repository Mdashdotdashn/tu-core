/// tu-core display_test example — main.cpp
///
/// Tests the SH1106 OLED and all front-panel inputs (encoders, buttons, triggers).

#include "platforms/teensy32_tu/all.h"
#include "display_test.h"
#include <Arduino.h>

using Runtime = tu::Runtime<tu::platform::teensy32::HardwarePlatform>;

Runtime     runtime;
DisplayTest app;

int main() {
    // Uncomment to detect boot-held buttons before ISR starts:
    // runtime.init_hardware();
    // if (runtime.hardware().button_held_at_boot(0)) { /* enter wizard */ }
    // runtime.begin(app);

    runtime.init(app);
    runtime.start(60);   // 60µs ≈ 16.6 kHz, matching T_U default ISR rate

    while (true) {
        runtime.poll();
    }
}
