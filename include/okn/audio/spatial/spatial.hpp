#pragma once

#include <okn/audio/audio_types.hpp>
#include <okn/math/algebra/vec3.hpp>

namespace okn::audio {

using okn::math::Vec3;

struct SpatialConfig {
    f32 distance_model = 1;
    f32 reference_distance = 1.0f;
    f32 max_distance = 100.0f;
    f32 rolloff_factor = 1.0f;
    bool use_doppler = false;
    f32 doppler_factor = 1.0f;
    f32 speed_of_sound = 343.0f;
};

class AudioSpatializer {
public:
    explicit AudioSpatializer(const SpatialConfig& config = {});
    void set_listener(const Vec3& pos, const Vec3& forward, const Vec3& up);
    void set_source(u32 sound_id, const Vec3& position, const Vec3& velocity = {});
    void update();
    auto compute_attenuation(const Vec3& source, const Vec3& listener) -> f32;
    auto compute_pan(const Vec3& source, const Vec3& listener, const Vec3& forward) -> f32;

private:
    SpatialConfig config_;
    Vec3 listener_pos_{};
    Vec3 listener_forward_{0,0,1};
    Vec3 listener_up_{0,1,0};
    struct Source { u32 id; Vec3 pos; Vec3 vel; };
    std::vector<Source> sources_;
};

} // namespace okn::audio