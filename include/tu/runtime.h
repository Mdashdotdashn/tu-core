#pragma once

#include <Arduino.h>
#include "tu/app.h"
#include "tu/calibration.h"
#include "tu/core/periodic_core.h"

namespace tu {

/// Runtime facade: owns the hardware platform, PeriodicCore and ISR sequencing.
///
/// Template parameter Platform must be a hardware bundle with:
///   init_all(), apply_calibration(), button_held_at_boot()
///   adc(), outputs(), gpio(), buttons(), encoders(), display(), timer(), storage()
template <typename Platform>
class Runtime {
public:
    static constexpr uint32_t kDefaultUiIntervalUs = 1000;
    static constexpr uint8_t  kNoTimingPin         = 0xFF;
    static constexpr uint8_t  kIsrAverageShift     = 4;

    void set_timing_pin(uint8_t pin) { timing_pin_ = pin; }
    void set_ui_interval_us(uint32_t us) { ui_interval_us_ = us; }

    uint32_t isr_average_cycles() const { return isr_avg_cycles_; }
    uint32_t isr_average_us()     const { return cycles_to_us(isr_avg_cycles_); }
    uint8_t  isr_load_percent()   const { return cycles_to_load_percent(isr_avg_cycles_); }

    uint32_t cycles_to_us(uint32_t cycles) const {
        const uint32_t cpp = F_CPU / 1000000U;
        return cpp ? ((cycles + cpp / 2) / cpp) : 0;
    }

    uint8_t cycles_to_load_percent(uint32_t cycles) const {
        const uint32_t budget = isr_budget_cycles();
        if (!budget) return 0;
        const uint32_t pct = static_cast<uint32_t>(
            (static_cast<uint64_t>(cycles) * 100U + budget / 2) / budget);
        return static_cast<uint8_t>(pct > 100U ? 100U : pct);
    }

    /// Phase 1: initialise hardware and load calibration.
    /// After this returns, read buttons via hardware().button_held_at_boot()
    /// before the ISR starts (boot-wizard pattern).
    void init_hardware() {
        active_instance_ = this;

        if (timing_pin_ != kNoTimingPin) {
            pinMode(timing_pin_, OUTPUT);
            digitalWriteFast(timing_pin_, LOW);
        }

        enable_cycle_counter();

        hw_.init_all();
        calibration::initialize(hw_);
        core_.init(hw_.adc(), hw_.outputs(), hw_.gpio());
    }

    /// Phase 2: bind and init the application.
    void begin(Application& app) {
        app_ = &app;
        app_->init();
    }

    /// Convenience: init_hardware() + begin(app).
    void init(Application& app) {
        init_hardware();
        begin(app);
    }

    void start(uint32_t interval_us) {
        core_interval_us_ = interval_us;
        reset_profiling();
        hw_.timer()->start(interval_us, isr_trampoline);
        if (ui_interval_us_ > 0) {
            hw_.timer()->start_ui(ui_interval_us_, ui_trampoline);
        }
    }

    void stop() {
        hw_.timer()->stop();
        hw_.timer()->stop_ui();
    }

    void poll() {
        app_->idle();
        app_->draw(hw_.display());
    }

    Platform& hardware()             { return hw_; }
    const Platform& hardware() const { return hw_; }

private:
    // ---- ISR trampolines (static → instance) --------------------------------
    static void FASTRUN isr_trampoline() {
        if (active_instance_) active_instance_->isr();
    }
    static void FASTRUN ui_trampoline() {
        if (active_instance_) active_instance_->ui_service();
    }

    void FASTRUN ui_service() {
        hw_.buttons()->scan();
        hw_.encoders()->scan();
        ++ui_scan_generation_;
    }

    void FASTRUN isr() {
        const uint32_t start = current_cycle_count();

        if (timing_pin_ != kNoTimingPin) digitalWriteFast(timing_pin_, HIGH);

        // OLED DMA transfer (shared SPI).
        hw_.display()->flush();
        hw_.display()->update();

        // Hardware scan (ADC + GPIO).
        core_.isr_cycle();

        // Marshal AudioIn.
        const uint32_t ui_gen    = ui_scan_generation_;
        const bool     new_ui    = ui_gen != last_ui_generation_consumed_;
        last_ui_generation_consumed_ = ui_gen;

        const core::CoreState& st = core_.get_state();
        AudioIn in{};
        for (int i = 0; i < 4; ++i) {
            in.cv[i]     = st.inputs.cv[i];
            in.cv_raw[i] = st.inputs.cv_raw[i];
        }
        for (int i = 0; i < 2; ++i) {
            in.gate[i] = st.inputs.gate[i];
        }
        in.gate_edges = st.inputs.edges;

        for (int i = 0; i < 2; ++i) {
            const auto btn   = hw_.buttons()->get(i);
            const auto enc   = hw_.encoders()->get(i);
            in.buttons[i]  = {
                btn.pressed,
                new_ui ? btn.just_pressed  : false,
                new_ui ? btn.just_released : false,
            };
            in.encoders[i] = {
                new_ui ? enc.delta             : int8_t(0),
                enc.click_pressed,
                new_ui ? enc.click_just_pressed  : false,
                new_ui ? enc.click_just_released : false,
            };
        }

        // App callback.
        AudioOut out{};
        app_->audio_callback(in, out);

        // Apply outputs.
        for (int i = 0; i < 6; ++i) {
            hw_.outputs()->write(i, out.clk[i]);
        }
        hw_.outputs()->write_dac(out.dac);

        if (timing_pin_ != kNoTimingPin) digitalWriteFast(timing_pin_, LOW);

        // Running average ISR cycle count.
        const uint32_t elapsed = current_cycle_count() - start;
        isr_avg_cycles_ = isr_avg_cycles_
                        - (isr_avg_cycles_ >> kIsrAverageShift)
                        + (elapsed      >> kIsrAverageShift);
    }

    // ---- Helpers ------------------------------------------------------------
    static inline void enable_cycle_counter() {
#if defined(__ARM_ARCH)
        ARM_DEMCR    |= ARM_DEMCR_TRCENA;
        ARM_DWT_CTRL |= ARM_DWT_CTRL_CYCCNTENA;
#endif
    }

    static inline uint32_t current_cycle_count() {
#if defined(__ARM_ARCH)
        return ARM_DWT_CYCCNT;
#else
        return 0;
#endif
    }

    uint32_t isr_budget_cycles() const {
        if (!core_interval_us_) return 0;
        return (static_cast<uint64_t>(F_CPU) * core_interval_us_) / 1000000UL;
    }

    void reset_profiling() { isr_avg_cycles_ = 0; }

    // ---- Members ------------------------------------------------------------
    Platform  hw_;
    core::PeriodicCore core_;
    Application* app_ = nullptr;

    uint8_t  timing_pin_   = kNoTimingPin;
    uint32_t ui_interval_us_ = kDefaultUiIntervalUs;
    uint32_t core_interval_us_ = 0;

    volatile uint32_t ui_scan_generation_       = 0;
    volatile uint32_t last_ui_generation_consumed_ = 0;

    uint32_t isr_avg_cycles_ = 0;

    static Runtime* active_instance_;
};

template <typename Platform>
Runtime<Platform>* Runtime<Platform>::active_instance_ = nullptr;

} // namespace tu
