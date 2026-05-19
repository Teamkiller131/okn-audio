#pragma once
#include <okn/audio/backend/audio_backend.hpp>
namespace okn::audio {
class AsioBackend : public IAudioBackend {
public:
    AsioBackend(); ~AsioBackend() override;
    [[nodiscard]] auto open(u32 sample_rate, u32 channels) -> bool override;
    auto close() -> void override; auto start() -> void override; auto stop() -> void override;
    auto submit_buffer(const AudioBuffer& buffer) -> void override;
    [[nodiscard]] auto is_open() const noexcept -> bool override { return open_; }
    [[nodiscard]] auto name() const -> const char* override { return "ASIO"; }
private: bool open_ = false;
};
} // namespace okn::audio
