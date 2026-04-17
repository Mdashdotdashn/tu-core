---
applyTo: "**"
---

# tu-core — Temps Utile Firmware Framework

## Architecture

This is a HAL-first C++17 framework for the Temps Utile (T_U) Eurorack module
running on Teensy 3.2 (MK20DX256) at 120 MHz. It mirrors oc-core's design
exactly but adapts for T_U hardware.

### Hardware (T_U non-REV_0)
- CPU: MK20DX256 @ 120 MHz
- CV inputs: 4 channels (A3=17, A6=20, A5=19, A4=18)
- Trigger inputs: 2 (TR1=pin0, TR2=pin1), active-low
- Outputs: CLK1-6 → pins 5,6,7,A14,8,2 (CLK4/A14 doubles as internal DAC)
- Buttons: TOP=pin3, BOT=pin12, active-low
- Encoders: LEFT(A=21,B=22,SW=23), RIGHT(A=16,B=15,SW=14)
- Display: SH1106 128×64 OLED, DC=9, RST=4, CS=10 on SPI0

### ISR / idle / draw split
- `audio_callback(AudioIn, AudioOut)` — ISR, every 60µs (~16.6 kHz). No alloc, no blocking.
- `idle()` — background while(1) loop
- `draw(DisplayInterface*)` — background OLED render, double-buffered DMA

### Startup pattern
```cpp
runtime.init_hardware();
bool enter_cal = runtime.hardware().button_held_at_boot(0); // before ISR
runtime.begin(app);
runtime.start(60); // 60µs ISR
```

### Namespace
Everything lives in `tu::`. HAL interfaces in `tu::hal::`, platform in
`tu::platform::teensy32::`, calibration in `tu::calibration::`, core in `tu::core::`.

### Key differences from oc-core
- No external SPI DAC — outputs are digital GPIO + Teensy internal DAC on A14
- 2 trigger inputs instead of 4
- 6 clock outputs instead of 4 CV outputs
- `AudioOut.clk[0..5]` + `AudioOut.dac` instead of `AudioOut.cv[0..3]`
- 120 MHz CPU → ISR at 60µs; SPI F_BUS = 60 MHz
- No `DACInterface` or DAC calibration table
- `OutputsInterface` replaces `DACInterface`

### Calibration
- ADC: 8-point per channel (-3V to +4V), piecewise linear → millivolts
- No DAC calibration (no external DAC)
- `CalibrationData` version=1, magic=TUL1

### Build
```
make flash EXAMPLE=display_test PIO=~/.local/bin/pio
```

### Reference firmware
Original T_U firmware: `~/devtree/sdk/T_u/soft/t_u_REV/`
