#include <okn/audio/dsp/spatializer.hpp>

#include <algorithm>
#include <cmath>

namespace okn::audio {

SpatializerNode::SpatializerNode() = default;

auto SpatializerNode::attenuation(f32 distance) const -> f32 {
    const f32 d = std::clamp(distance, min_distance_, max_distance_);
    const f32 denom = min_distance_ + rolloff_ * (d - min_distance_);
    return (denom > 0.0f) ? std::clamp(min_distance_ / denom, 0.0f, 1.0f) : 1.0f;
}

auto SpatializerNode::process(f32 left, f32 right, const okn::math::Vec3& source_pos,
                              const okn::math::Vec3& listener_pos,
                              const okn::math::Vec3& listener_forward,
                              const okn::math::Vec3& listener_up, f32& out_left,
                              f32& out_right, u32 /*sample_rate*/) -> void {
    const f32 dx = source_pos.x - listener_pos.x;
    const f32 dy = source_pos.y - listener_pos.y;
    const f32 dz = source_pos.z - listener_pos.z;
    const f32 dist = std::sqrt(dx * dx + dy * dy + dz * dz);
    const f32 atten = attenuation(dist);

    // At (or essentially at) the listener: centered, no directional pan.
    if (dist < 1.0e-6f) {
        pan_ = 0.0f;
        out_left = left * atten;
        out_right = right * atten;
        return;
    }

    // Listener's right = forward x up. pan = dot(dir_to_source, right) in [-1, +1].
    const f32 rx = listener_forward.y * listener_up.z - listener_forward.z * listener_up.y;
    const f32 ry = listener_forward.z * listener_up.x - listener_forward.x * listener_up.z;
    const f32 rz = listener_forward.x * listener_up.y - listener_forward.y * listener_up.x;
    const f32 rlen = std::sqrt(rx * rx + ry * ry + rz * rz);

    f32 pan = 0.0f;
    if (rlen > 1.0e-6f) {
        pan = (dx * rx + dy * ry + dz * rz) / (dist * rlen);
        pan = std::clamp(pan, -1.0f, 1.0f);
    }
    pan_ = pan;

    // Equal-power pan: gain_left^2 + gain_right^2 == 1 (before attenuation).
    const f32 gain_left = std::sqrt(0.5f * (1.0f - pan)) * atten;
    const f32 gain_right = std::sqrt(0.5f * (1.0f + pan)) * atten;
    out_left = left * gain_left;
    out_right = right * gain_right;
}

void SpatializerNode::reset() { pan_ = 0.0f; }

} // namespace okn::audio
