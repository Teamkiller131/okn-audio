#pragma once

#include <okn/audio/audio_types.hpp>
#include <okn/math/algebra/vec3.hpp>

namespace okn::audio {

class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();

    AudioEngine(const AudioEngine&) = delete;
    AudioEngine& operator=(const AudioEngine&) = delete;
    AudioEngine(AudioEngine&&) = delete;
    AudioEngine& operator=(AudioEngine&&) = delete;

    auto initialize(u32 sample_rate = 44100, u32 channels = 2) -> bool;
    void shutdown();
    auto is_initialized() const -> bool { return initialized_; }

    void set_volume(f32 vol);
    auto volume() const -> f32 { return volume_; }

    // Position/orient listener 0 for spatialized sounds (AudioPlayback::play_at).
    // Same right-handed convention as SpatializerNode: forward -Z, up +Y → right +X.
    void set_listener(const okn::math::Vec3& pos, const okn::math::Vec3& forward,
                      const okn::math::Vec3& up);

    auto get_engine() -> void*;

private:
    void* engine_ = nullptr;
    bool initialized_ = false;
    f32 volume_ = 1.0f;
};

} // namespace okn::audio
