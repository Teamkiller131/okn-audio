#include <okn/audio/dsp/occlusion.hpp>
#include <cmath>
#include <numbers>
namespace okn::audio {
OcclusionNode::OcclusionNode() = default;
auto OcclusionNode::process(f32 input, f32 occlusion_factor, f32 lowpass_cutoff, u32 sample_rate) -> f32 {
    f32 gain = 1.0f - occlusion_factor;
    f32 w0 = 2.0f * std::numbers::pi_v<f32> * lowpass_cutoff / static_cast<f32>(sample_rate);
    f32 alpha = std::sin(w0) / 2.0f;
    f32 a0_inv = 1.0f / (1.0f + alpha);
    f32 b0 = ((1.0f - std::cos(w0)) / 2.0f) * a0_inv;
    f32 b1 = (1.0f - std::cos(w0)) * a0_inv;
    f32 a1 = -2.0f * std::cos(w0) * a0_inv;
    f32 filtered = b0 * input + b1 * lp_x1_ - a1 * lp_y1_;
    lp_x1_ = input; lp_y1_ = filtered;
    return filtered * gain;
}
void OcclusionNode::reset() { lp_x1_ = 0.0f; lp_y1_ = 0.0f; }
} // namespace okn::audio
