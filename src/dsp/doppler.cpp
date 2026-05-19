#include <okn/audio/dsp/doppler.hpp>
#include <cmath>
namespace okn::audio {
DopplerNode::DopplerNode() = default;
auto DopplerNode::process(f32 input, const okn::math::Vec3& source_vel, const okn::math::Vec3& listener_vel, u32 sample_rate) -> f32 {
    f32 rel_vel = source_vel.x - listener_vel.x;
    pitch_shift_ = speed_of_sound_ / (speed_of_sound_ - rel_vel);
    pitch_shift_ = std::max(0.25f, std::min(pitch_shift_, 4.0f));
    phase_ += pitch_shift_ / static_cast<f32>(sample_rate);
    if (phase_ > 1.0f) phase_ -= 1.0f;
    return input;
}
void DopplerNode::reset() { pitch_shift_ = 1.0f; phase_ = 0.0f; }
} // namespace okn::audio
