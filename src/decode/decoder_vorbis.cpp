#include <okn/audio/decode/decoder_vorbis.hpp>
namespace okn::audio { VorbisDecoder::VorbisDecoder() = default; VorbisDecoder::~VorbisDecoder() = default;
auto VorbisDecoder::decode(const u8*, usize) -> AudioBuffer { return {}; } } // namespace okn::audio
