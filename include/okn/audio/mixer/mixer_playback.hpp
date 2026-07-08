#pragma once

// The bridge that makes the AudioMixer AUDIBLE. One miniaudio data source wraps the
// mixer: every audio-device block, its read callback stages each playing voice's next
// PCM slice (submit_samples) and runs AudioMixer::process(), so the bus tree + ducking
// shape what the device actually plays. Games call play_on_bus() instead of managing
// per-sound ma_sounds — Master/Music/SFX volumes and set_duck() finally have ears.
//
// Threading: the read callback runs on the audio thread; play/stop take a short lock
// (voice list only). Configure buses/ducks BEFORE starting playback — bus topology is
// not locked. Sources are converted once at play() (resampled to the engine rate,
// mono upmixed), so the callback is copy + mix only.

#include <okn/audio/audio_types.hpp>

#include <memory>
#include <mutex>
#include <vector>

namespace okn::audio {

class AudioEngine;
class AudioMixer;

class MixerPlayback {
public:
    // Requires an initialized engine. Starts the single mixer-backed ma_sound.
    MixerPlayback(AudioEngine& engine, AudioMixer& mixer);
    ~MixerPlayback();

    MixerPlayback(const MixerPlayback&) = delete;
    MixerPlayback& operator=(const MixerPlayback&) = delete;

    // Start `buffer` on `bus` (an AudioMixer bus id). Returns a voice id (0 on failure).
    auto play_on_bus(const AudioBuffer& buffer, u32 bus, f32 volume = 1.0f, bool loop = false) -> u32;
    void stop(u32 voice_id);
    [[nodiscard]] auto is_playing(u32 voice_id) const -> bool;
    [[nodiscard]] auto active_voices() const -> u32;

    // Total frames the device has pulled through the mixer (diagnostic/testable).
    [[nodiscard]] auto frames_pulled() const -> u64;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace okn::audio
