#include <okn/audio/decode/decoder_opus.hpp>
namespace okn::audio {
OpusDecoder::OpusDecoder() = default;
OpusDecoder::~OpusDecoder() = default;
auto OpusDecoder::decode(const u8*, usize) -> AudioBuffer { return {}; }
} // namespace okn::audio
