#pragma once

#include <okn/audio/audio_types.hpp>
#include <okn/math/algebra/vec3.hpp>

#include <memory>
#include <unordered_map>

namespace okn::audio {

class AudioEngine;

struct ActiveSound;

class AudioPlayback {
public:
    explicit AudioPlayback(AudioEngine& engine);
    ~AudioPlayback();

    AudioPlayback(const AudioPlayback&) = delete;
    AudioPlayback& operator=(const AudioPlayback&) = delete;
    AudioPlayback(AudioPlayback&&) = delete;
    AudioPlayback& operator=(AudioPlayback&&) = delete;

    auto play(const AudioBuffer& buffer, f32 volume = 1.0f, bool loop = false) -> u32;
    // Play spatialized at a world position: miniaudio's own spatializer (the
    // inverse-distance model SpatializerNode mirrors headlessly) pans/attenuates it
    // against listener 0 (AudioEngine::set_listener). Mono sources image best.
    auto play_at(const AudioBuffer& buffer, const okn::math::Vec3& pos, f32 volume = 1.0f,
                 bool loop = false) -> u32;
    void stop(u32 sound_id);
    void set_volume(u32 sound_id, f32 volume);
    auto is_playing(u32 sound_id) const -> bool;

private:
    // pos == nullptr → flat (NO_SPATIALIZATION); pos != nullptr → spatialized at *pos.
    auto play_impl(const AudioBuffer& buffer, f32 volume, bool loop,
                   const okn::math::Vec3* pos) -> u32;

    AudioEngine* engine_ = nullptr;
    void* group_ = nullptr;
    std::unordered_map<u32, std::unique_ptr<ActiveSound>> sounds_;
    u32 next_id_ = 1;
};

} // namespace okn::audio
