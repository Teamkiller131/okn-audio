#include <okn/audio/backend/backend_null.hpp>
namespace okn::audio {
NullBackend::NullBackend() = default;
NullBackend::~NullBackend() { close(); }
auto NullBackend::open(u32, u32) -> bool { open_ = true; return true; }
auto NullBackend::close() -> void { open_ = false; }
auto NullBackend::start() -> void {}
auto NullBackend::stop() -> void {}
auto NullBackend::submit_buffer(const AudioBuffer&) -> void {}
} // namespace okn::audio
