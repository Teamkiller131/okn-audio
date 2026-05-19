#include <okn/audio/decode/decoder_wav.hpp>
namespace okn::audio { WavSimpleDecoder::WavSimpleDecoder() = default; WavSimpleDecoder::~WavSimpleDecoder() = default;
auto WavSimpleDecoder::decode(const u8*, usize) -> AudioBuffer { return {}; } } // namespace okn::audio
