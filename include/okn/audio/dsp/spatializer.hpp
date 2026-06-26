#pragma once
#include <okn/audio/audio_types.hpp>
#include <okn/math/algebra/vec3.hpp>
namespace okn::audio {

// Positional audio: turns a source's 3D position (relative to the listener's position
// AND orientation) into a stereo equal-power pan plus a distance attenuation. Pan is
// listener-relative — `right = cross(forward, up)` (right-handed: forward -Z, up +Y →
// right +X), so turning the listener moves the image. Distance uses miniaudio's inverse
// model: full gain within `min_distance`, then `min / (min + rolloff*(clamp(d,min,max)
// - min))`. CPU-only + deterministic (headless-testable); feeding this to a real
// `ma_sound` (drop `NO_SPATIALIZATION`) is the windowed wiring step.
class SpatializerNode {
public:
    SpatializerNode();
    auto process(f32 left, f32 right, const okn::math::Vec3& source_pos,
                 const okn::math::Vec3& listener_pos, const okn::math::Vec3& listener_forward,
                 const okn::math::Vec3& listener_up, f32& out_left, f32& out_right,
                 u32 sample_rate) -> void;
    void set_enable_hrtf(bool enable) { enable_hrtf_ = enable; }

    // Distance model. Defaults: min 1, max ~unbounded, rolloff 1 (positive args only).
    void set_min_distance(f32 d) { if (d > 0.0f) { min_distance_ = d; } }
    void set_max_distance(f32 d) { if (d > 0.0f) { max_distance_ = d; } }
    void set_rolloff(f32 r) { if (r >= 0.0f) { rolloff_ = r; } }

    // Inspection (for callers / tests): the last pan in [-1 (full left), +1 (full right)],
    // and the attenuation a given distance would produce.
    [[nodiscard]] auto pan() const -> f32 { return pan_; }
    [[nodiscard]] auto attenuation(f32 distance) const -> f32;

    void reset();

private:
    bool enable_hrtf_ = false;
    f32 pan_ = 0.0f;
    f32 min_distance_ = 1.0f;
    f32 max_distance_ = 1.0e9f;
    f32 rolloff_ = 1.0f;
};
} // namespace okn::audio
