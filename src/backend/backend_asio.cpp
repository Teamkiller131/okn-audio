#include <okn/audio/backend/backend_asio.hpp>
namespace okn::audio {
AsioBackend::AsioBackend() = default;
AsioBackend::~AsioBackend() { close(); }
auto AsioBackend::open(u32, u32) -> bool { open_ = true; return true; }
auto AsioBackend::close() -> void { open_ = false; }
auto AsioBackend::start() -> void {}
auto AsioBackend::stop() -> void {}
auto AsioBackend::submit_buffer(const AudioBuffer&) -> void {}
} // namespace okn::audio
