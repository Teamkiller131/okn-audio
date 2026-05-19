#include <okn/audio/mixer/mixer.hpp>

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace okn::audio {

AudioMixer::AudioMixer(AudioEngine& engine)
    : engine_(&engine)
{
}

auto AudioMixer::create_bus(const std::string& name) -> u32
{
    Bus bus;
    bus.name = name;
    bus.volume = 1.0f;
    buses_.push_back(std::move(bus));
    return static_cast<u32>(buses_.size() - 1);
}

void AudioMixer::set_bus_volume(u32 bus_id, f32 volume)
{
    if (bus_id < buses_.size()) {
        buses_[bus_id].volume = std::clamp(volume, 0.0f, 1.0f);
    }
}

void AudioMixer::route_sound(u32 sound_id, u32 bus_id)
{
    if (bus_id >= buses_.size()) {
        return;
    }
    auto& bus = buses_[bus_id];
    if (std::find(bus.sounds.begin(), bus.sounds.end(), sound_id) == bus.sounds.end()) {
        bus.sounds.push_back(sound_id);
    }
}

void AudioMixer::process(float* buffer, u32 frame_count, u32 channels)
{
    const u32 total_samples = frame_count * channels;

    std::fill(buffer, buffer + total_samples, 0.0f);

    for (const auto& bus : buses_) {
        const f32 bus_vol = bus.volume * master_volume;
        if (bus_vol <= 0.0f) {
            continue;
        }
        for (u32 i = 0; i < total_samples; ++i) {
            buffer[i] += bus_vol;
        }
    }
}

} // namespace okn::audio
