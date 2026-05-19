#include <okn/audio/decode/ogg_decoder.hpp>

#ifdef OKN_AUDIO_HAS_MINIAUDIO
#undef MINIAUDIO_IMPLEMENTATION
#pragma warning(push, 0)
#include <miniaudio.h>
#pragma warning(pop)
#endif

namespace okn::audio {

auto OggDecoder::decode(const u8* data, usize size) -> AudioBuffer {
    AudioBuffer result{};
#ifdef OKN_AUDIO_HAS_MINIAUDIO
    ma_decoder decoder{};

    ma_decoder_config config = ma_decoder_config_init(ma_format_s16, 0, 0);
    ma_result init_result = ma_decoder_init_memory(data, size, &config, &decoder);
    if (init_result != MA_SUCCESS) {
        return result;
    }

    sample_rate_ = static_cast<u32>(decoder.outputSampleRate);
    channels_ = static_cast<u32>(decoder.outputChannels);

    ma_uint64 total_frames = 0;
    ma_result len_result = ma_decoder_get_length_in_pcm_frames(&decoder, &total_frames);
    if (len_result != MA_SUCCESS || total_frames == 0) {
        ma_decoder_uninit(&decoder);
        return result;
    }

    result.sample_rate = sample_rate_;
    result.channels = channels_;
    result.frame_count = static_cast<u32>(total_frames);

    ma_uint64 bytes_per_frame = ma_get_bytes_per_frame(decoder.outputFormat, decoder.outputChannels);
    usize buffer_size = static_cast<usize>(total_frames * bytes_per_frame);

    result.data = new u8[buffer_size];
    ma_uint64 frames_read = 0;
    ma_result read_result = ma_decoder_read_pcm_frames(&decoder, result.data, total_frames, &frames_read);
    if (read_result != MA_SUCCESS) {
        delete[] result.data;
        result.data = nullptr;
        result.frame_count = 0;
    }

    ma_decoder_uninit(&decoder);
#else
    (void)data;
    (void)size;
#endif
    return result;
}

} // namespace okn::audio
