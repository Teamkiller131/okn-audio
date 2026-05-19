#pragma once
#include <okn/audio/audio_types.hpp>
namespace okn::audio {
class WavSimpleDecoder : public IDecoder {
public:
    WavSimpleDecoder(); ~WavSimpleDecoder() override;
    [[nodiscard]] auto decode(const u8* data, usize size) -> AudioBuffer override;
    [[nodiscard]] auto sample_rate() const -> u32 override { return sample_rate_; }
    [[nodiscard]] auto channels() const -> u32 override { return channels_; }
private: u32 sample_rate_ = 44100; u32 channels_ = 2;
};
} // namespace okn::audio
