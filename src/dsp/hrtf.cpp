#include <okn/audio/dsp/hrtf.hpp>
namespace okn::audio {
HrtfNode::HrtfNode() = default;
auto HrtfNode::process(f32 left, f32 right, f32, f32, f32& out_left, f32& out_right, u32) -> void { out_left = left; out_right = right; }
void HrtfNode::reset() {}
auto HrtfNode::interp_ir(const std::vector<f32>& ir, f32, usize, usize) -> f32 { return ir.empty() ? 0.0f : ir[0]; }
} // namespace okn::audio
