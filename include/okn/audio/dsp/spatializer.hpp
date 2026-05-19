#pragma once
#include <okn/audio/audio_types.hpp>
#include <okn/math/algebra/vec3.hpp>
namespace okn::audio {
class SpatializerNode {
public:
    SpatializerNode();
    auto process(f32 left, f32 right, const okn::math::Vec3& source_pos, const okn::math::Vec3& listener_pos, const okn::math::Vec3& listener_forward, const okn::math::Vec3& listener_up, f32& out_left, f32& out_right, u32 sample_rate) -> void;
    void set_enable_hrtf(bool enable) { enable_hrtf_ = enable; }
    void reset();
private:
    bool enable_hrtf_ = false;
    f32 pan_angle_ = 0.0f;
};
} // namespace okn::audio
