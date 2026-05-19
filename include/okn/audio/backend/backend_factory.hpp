#pragma once

#include <okn/audio/backend/audio_backend.hpp>

#include <memory>

namespace okn::audio {

[[nodiscard]] auto make_audio_backend(const char* name) -> std::unique_ptr<IAudioBackend>;

} // namespace okn::audio
