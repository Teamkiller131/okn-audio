#pragma once
#include <okn/audio/audio_types.hpp>
namespace okn::audio {
class LimiterNode {
public:
    LimiterNode(f32 threshold_db = -3.0f, f32 release_ms = 50.0f);
    auto process(f32 input, u32 sample_rate) -> f32;
    void set_threshold(f32 db) { threshold_db_ = db; }
    void set_release(f32 ms) { release_ms_ = ms; }
    auto gain_reduction_db() const -> f32 { return gain_reduction_db_; }
    void reset();
private:
    f32 threshold_db_;
    f32 release_ms_;
    f32 gain_reduction_db_ = 0.0f;
    f32 envelope_ = 0.0f;
    static auto db_to_linear(f32 db) -> f32;
};
} // namespace okn::audio
