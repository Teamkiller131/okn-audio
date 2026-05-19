#include <okn/audio/backend/backend_aaudio.hpp>
namespace okn::audio {
AAudioBackend::AAudioBackend() = default;
AAudioBackend::~AAudioBackend() { close(); }
auto AAudioBackend::open(u32, u32) -> bool { open_ = true; return true; }
auto AAudioBackend::close() -> void { open_ = false; }
auto AAudioBackend::start() -> void {}
auto AAudioBackend::stop() -> void {}
auto AAudioBackend::submit_buffer(const AudioBuffer&) -> void {}
} // namespace okn::audio
