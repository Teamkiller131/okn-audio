#include <okn/audio/decode/decoder_aac.hpp>
namespace okn::audio {
AacDecoder::AacDecoder() = default;
AacDecoder::~AacDecoder() = default;
auto AacDecoder::decode(const u8*, usize) -> AudioBuffer { return {}; }
} // namespace okn::audio
