#include <okn/audio/backend/backend_xaudio2.hpp>
namespace okn::audio {
XAudio2Backend::XAudio2Backend() = default;
XAudio2Backend::~XAudio2Backend() { close(); }
auto XAudio2Backend::open(u32, u32) -> bool { open_ = true; return true; }
auto XAudio2Backend::close() -> void { open_ = false; }
auto XAudio2Backend::start() -> void {}
auto XAudio2Backend::stop() -> void {}
auto XAudio2Backend::submit_buffer(const AudioBuffer&) -> void {}
} // namespace okn::audio
