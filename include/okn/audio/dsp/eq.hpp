#pragma once

#include <okn/audio/audio_types.hpp>

#include <vector>

namespace okn::audio {

class EqNode {
public:
    EqNode();

    auto add_band(const EqBand& band, u32 sample_rate) -> void;
    void clear_bands();
    void set_bypass(bool bypass) { bypass_ = bypass; }
    auto process(f32 input) -> f32;

private:
    struct Biquad {
        f32 b0 = 1.0f;
        f32 b1 = 0.0f;
        f32 b2 = 0.0f;
        f32 a1 = 0.0f;
        f32 a2 = 0.0f;
        f32 x1 = 0.0f;
        f32 x2 = 0.0f;
        f32 y1 = 0.0f;
        f32 y2 = 0.0f;
    };
    std::vector<Biquad> bands_;
    bool bypass_ = false;

    static auto design_peaking(f32 freq, f32 gain_db, f32 q, f32 sample_rate) -> Biquad;
    static auto design_lowpass(f32 freq, f32 q, f32 sample_rate) -> Biquad;
    static auto design_highpass(f32 freq, f32 q, f32 sample_rate) -> Biquad;
};

} // namespace okn::audio
