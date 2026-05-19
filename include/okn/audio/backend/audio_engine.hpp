#pragma once

#include <okn/audio/audio_types.hpp>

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

    auto get_engine() -> void*;

private:
    void* engine_ = nullptr;
    bool initialized_ = false;
    f32 volume_ = 1.0f;
};

} // namespace okn::audio
