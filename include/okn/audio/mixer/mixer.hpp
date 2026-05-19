#pragma once

#include <okn/audio/audio_types.hpp>

#include <string>
#include <vector>

namespace okn::audio {

class AudioEngine;

class AudioMixer {
public:
    explicit AudioMixer(AudioEngine& engine);

    auto create_bus(const std::string& name) -> u32;
    void set_bus_volume(u32 bus_id, f32 volume);
    auto bus_count() const -> std::size_t { return buses_.size(); }

    void route_sound(u32 sound_id, u32 bus_id);

    f32 master_volume = 1.0f;

    void process(float* buffer, u32 frame_count, u32 channels);

private:
    AudioEngine* engine_;
    struct Bus {
        std::string name;
        f32 volume = 1.0f;
        std::vector<f32> buffer;
        std::vector<u32> sounds;
    };
    std::vector<Bus> buses_;
    std::vector<f32> sound_buffers_;
    std::vector<f32> sound_volumes_;
    std::vector<u32> sound_routing_;
};

} // namespace okn::audio
