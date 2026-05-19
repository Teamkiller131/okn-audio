#include <okn/audio/spatial/spatial.hpp>
#include <cmath>

namespace okn::audio {

AudioSpatializer::AudioSpatializer(const SpatialConfig& config) : config_(config) {}
void AudioSpatializer::set_listener(const Vec3& pos, const Vec3& fwd, const Vec3& up) {
    listener_pos_ = pos; listener_forward_ = fwd; listener_up_ = up;
}
void AudioSpatializer::set_source(u32 id, const Vec3& pos, const Vec3& vel) {
    for (auto& s : sources_) { if (s.id == id) { s.pos = pos; s.vel = vel; return; } }
    sources_.push_back({id, pos, vel});
}
void AudioSpatializer::update() {}

auto AudioSpatializer::compute_attenuation(const Vec3& src, const Vec3& lis) -> f32 {
    f32 dx = src.x - lis.x, dy = src.y - lis.y, dz = src.z - lis.z;
    f32 d = std::sqrt(dx*dx + dy*dy + dz*dz);
    if (d < config_.reference_distance) return 1.0f;
    if (d > config_.max_distance) return 0.0f;
    return config_.reference_distance / (config_.reference_distance + config_.rolloff_factor * (d - config_.reference_distance));
}

auto AudioSpatializer::compute_pan(const Vec3& src, const Vec3& lis, const Vec3& fwd) -> f32 {
    f32 dx = src.x - lis.x, dy = src.y - lis.y, dz = src.z - lis.z;
    f32 d = std::sqrt(dx*dx + dy*dy + dz*dz);
    if (d < 0.001f) return 0.0f;
    return (dx * fwd.x + dy * fwd.y + dz * fwd.z) / d;
}

} // namespace okn::audio