#include <okn/audio/backend/audio_engine.hpp>

#ifdef OKN_AUDIO_HAS_MINIAUDIO
#pragma warning(push, 0)
#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>
#pragma warning(pop)
#endif

namespace okn::audio {

AudioEngine::AudioEngine() = default;

AudioEngine::~AudioEngine() {
    shutdown();
}

auto AudioEngine::initialize(u32 sample_rate, u32 channels) -> bool {
#ifdef OKN_AUDIO_HAS_MINIAUDIO
    if (initialized_) {
        return true;
    }

    auto* eng = new ma_engine{};
    ma_engine_config config = ma_engine_config_init();
    config.sampleRate = static_cast<ma_uint32>(sample_rate);
    config.channels = static_cast<ma_uint32>(channels);

    ma_result result = ma_engine_init(&config, eng);
    if (result != MA_SUCCESS) {
        delete eng;
        return false;
    }

    ma_engine_set_volume(eng, volume_);
    engine_ = static_cast<void*>(eng);
    initialized_ = true;
    return true;
#else
    (void)sample_rate;
    (void)channels;
    return false;
#endif
}

void AudioEngine::shutdown() {
#ifdef OKN_AUDIO_HAS_MINIAUDIO
    auto* eng = static_cast<ma_engine*>(engine_);
    if (eng != nullptr) {
        ma_engine_uninit(eng);
        delete eng;
        engine_ = nullptr;
    }
#endif
    initialized_ = false;
}

void AudioEngine::set_volume(f32 vol) {
    volume_ = vol;
#ifdef OKN_AUDIO_HAS_MINIAUDIO
    auto* eng = static_cast<ma_engine*>(engine_);
    if (eng != nullptr) {
        ma_engine_set_volume(eng, vol);
    }
#endif
}

void AudioEngine::set_listener(const okn::math::Vec3& pos, const okn::math::Vec3& forward,
                               const okn::math::Vec3& up) {
#ifdef OKN_AUDIO_HAS_MINIAUDIO
    auto* eng = static_cast<ma_engine*>(engine_);
    if (eng != nullptr) {
        ma_engine_listener_set_position(eng, 0, pos.x, pos.y, pos.z);
        ma_engine_listener_set_direction(eng, 0, forward.x, forward.y, forward.z);
        ma_engine_listener_set_world_up(eng, 0, up.x, up.y, up.z);
    }
#else
    (void)pos;
    (void)forward;
    (void)up;
#endif
}

auto AudioEngine::get_engine() -> void* {
    return engine_;
}

} // namespace okn::audio
