#pragma once

#include <okn/audio/audio_types.hpp>

#include <string>
#include <unordered_map>
#include <vector>

namespace okn::audio {

class AudioEngine;

// A simple bus-based software mixer. Sounds are routed to buses; each block you
// submit the PCM for the sounds that are playing, then process() sums every
// routed sound scaled by its bus volume * master_volume into the output buffer
// and clamps to [-1, 1]. With nothing routed/submitted the output is silence.
class AudioMixer {
public:
    explicit AudioMixer(AudioEngine& engine);

    auto create_bus(const std::string& name) -> u32;
    void set_bus_volume(u32 bus_id, f32 volume);
    auto bus_count() const -> std::size_t { return buses_.size(); }

    void route_sound(u32 sound_id, u32 bus_id);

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
        std::vector<u32> sounds;
    };
    std::vector<Bus> buses_;
    std::unordered_map<u32, std::vector<f32>> staged_;  // sound_id -> PCM for this block
};

} // namespace okn::audio
