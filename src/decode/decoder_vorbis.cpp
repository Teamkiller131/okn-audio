#include <okn/audio/decode/decoder_vorbis.hpp>

#include <cstdlib>
#include <cstring>

// OGG/Vorbis is not one of miniaudio's built-in decoders, so decode it with
// stb_vorbis (from the stb port). The implementation is compiled here only.
#ifdef OKN_AUDIO_HAS_STB
#define STB_VORBIS_NO_STDIO
#define STB_VORBIS_NO_PUSHDATA_API
// stb_vorbis.c is third-party and trips several MSVC /W4 warnings (this TU is
// built with /WX). Silence them only around the vendored include.
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4100 4127 4189 4244 4245 4456 4457 4505 4701 4703)
#endif
#include <stb_vorbis.c>
#if defined(_MSC_VER)
#pragma warning(pop)
#endif
#endif

namespace okn::audio {

VorbisDecoder::VorbisDecoder() = default;
VorbisDecoder::~VorbisDecoder() = default;

#ifdef OKN_AUDIO_HAS_STB

auto VorbisDecoder::decode(const u8* data, usize size) -> AudioBuffer {
    if (data == nullptr || size == 0) { return {}; }

    int channels = 0;
    int rate = 0;
    short* output = nullptr;  // malloc'd interleaved frames; we free it
    const int frames =
        stb_vorbis_decode_memory(data, static_cast<int>(size), &channels, &rate, &output);
    if (frames <= 0 || output == nullptr || channels <= 0) {
        std::free(output);  // free(nullptr) is a no-op
        return {};
    }

    AudioBuffer out;
    const usize bytes = static_cast<usize>(frames) * static_cast<usize>(channels) * sizeof(short);
    out.data = new u8[bytes];
    std::memcpy(out.data, output, bytes);
    std::free(output);

    out.channels = static_cast<u32>(channels);
    out.sample_rate = static_cast<u32>(rate);
    out.frame_count = static_cast<u32>(frames);
    out.format = (channels >= 2) ? AudioFormat::kStereo16 : AudioFormat::kMono16;

    sample_rate_ = static_cast<u32>(rate);
    channels_ = static_cast<u32>(channels);
    return out;
}

#else  // stb unavailable: graceful empty result.

auto VorbisDecoder::decode(const u8* /*data*/, usize /*size*/) -> AudioBuffer { return {}; }

#endif

} // namespace okn::audio
