#include <okn/audio/dsp/environmental.hpp>
namespace okn::audio {
EnvironmentalNode::EnvironmentalNode(const EnvironmentalParams& params) : params_(params) {}
auto EnvironmentalNode::process(f32 left, f32 right, f32& out_left, f32& out_right, u32) -> void {
    early_reflections_[refl_pos_ % 8] = (left + right) * 0.5f * params_.reflection_gain;
    f32 refl = early_reflections_[refl_pos_ % 8];
    refl_pos_++;
    out_left = left * (1.0f - params_.reflection_gain) + refl * params_.room_size;
    out_right = right * (1.0f - params_.reflection_gain) + refl * params_.room_size;
}
void EnvironmentalNode::reset() { for (usize i = 0; i < 8; ++i) early_reflections_[i] = 0.0f; refl_pos_ = 0; }
} // namespace okn::audio
