#pragma once
#include <okn/audio/audio_types.hpp>
namespace okn::audio {
enum class FilterType : u32 { kLowpass = 0, kHighpass = 1, kBandpass = 2, kNotch = 3 };
class FilterNode {
public:
    FilterNode(FilterType type = FilterType::kLowpass, f32 freq = 1000.0f, f32 q = 1.0f);
    auto process(f32 input, u32 sample_rate) -> f32;
    void set_type(FilterType t) { type_ = t; }
    void set_frequency(f32 f) { freq_ = f; }
    void set_q(f32 q) { q_ = q; }
    void reset();
private:
    FilterType type_;
    f32 freq_;
    f32 q_;
    f32 x1_ = 0.0f, x2_ = 0.0f, y1_ = 0.0f, y2_ = 0.0f;
    f32 b0_ = 1.0f, b1_ = 0.0f, b2_ = 0.0f, a1_ = 0.0f, a2_ = 0.0f;
    u32 last_sample_rate_ = 44100;
    auto update_coefficients(u32 sample_rate) -> void;
};
} // namespace okn::audio
