#include <okn/audio/backend/backend_alsa.hpp>
namespace okn::audio {
AlsaBackend::AlsaBackend() = default;
AlsaBackend::~AlsaBackend() { close(); }
auto AlsaBackend::open(u32, u32) -> bool { open_ = true; return true; }
auto AlsaBackend::close() -> void { open_ = false; }
auto AlsaBackend::start() -> void {}
auto AlsaBackend::stop() -> void {}
auto AlsaBackend::submit_buffer(const AudioBuffer&) -> void {}
} // namespace okn::audio
