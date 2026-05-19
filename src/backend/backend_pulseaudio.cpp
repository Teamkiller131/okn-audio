#include <okn/audio/backend/backend_pulseaudio.hpp>
namespace okn::audio {
PulseAudioBackend::PulseAudioBackend() = default;
PulseAudioBackend::~PulseAudioBackend() { close(); }
auto PulseAudioBackend::open(u32, u32) -> bool { open_ = true; return true; }
auto PulseAudioBackend::close() -> void { open_ = false; }
auto PulseAudioBackend::start() -> void {}
auto PulseAudioBackend::stop() -> void {}
auto PulseAudioBackend::submit_buffer(const AudioBuffer&) -> void {}
} // namespace okn::audio
