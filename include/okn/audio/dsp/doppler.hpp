#pragma once
#include <okn/audio/audio_types.hpp>
#include <okn/math/algebra/vec3.hpp>
namespace okn::audio {
class DopplerNode {
public:
    DopplerNode();
    auto process(f32 input, const okn::math::Vec3& source_vel, const okn::math::Vec3& listener_vel, u32 sample_rate) -> f32;
    auto pitch_shift() const -> f32 { return pitch_shift_; }
    void reset();
private:
    f32 speed_of_sound_ = 343.0f;
    f32 pitch_shift_ = 1.0f;
    f32 phase_ = 0.0f;
};
} // namespace okn::audio
