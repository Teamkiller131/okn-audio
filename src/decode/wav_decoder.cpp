#include <okn/audio/decode/wav_decoder.hpp>

#include <cstring>

namespace okn::audio {
namespace {

auto rd_u16(const u8* p) -> u16 {
    return static_cast<u16>(p[0] | (p[1] << 8));
}
auto rd_u32(const u8* p) -> u32 {
    return static_cast<u32>(p[0]) | (static_cast<u32>(p[1]) << 8)
         | (static_cast<u32>(p[2]) << 16) | (static_cast<u32>(p[3]) << 24);
}

auto pick_format(u32 channels, u16 bits) -> AudioFormat {
    if (bits == 8) { return (channels >= 2) ? AudioFormat::kStereo8 : AudioFormat::kMono8; }
    return (channels >= 2) ? AudioFormat::kStereo16 : AudioFormat::kMono16;
}

} // namespace

WavDecoder::WavDecoder() = default;
WavDecoder::~WavDecoder() = default;

// Parses a canonical PCM WAV (RIFF/WAVE) into an owning AudioBuffer (8- or
// 16-bit). Returns an empty buffer (data == nullptr) on malformed input. The
// caller owns AudioBuffer::data and must delete[] it.
auto WavDecoder::decode(const u8* data, usize size) -> AudioBuffer {
    if (data == nullptr || size < 44) { return {}; }
    if (std::memcmp(data, "RIFF", 4) != 0 || std::memcmp(data + 8, "WAVE", 4) != 0) {
        return {};
    }

    u32 channels = 0;
    u32 rate = 0;
    u16 bits = 0;
    const u8* pcm = nullptr;
    u32 pcm_size = 0;

    usize off = 12;
    while (off + 8 <= size) {
        const u8* id = data + off;
        const u32 chunk = rd_u32(data + off + 4);
        const usize body = off + 8;
        if (body + chunk > size) { break; }

        if (std::memcmp(id, "fmt ", 4) == 0 && chunk >= 16) {
            channels = rd_u16(data + body + 2);
            rate = rd_u32(data + body + 4);
            bits = rd_u16(data + body + 14);
        } else if (std::memcmp(id, "data", 4) == 0) {
            pcm = data + body;
            pcm_size = chunk;
        }
        off = body + chunk + (chunk & 1);  // chunks are word-aligned
    }

    if (channels == 0 || rate == 0 || (bits != 8 && bits != 16) ||
        pcm == nullptr || pcm_size == 0) {
        return {};
    }

    const u32 bytes_per_frame = channels * (bits / 8u);
    if (bytes_per_frame == 0) { return {}; }

    AudioBuffer out;
    out.data = new u8[pcm_size];
    std::memcpy(out.data, pcm, pcm_size);
    out.frame_count = pcm_size / bytes_per_frame;
    out.sample_rate = rate;
    out.channels = channels;
    out.format = pick_format(channels, bits);

    sample_rate_ = rate;
    channels_ = channels;
    return out;
}

} // namespace okn::audio
