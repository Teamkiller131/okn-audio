#pragma once
#include <okn/audio/audio_types.hpp>
namespace okn::audio {
struct EnvironmentalParams { f32 room_size = 0.5f; f32 reflection_gain = 0.3f; f32 reverb_time = 1.5f; f32 diffusion = 0.5f; };
class EnvironmentalNode {
public:
    EnvironmentalNode(const EnvironmentalParams& params = {});
    auto process(f32 left, f32 right, f32& out_left, f32& out_right, u32 sample_rate) -> void;
    void set_params(const EnvironmentalParams& p) { params_ = p; }
    void reset();
private:
    EnvironmentalParams params_;
    f32 early_reflections_[8] = {};
    usize refl_pos_ = 0;
};
} // namespace okn::audio
