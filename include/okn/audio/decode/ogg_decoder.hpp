#pragma once

#include <okn/core/api/types.hpp>
#include <okn/audio/audio_types.hpp>

namespace okn::audio {

class OggDecoder : public IDecoder {
public:
    OggDecoder();
    ~OggDecoder() override;
    [[nodiscard]] auto decode(const u8* data, usize size) -> AudioBuffer override;
    [[nodiscard]] auto sample_rate() const -> u32 override { return sample_rate_; }
    [[nodiscard]] auto channels() const -> u32 override { return channels_; }

private:
    u32 sample_rate_ = 0;
    u32 channels_ = 0;
};

} // namespace okn::audio
