#pragma once

#include <okn/audio/audio_types.hpp>

#include <string>
#include <vector>

namespace okn::audio {

class AudioEngine;

class StreamPlayer {
public:
    explicit StreamPlayer(AudioEngine& engine);

    auto load(const std::string& path) -> bool;
    void play();
    void stop();
    void update();
    auto is_playing() const -> bool { return playing_; }

    auto fill_buffer(f32* output, u32 frame_count, u32 channels) -> u32;

private:
    AudioEngine* engine_;
    bool playing_ = false;
    std::vector<f32> stream_buffer_;
    std::size_t read_pos_ = 0;
    std::size_t write_pos_ = 0;
    u32 sample_rate_ = 44100;
    u32 channels_ = 2;
};

} // namespace okn::audio
