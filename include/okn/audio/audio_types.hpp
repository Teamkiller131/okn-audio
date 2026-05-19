#pragma once

#include <okn/core/api/types.hpp>

namespace okn::audio {

using okn::core::u8;
using okn::core::u16;
using okn::core::u32;
using okn::core::u64;
using okn::core::f32;
using okn::core::f64;
using okn::core::usize;

enum class AudioFormat : u32 { kMono8 = 0, kMono16 = 1, kStereo8 = 2, kStereo16 = 3, kFloat32 = 4 };

struct AudioBuffer {
    u8* data = nullptr;
    u32 frame_count = 0;
    u32 sample_rate = 44100;
    u32 channels = 2;
    AudioFormat format = AudioFormat::kStereo16;
};

// ── DSP 参数 ──

struct EqBand { f32 frequency = 1000.0f; f32 gain_db = 0.0f; f32 q = 1.0f; };

struct CompressorParams { f32 threshold_db = -20.0f; f32 ratio = 4.0f; f32 attack_ms = 10.0f; f32 release_ms = 100.0f; f32 makeup_gain_db = 0.0f; };

struct ReverbParams { f32 room_size = 0.5f; f32 damping = 0.5f; f32 wet_level = 0.33f; f32 dry_level = 0.4f; f32 width = 1.0f; };

// ── 解码器接口 ──

class IDecoder {
public:
    virtual ~IDecoder() = default;
    [[nodiscard]] virtual auto decode(const u8* data, usize size) -> AudioBuffer = 0;
    [[nodiscard]] virtual auto sample_rate() const -> u32 = 0;
    [[nodiscard]] virtual auto channels() const -> u32 = 0;
};

} // namespace okn::audio
