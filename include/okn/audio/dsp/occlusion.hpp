#pragma once
#include <okn/audio/audio_types.hpp>
namespace okn::audio {
class OcclusionNode {
public:
    OcclusionNode();
    auto process(f32 input, f32 occlusion_factor, f32 lowpass_cutoff = 5000.0f, u32 sample_rate = 44100) -> f32;
    void set_occlusion(f32 factor) { occlusion_ = factor; }
    void reset();
private:
    f32 occlusion_ = 0.0f;
    f32 lp_x1_ = 0.0f, lp_y1_ = 0.0f;
};
} // namespace okn::audio
