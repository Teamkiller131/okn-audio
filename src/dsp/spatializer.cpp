#include <okn/audio/dsp/spatializer.hpp>
#include <cmath>
namespace okn::audio {
SpatializerNode::SpatializerNode() = default;
auto SpatializerNode::process(f32 left, f32 right, const okn::math::Vec3& source_pos, const okn::math::Vec3& listener_pos, const okn::math::Vec3& /*listener_forward*/, const okn::math::Vec3& /*listener_up*/, f32& out_left, f32& out_right, u32) -> void {
    f32 dx = source_pos.x - listener_pos.x;
    f32 dz = source_pos.z - listener_pos.z;
    pan_angle_ = std::atan2(dx, dz);
    f32 pan = std::sin(pan_angle_);
    f32 gain_left = std::sqrt(0.5f * (1.0f - pan));
    f32 gain_right = std::sqrt(0.5f * (1.0f + pan));
    out_left = left * gain_left;
    out_right = right * gain_right;
}
void SpatializerNode::reset() { pan_angle_ = 0.0f; }
} // namespace okn::audio
