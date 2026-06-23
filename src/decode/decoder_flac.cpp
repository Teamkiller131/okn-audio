#include <okn/audio/decode/decoder_flac.hpp>

#include "ma_support.hpp"

namespace okn::audio {

FlacDecoder::FlacDecoder() = default;
FlacDecoder::~FlacDecoder() = default;

auto FlacDecoder::decode(const u8* data, usize size) -> AudioBuffer {
    AudioBuffer buf = ma_decode_memory(data, size);  // miniaudio (dr_flac)
    if (buf.data != nullptr) {
        sample_rate_ = buf.sample_rate;
        channels_ = buf.channels;
    }
    return buf;
}

} // namespace okn::audio
