#include <okn/audio/mixer/mixer.hpp>

#include <algorithm>
#include <cmath>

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

void AudioMixer::submit_samples(u32 sound_id, const f32* samples, u32 count)
{
    auto& dst = staged_[sound_id];
    dst.assign(samples, samples + count);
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
        for (const u32 sound_id : bus.sounds) {
            const auto it = staged_.find(sound_id);
            if (it == staged_.end()) {
                continue;
            }
            const auto& samples = it->second;
            const u32 n = std::min(total_samples, static_cast<u32>(samples.size()));
            for (u32 i = 0; i < n; ++i) {
                buffer[i] += samples[i] * bus_vol;
            }
        }
    }

    for (u32 i = 0; i < total_samples; ++i) {
        buffer[i] = std::clamp(buffer[i], -1.0f, 1.0f);
    }

    staged_.clear();  // staged PCM is one-shot per block
}

} // namespace okn::audio
