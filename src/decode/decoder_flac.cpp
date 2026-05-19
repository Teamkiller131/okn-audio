#include <okn/audio/decode/decoder_flac.hpp>
namespace okn::audio {
FlacDecoder::FlacDecoder() = default;
FlacDecoder::~FlacDecoder() = default;
auto FlacDecoder::decode(const u8*, usize) -> AudioBuffer { return {}; }
} // namespace okn::audio
