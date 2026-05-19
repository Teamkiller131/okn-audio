#include <okn/audio/decode/wav_decoder.hpp>
namespace okn::audio {
WavDecoder::WavDecoder() = default;
WavDecoder::~WavDecoder() = default;
auto WavDecoder::decode(const u8*, usize) -> AudioBuffer { return {}; }
} // namespace okn::audio
