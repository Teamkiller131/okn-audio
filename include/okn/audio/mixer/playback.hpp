#pragma once

#include <okn/audio/audio_types.hpp>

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
    void stop(u32 sound_id);
    void set_volume(u32 sound_id, f32 volume);
    auto is_playing(u32 sound_id) const -> bool;

private:
    AudioEngine* engine_ = nullptr;
    void* group_ = nullptr;
    std::unordered_map<u32, std::unique_ptr<ActiveSound>> sounds_;
    u32 next_id_ = 1;
};

} // namespace okn::audio
