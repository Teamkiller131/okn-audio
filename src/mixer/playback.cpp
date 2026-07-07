#include <okn/audio/mixer/playback.hpp>
#include <okn/audio/backend/audio_engine.hpp>

#ifdef OKN_AUDIO_HAS_MINIAUDIO
#undef MINIAUDIO_IMPLEMENTATION
#pragma warning(push, 0)
#include <miniaudio.h>
#pragma warning(pop)
#endif

namespace okn::audio {

struct ActiveSoundBase { virtual ~ActiveSoundBase() = default; };

#ifdef OKN_AUDIO_HAS_MINIAUDIO
struct ActiveSound : ActiveSoundBase {
    ma_sound sound;
    ma_audio_buffer_ref buffer_ref;
};
#else
struct ActiveSound : ActiveSoundBase {};
#endif

AudioPlayback::AudioPlayback(AudioEngine& engine)
    : engine_(&engine) {
#ifdef OKN_AUDIO_HAS_MINIAUDIO
    auto* grp = new ma_sound_group{};
    group_ = static_cast<void*>(grp);
    auto* ma_eng = static_cast<ma_engine*>(engine_->get_engine());
    if (ma_eng != nullptr) {
        ma_sound_group_init(ma_eng, 0, nullptr, grp);
    }
#else
    (void)engine;
#endif
}

AudioPlayback::~AudioPlayback() {
#ifdef OKN_AUDIO_HAS_MINIAUDIO
    for (auto& [id, active] : sounds_) {
        if (active != nullptr) {
            ma_sound_stop(&active->sound);
            ma_sound_uninit(&active->sound);
            ma_audio_buffer_ref_uninit(&active->buffer_ref);
        }
    }
    sounds_.clear();

    auto* grp = static_cast<ma_sound_group*>(group_);
    if (grp != nullptr) {
        ma_sound_group_uninit(grp);
        delete grp;
    }
#endif
}

auto AudioPlayback::play(const AudioBuffer& buffer, f32 volume, bool loop) -> u32 {
    return play_impl(buffer, volume, loop, nullptr);
}

auto AudioPlayback::play_at(const AudioBuffer& buffer, const okn::math::Vec3& pos, f32 volume,
                            bool loop) -> u32 {
    return play_impl(buffer, volume, loop, &pos);
}

auto AudioPlayback::play_impl(const AudioBuffer& buffer, f32 volume, bool loop,
                              const okn::math::Vec3* pos) -> u32 {
#ifdef OKN_AUDIO_HAS_MINIAUDIO
    auto* eng = static_cast<ma_engine*>(engine_->get_engine());
    auto* grp = static_cast<ma_sound_group*>(group_);
    if (eng == nullptr || grp == nullptr) {
        return 0;
    }
    if (buffer.data == nullptr || buffer.frame_count == 0) {
        return 0;
    }

    auto active = std::make_unique<ActiveSound>();

    ma_result init_ref_result = ma_audio_buffer_ref_init(
        ma_format_s16,
        static_cast<ma_uint32>(buffer.channels),
        buffer.data,
        static_cast<ma_uint64>(buffer.frame_count),
        &active->buffer_ref);
    if (init_ref_result != MA_SUCCESS) {
        return 0;
    }

    // Flat sounds opt out of miniaudio's spatializer; positional ones use it (the
    // inverse-distance + pan model SpatializerNode mirrors for the headless tests).
    ma_uint32 flags = (pos == nullptr) ? MA_SOUND_FLAG_NO_SPATIALIZATION : 0;
    if (loop) {
        ma_data_source_set_looping(reinterpret_cast<ma_data_source*>(&active->buffer_ref), MA_TRUE);
    }

    ma_result result = ma_sound_init_from_data_source(
        eng,
        reinterpret_cast<ma_data_source*>(&active->buffer_ref),
        flags,
        grp,
        &active->sound);
    if (result != MA_SUCCESS) {
        ma_audio_buffer_ref_uninit(&active->buffer_ref);
        return 0;
    }

    if (pos != nullptr) {
        ma_sound_set_position(&active->sound, pos->x, pos->y, pos->z);
    }
    ma_sound_set_volume(&active->sound, volume);
    ma_sound_start(&active->sound);

    u32 id = next_id_++;
    sounds_[id] = std::move(active);
    return id;
#else
    (void)buffer;
    (void)volume;
    (void)loop;
    (void)pos;
    return 0;
#endif
}

void AudioPlayback::stop(u32 sound_id) {
#ifdef OKN_AUDIO_HAS_MINIAUDIO
    auto it = sounds_.find(sound_id);
    if (it != sounds_.end() && it->second != nullptr) {
        ma_sound_stop(&it->second->sound);
        ma_sound_uninit(&it->second->sound);
        ma_audio_buffer_ref_uninit(&it->second->buffer_ref);
        sounds_.erase(it);
    }
#else
    (void)sound_id;
#endif
}

void AudioPlayback::set_volume(u32 sound_id, f32 volume) {
#ifdef OKN_AUDIO_HAS_MINIAUDIO
    auto it = sounds_.find(sound_id);
    if (it != sounds_.end() && it->second != nullptr) {
        ma_sound_set_volume(&it->second->sound, volume);
    }
#else
    (void)sound_id;
    (void)volume;
#endif
}

auto AudioPlayback::is_playing(u32 sound_id) const -> bool {
#ifdef OKN_AUDIO_HAS_MINIAUDIO
    auto it = sounds_.find(sound_id);
    if (it != sounds_.end() && it->second != nullptr) {
        return ma_sound_is_playing(&it->second->sound) != MA_FALSE;
    }
#else
    (void)sound_id;
#endif
    return false;
}

} // namespace okn::audio
