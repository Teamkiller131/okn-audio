#include "ma_support.hpp"

#include <cstring>
#include <vector>

#ifdef OKN_AUDIO_HAS_MINIAUDIO
#include <miniaudio.h>  // declarations only; MINIAUDIO_IMPLEMENTATION lives in audio_engine.cpp

namespace okn::audio {

auto ma_decode_memory(const u8* data, usize size) -> AudioBuffer {
    if (data == nullptr || size == 0) { return {}; }

    // Decode to signed 16-bit, keeping the source channel count / sample rate
    // (0 == native), to match the engine's PCM convention.
    ma_decoder_config cfg = ma_decoder_config_init(ma_format_s16, 0, 0);
    ma_decoder decoder;
    if (ma_decoder_init_memory(data, size, &cfg, &decoder) != MA_SUCCESS) { return {}; }

    const u32 channels = decoder.outputChannels;
    const u32 rate = decoder.outputSampleRate;
    if (channels == 0) {
        ma_decoder_uninit(&decoder);
        return {};
    }

    // Read in chunks until exhausted — works for formats whose length is unknown
    // up front (e.g. MP3 streams) as well as seekable ones.
    std::vector<u8> pcm;
    constexpr ma_uint64 kChunkFrames = 4096;
    std::vector<ma_int16> tmp(static_cast<usize>(kChunkFrames) * channels);
    for (;;) {
        ma_uint64 frames_read = 0;
        const ma_result r =
            ma_decoder_read_pcm_frames(&decoder, tmp.data(), kChunkFrames, &frames_read);
        if (frames_read > 0) {
            const auto* bytes = reinterpret_cast<const u8*>(tmp.data());
            const usize byte_count =
                static_cast<usize>(frames_read) * channels * sizeof(ma_int16);
            pcm.insert(pcm.end(), bytes, bytes + byte_count);
        }
        if (r != MA_SUCCESS || frames_read < kChunkFrames) { break; }
    }
    ma_decoder_uninit(&decoder);

    if (pcm.empty()) { return {}; }

    AudioBuffer out;
    out.data = new u8[pcm.size()];
    std::memcpy(out.data, pcm.data(), pcm.size());
    out.channels = channels;
    out.sample_rate = rate;
    out.frame_count =
        static_cast<u32>(pcm.size() / (static_cast<usize>(channels) * sizeof(ma_int16)));
    out.format = (channels >= 2) ? AudioFormat::kStereo16 : AudioFormat::kMono16;
    return out;
}

} // namespace okn::audio

#else  // miniaudio unavailable: graceful empty result.

namespace okn::audio {
auto ma_decode_memory(const u8* /*data*/, usize /*size*/) -> AudioBuffer { return {}; }
} // namespace okn::audio

#endif
