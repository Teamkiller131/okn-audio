#include <okn/audio/mixer/mixer_playback.hpp>
#include <okn/audio/mixer/mixer.hpp>
#include <okn/audio/backend/audio_engine.hpp>

#ifdef OKN_AUDIO_HAS_MINIAUDIO
#undef MINIAUDIO_IMPLEMENTATION
#pragma warning(push, 0)
#include <miniaudio.h>
#pragma warning(pop)
#endif

#include <atomic>
#include <cstring>
#include <unordered_map>

namespace okn::audio {

namespace {

// Convert a source buffer (s16, any rate, 1-2 channels) to interleaved f32 at the
// device rate/channels, once at play(): the audio callback then only copies + mixes.
auto convert_pcm(const AudioBuffer& src, u32 dst_rate, u32 dst_channels) -> std::vector<f32> {
    std::vector<f32> out;
    if (src.data == nullptr || src.frame_count == 0 || src.channels == 0) { return out; }
    const auto* s = reinterpret_cast<const std::int16_t*>(src.data);
    const u64 dst_frames =
        (static_cast<u64>(src.frame_count) * dst_rate + src.sample_rate - 1) / src.sample_rate;
    out.resize(dst_frames * dst_channels);
    for (u64 f = 0; f < dst_frames; ++f) {
        // Linear resample position in source frames.
        const double pos = static_cast<double>(f) * src.sample_rate / dst_rate;
        const u64 i0 = static_cast<u64>(pos);
        const u64 i1 = i0 + 1 < src.frame_count ? i0 + 1 : i0;
        const f32 t = static_cast<f32>(pos - static_cast<double>(i0));
        for (u32 c = 0; c < dst_channels; ++c) {
            const u32 sc = c < src.channels ? c : 0;   // mono upmix: duplicate
            const f32 a = static_cast<f32>(s[i0 * src.channels + sc]) / 32768.0f;
            const f32 b = static_cast<f32>(s[i1 * src.channels + sc]) / 32768.0f;
            out[f * dst_channels + c] = a + (b - a) * t;
        }
    }
    return out;
}

} // namespace

struct MixerPlayback::Impl {
    AudioEngine* engine = nullptr;
    AudioMixer* mixer = nullptr;

    struct Voice {
        std::vector<f32> pcm;   // interleaved at device rate/channels
        u64 cursor = 0;         // in samples (frames * channels)
        u32 bus = 0;
        f32 volume = 1.0f;
        bool loop = false;
    };

    mutable std::mutex m;
    std::unordered_map<u32, Voice> voices;
    u32 next_id = 1;
    u32 channels = 2;
    u32 sample_rate = 44100;
    std::atomic<u64> frames_pulled{0};
    std::vector<f32> scratch;

#ifdef OKN_AUDIO_HAS_MINIAUDIO
    // miniaudio hands the callbacks the ma_data_source* — which must BE the base at
    // offset 0. The wrapper keeps the base first and carries the Impl back-pointer.
    struct DsWrapper {
        ma_data_source_base base{};   // must stay the first member
        Impl* impl = nullptr;
    };
    DsWrapper ds{};
    ma_sound sound{};
    bool sound_ok = false;

    // The audio-thread pull: stage each voice's slice, mix through the bus tree.
    auto read(void* out, ma_uint64 frame_count, ma_uint64* frames_read) -> ma_result {
        auto* dst = static_cast<float*>(out);
        const u64 samples = static_cast<u64>(frame_count) * channels;
        {
            std::lock_guard<std::mutex> lk(m);
            scratch.resize(samples);
            for (auto it = voices.begin(); it != voices.end();) {
                Voice& v = it->second;
                u64 filled = 0;
                while (filled < samples) {
                    const u64 avail = v.pcm.size() - v.cursor;
                    const u64 take = avail < samples - filled ? avail : samples - filled;
                    for (u64 i = 0; i < take; ++i) {
                        scratch[filled + i] = v.pcm[v.cursor + i] * v.volume;
                    }
                    filled += take;
                    v.cursor += take;
                    if (v.cursor >= v.pcm.size()) {
                        if (v.loop) { v.cursor = 0; } else { break; }
                    }
                }
                for (u64 i = filled; i < samples; ++i) { scratch[i] = 0.0f; }
                mixer->route_sound(it->first, v.bus);
                mixer->submit_samples(it->first, scratch.data(), static_cast<u32>(samples));
                if (!v.loop && v.cursor >= v.pcm.size()) {
                    mixer->unroute_sound(it->first);
                    it = voices.erase(it);
                } else {
                    ++it;
                }
            }
            mixer->process(dst, static_cast<u32>(frame_count), channels);
        }
        frames_pulled.fetch_add(frame_count, std::memory_order_relaxed);
        if (frames_read != nullptr) { *frames_read = frame_count; }
        return MA_SUCCESS;   // an "infinite" source: silence when no voices
    }

    static auto on_read(ma_data_source* ds, void* out, ma_uint64 frames, ma_uint64* read)
        -> ma_result {
        return reinterpret_cast<DsWrapper*>(ds)->impl->read(out, frames, read);
    }
    static auto on_seek(ma_data_source*, ma_uint64) -> ma_result { return MA_NOT_IMPLEMENTED; }
    static auto on_get_format(ma_data_source* ds, ma_format* fmt, ma_uint32* ch, ma_uint32* rate,
                              ma_channel* /*map*/, size_t /*cap*/) -> ma_result {
        auto* self = reinterpret_cast<DsWrapper*>(ds)->impl;
        if (fmt != nullptr) { *fmt = ma_format_f32; }
        if (ch != nullptr) { *ch = self->channels; }
        if (rate != nullptr) { *rate = self->sample_rate; }
        return MA_SUCCESS;
    }
    static auto on_get_cursor(ma_data_source*, ma_uint64* c) -> ma_result {
        if (c != nullptr) { *c = 0; }
        return MA_NOT_IMPLEMENTED;
    }
    static auto on_get_length(ma_data_source*, ma_uint64* l) -> ma_result {
        if (l != nullptr) { *l = 0; }
        return MA_NOT_IMPLEMENTED;
    }

    static const ma_data_source_vtable kVtable;
#endif
};

#ifdef OKN_AUDIO_HAS_MINIAUDIO
const ma_data_source_vtable MixerPlayback::Impl::kVtable = {
    &MixerPlayback::Impl::on_read,
    &MixerPlayback::Impl::on_seek,
    &MixerPlayback::Impl::on_get_format,
    &MixerPlayback::Impl::on_get_cursor,
    &MixerPlayback::Impl::on_get_length,
    nullptr,   // onSetLooping
    0,         // flags
};
#endif

MixerPlayback::MixerPlayback(AudioEngine& engine, AudioMixer& mixer)
    : impl_(std::make_unique<Impl>()) {
    impl_->engine = &engine;
    impl_->mixer = &mixer;
#ifdef OKN_AUDIO_HAS_MINIAUDIO
    auto* eng = static_cast<ma_engine*>(engine.get_engine());
    if (eng == nullptr) { return; }
    impl_->channels = ma_engine_get_channels(eng);
    impl_->sample_rate = ma_engine_get_sample_rate(eng);

    ma_data_source_config cfg = ma_data_source_config_init();
    cfg.vtable = &Impl::kVtable;
    if (ma_data_source_init(&cfg, &impl_->ds.base) != MA_SUCCESS) { return; }
    impl_->ds.impl = impl_.get();

    if (ma_sound_init_from_data_source(
            eng, reinterpret_cast<ma_data_source*>(&impl_->ds),
            MA_SOUND_FLAG_NO_SPATIALIZATION, nullptr, &impl_->sound) != MA_SUCCESS) {
        ma_data_source_uninit(&impl_->ds.base);
        return;
    }
    ma_sound_start(&impl_->sound);
    impl_->sound_ok = true;
#endif
}

MixerPlayback::~MixerPlayback() {
#ifdef OKN_AUDIO_HAS_MINIAUDIO
    if (impl_->sound_ok) {
        ma_sound_stop(&impl_->sound);
        ma_sound_uninit(&impl_->sound);
        ma_data_source_uninit(&impl_->ds.base);
    }
#endif
}

auto MixerPlayback::play_on_bus(const AudioBuffer& buffer, u32 bus, f32 volume, bool loop) -> u32 {
    Impl::Voice v;
    v.pcm = convert_pcm(buffer, impl_->sample_rate, impl_->channels);
    if (v.pcm.empty()) { return 0; }
    v.bus = bus;
    v.volume = volume;
    v.loop = loop;
    std::lock_guard<std::mutex> lk(impl_->m);
    const u32 id = impl_->next_id++;
    impl_->voices.emplace(id, std::move(v));
    return id;
}

void MixerPlayback::stop(u32 voice_id) {
    std::lock_guard<std::mutex> lk(impl_->m);
    impl_->mixer->unroute_sound(voice_id);
    impl_->voices.erase(voice_id);
}

auto MixerPlayback::is_playing(u32 voice_id) const -> bool {
    std::lock_guard<std::mutex> lk(impl_->m);
    return impl_->voices.count(voice_id) > 0;
}

auto MixerPlayback::active_voices() const -> u32 {
    std::lock_guard<std::mutex> lk(impl_->m);
    return static_cast<u32>(impl_->voices.size());
}

auto MixerPlayback::frames_pulled() const -> u64 {
    return impl_->frames_pulled.load(std::memory_order_relaxed);
}

} // namespace okn::audio
