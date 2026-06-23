#pragma once

#include <okn/audio/audio_types.hpp>

namespace okn::audio {

// Decode any miniaudio-supported container (WAV / FLAC / MP3) from a memory
// buffer into an owning 16-bit interleaved AudioBuffer. Returns an empty buffer
// (data == nullptr) on failure or when miniaudio is unavailable. The caller owns
// AudioBuffer::data and must delete[] it. Internal helper (not public API).
auto ma_decode_memory(const u8* data, usize size) -> AudioBuffer;

} // namespace okn::audio
