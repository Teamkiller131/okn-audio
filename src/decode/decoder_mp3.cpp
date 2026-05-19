#include <okn/audio/decode/decoder_mp3.hpp>
namespace okn::audio {
Mp3Decoder::Mp3Decoder() = default;
Mp3Decoder::~Mp3Decoder() = default;
auto Mp3Decoder::decode(const u8*, usize) -> AudioBuffer { return {}; }
} // namespace okn::audio
