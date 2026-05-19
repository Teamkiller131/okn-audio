#pragma once
#include <okn/audio/audio_types.hpp>
#include <vector>
namespace okn::audio {
class HrtfNode {
public:
    HrtfNode();
    auto process(f32 left, f32 right, f32 azimuth, f32 elevation, f32& out_left, f32& out_right, u32 sample_rate) -> void;
    void reset();
private:
    struct HrtfEntry { std::vector<f32> left_ir; std::vector<f32> right_ir; };
    std::vector<HrtfEntry> dataset_;
    usize num_entries_ = 0;
    auto interp_ir(const std::vector<f32>& ir, f32 fraction, usize idx_a, usize idx_b) -> f32;
};
} // namespace okn::audio
