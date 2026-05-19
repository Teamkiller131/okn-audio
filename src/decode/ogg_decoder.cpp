#include <okn/audio/decode/ogg_decoder.hpp>
namespace okn::audio {
OggDecoder::OggDecoder() = default;
OggDecoder::~OggDecoder() = default;
auto OggDecoder::decode(const u8*, usize) -> AudioBuffer { return {}; }
} // namespace okn::audio
