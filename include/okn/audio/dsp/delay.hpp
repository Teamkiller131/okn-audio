#pragma once
#include <okn/audio/audio_types.hpp>
#include <vector>
namespace okn::audio {
class DelayNode {
public:
    DelayNode(f32 time_ms = 300.0f, f32 feedback = 0.3f, f32 wet_mix = 0.5f);
    auto process(f32 input, u32 sample_rate) -> f32;
    void set_time(f32 ms);
    void set_feedback(f32 fb) { feedback_ = std::max(0.0f, std::min(fb, 0.99f)); }
    void reset();
private:
    f32 time_ms_;
    f32 feedback_;
    f32 wet_mix_;
    std::vector<f32> buffer_;
    usize write_pos_ = 0;
    usize delay_samples_ = 0;
};
} // namespace okn::audio
