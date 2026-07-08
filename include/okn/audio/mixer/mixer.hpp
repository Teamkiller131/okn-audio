#pragma once

#include <okn/audio/audio_types.hpp>

#include <string>
#include <unordered_map>
#include <vector>

namespace okn::audio {

class AudioEngine;

// A bus-based software mixer. Sounds route to buses; buses form a tree (e.g. SFX and
// Music parented under Master), so a sound's gain is master_volume times the product of
// its bus's volume up the parent chain. Ducking rules lower one bus while another has
// audio this block (e.g. dip Music while SFX plays). Each block you submit the PCM for
// the playing sounds, then process() mixes them with those gains and clamps to [-1, 1];
// nothing submitted => silence. CPU-only and fully headless-testable.
class AudioMixer {
public:
    static constexpr u32 kNoParent = 0xFFFFFFFFu;   // a root bus has no parent

    explicit AudioMixer(AudioEngine& engine);

    // Create a bus, optionally parented under another (chains its gain up to a root).
    auto create_bus(const std::string& name, u32 parent = kNoParent) -> u32;
    void set_bus_volume(u32 bus_id, f32 volume);
    void set_bus_parent(u32 bus_id, u32 parent);   // kNoParent detaches (makes it a root)
    auto bus_count() const -> std::size_t { return buses_.size(); }

    // Static gain of a bus = product of its volume up the parent chain (no master, no
    // ducking). Inspection helper; the audible gain is master_volume * this * any duck.
    [[nodiscard]] auto effective_gain(u32 bus_id) const -> f32;

    // While `source` bus has audio in a block, scale `target` bus's gain by `factor`
    // (e.g. set_duck(music, sfx, 0.3f)). Multiple rules on a target compound.
    void set_duck(u32 target_bus, u32 source_bus, f32 factor);

    void route_sound(u32 sound_id, u32 bus_id);
    void unroute_sound(u32 sound_id);   // drop it from every bus (a finished/stopped voice)

    // Stage a sound's interleaved PCM for the NEXT process() call. The staged
    // samples are consumed (cleared) by process(), so submit once per block.
    void submit_samples(u32 sound_id, const f32* samples, u32 count);

    f32 master_volume = 1.0f;

    // Mix all routed+submitted sounds into `buffer` (frame_count * channels
    // interleaved floats). Clears the buffer first, so it always reflects only
    // this block. Output is clamped to [-1, 1].
    void process(float* buffer, u32 frame_count, u32 channels);

private:
    AudioEngine* engine_;
    struct Bus {
        std::string name;
        f32 volume = 1.0f;
        u32 parent = kNoParent;
        std::vector<u32> sounds;
    };
    struct DuckRule {
        u32 target = kNoParent;
        u32 source = kNoParent;
        f32 factor = 1.0f;
    };
    std::vector<Bus> buses_;
    std::vector<DuckRule> ducks_;
    std::unordered_map<u32, std::vector<f32>> staged_;  // sound_id -> PCM for this block
};

} // namespace okn::audio
