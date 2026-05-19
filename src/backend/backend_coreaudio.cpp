#include <okn/audio/backend/backend_coreaudio.hpp>
namespace okn::audio {
CoreAudioBackend::CoreAudioBackend() = default;
CoreAudioBackend::~CoreAudioBackend() { close(); }
auto CoreAudioBackend::open(u32, u32) -> bool { open_ = true; return true; }
auto CoreAudioBackend::close() -> void { open_ = false; }
auto CoreAudioBackend::start() -> void {}
auto CoreAudioBackend::stop() -> void {}
auto CoreAudioBackend::submit_buffer(const AudioBuffer&) -> void {}
} // namespace okn::audio
