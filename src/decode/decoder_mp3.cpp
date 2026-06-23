#include <okn/audio/decode/decoder_mp3.hpp>

#include "ma_support.hpp"

namespace okn::audio {

Mp3Decoder::Mp3Decoder() = default;
Mp3Decoder::~Mp3Decoder() = default;

auto Mp3Decoder::decode(const u8* data, usize size) -> AudioBuffer {
    AudioBuffer buf = ma_decode_memory(data, size);  // miniaudio (dr_mp3)
    if (buf.data != nullptr) {
        sample_rate_ = buf.sample_rate;
        channels_ = buf.channels;
    }
    return buf;
}

} // namespace okn::audio
