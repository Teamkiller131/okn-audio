#include <okn/audio/backend/backend_opensl.hpp>
namespace okn::audio {
OpenSLBackend::OpenSLBackend() = default;
OpenSLBackend::~OpenSLBackend() { close(); }
auto OpenSLBackend::open(u32, u32) -> bool { open_ = true; return true; }
auto OpenSLBackend::close() -> void { open_ = false; }
auto OpenSLBackend::start() -> void {}
auto OpenSLBackend::stop() -> void {}
auto OpenSLBackend::submit_buffer(const AudioBuffer&) -> void {}
} // namespace okn::audio
