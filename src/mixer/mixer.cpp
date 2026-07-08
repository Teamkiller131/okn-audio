#include <okn/audio/mixer/mixer.hpp>

#include <algorithm>
#include <cmath>

namespace okn::audio {

AudioMixer::AudioMixer(AudioEngine& engine)
    : engine_(&engine)
{
}

auto AudioMixer::create_bus(const std::string& name, u32 parent) -> u32
{
    Bus bus;
    bus.name = name;
    bus.volume = 1.0f;
    bus.parent = (parent < buses_.size()) ? parent : kNoParent;
    buses_.push_back(std::move(bus));
    return static_cast<u32>(buses_.size() - 1);
}

void AudioMixer::set_bus_volume(u32 bus_id, f32 volume)
{
    if (bus_id < buses_.size()) {
        buses_[bus_id].volume = std::clamp(volume, 0.0f, 1.0f);
    }
}

void AudioMixer::set_bus_parent(u32 bus_id, u32 parent)
{
    if (bus_id >= buses_.size() || parent == bus_id) {
        return;   // a bus cannot be its own parent
    }
    buses_[bus_id].parent = (parent < buses_.size()) ? parent : kNoParent;
}

auto AudioMixer::effective_gain(u32 bus_id) const -> f32
{
    if (bus_id >= buses_.size()) {
        return 0.0f;
    }
    f32 gain = 1.0f;
    u32 id = bus_id;
    for (int guard = 0; guard < 64 && id < buses_.size(); ++guard) {
        gain *= buses_[id].volume;
        id = buses_[id].parent;
    }
    return gain;
}

void AudioMixer::set_duck(u32 target_bus, u32 source_bus, f32 factor)
{
    if (target_bus < buses_.size() && source_bus < buses_.size()) {
        ducks_.push_back(DuckRule{target_bus, source_bus, std::clamp(factor, 0.0f, 1.0f)});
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

void AudioMixer::unroute_sound(u32 sound_id)
{
    for (auto& bus : buses_) {
        bus.sounds.erase(std::remove(bus.sounds.begin(), bus.sounds.end(), sound_id),
                         bus.sounds.end());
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
    const std::size_t nbus = buses_.size();

    std::fill(buffer, buffer + total_samples, 0.0f);

    // Which buses have audio staged this block — drives ducking.
    std::vector<char> active(nbus, 0);
    for (std::size_t b = 0; b < nbus; ++b) {
        for (const u32 sound_id : buses_[b].sounds) {
            const auto it = staged_.find(sound_id);
            if (it != staged_.end() && !it->second.empty()) { active[b] = 1; break; }
        }
    }
    // Per-bus duck multiplier: each rule dips its target while its source is active.
    std::vector<f32> duck(nbus, 1.0f);
    for (const DuckRule& d : ducks_) {
        if (d.target < nbus && d.source < nbus && active[d.source] != 0) {
            duck[d.target] *= d.factor;
        }
    }

    for (std::size_t b = 0; b < nbus; ++b) {
        // Audible gain = master * product over the parent chain of (volume * duck).
        f32 gain = master_volume;
        u32 id = static_cast<u32>(b);
        for (int guard = 0; guard < 64 && id < nbus; ++guard) {
            gain *= buses_[id].volume * duck[id];
            id = buses_[id].parent;
        }
        if (gain <= 0.0f) {
            continue;
        }
        for (const u32 sound_id : buses_[b].sounds) {
            const auto it = staged_.find(sound_id);
            if (it == staged_.end()) {
                continue;
            }
            const auto& samples = it->second;
            const u32 n = std::min(total_samples, static_cast<u32>(samples.size()));
            for (u32 i = 0; i < n; ++i) {
                buffer[i] += samples[i] * gain;
            }
        }
    }

    for (u32 i = 0; i < total_samples; ++i) {
        buffer[i] = std::clamp(buffer[i], -1.0f, 1.0f);
    }

    staged_.clear();  // staged PCM is one-shot per block
}

} // namespace okn::audio
