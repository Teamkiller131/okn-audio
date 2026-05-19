#include <okn/audio/backend/backend_wasapi.hpp>
namespace okn::audio {
WasapiBackend::WasapiBackend() = default;
WasapiBackend::~WasapiBackend() { close(); }
auto WasapiBackend::open(u32, u32) -> bool { open_ = true; return true; }
auto WasapiBackend::close() -> void { open_ = false; }
auto WasapiBackend::start() -> void {}
auto WasapiBackend::stop() -> void {}
auto WasapiBackend::submit_buffer(const AudioBuffer&) -> void {}
} // namespace okn::audio
