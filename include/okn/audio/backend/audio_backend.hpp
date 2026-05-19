#pragma once

#include <okn/audio/audio_types.hpp>

namespace okn::audio {

class IAudioBackend {
public:
    virtual ~IAudioBackend() = default;

    [[nodiscard]] virtual auto open(u32 sample_rate, u32 channels) -> bool = 0;
    virtual auto close() -> void = 0;
    virtual auto start() -> void = 0;
    virtual auto stop() -> void = 0;
    virtual auto submit_buffer(const AudioBuffer& buffer) -> void = 0;
    [[nodiscard]] virtual auto is_open() const noexcept -> bool = 0;
    [[nodiscard]] virtual auto name() const -> const char* = 0;
};

} // namespace okn::audio
