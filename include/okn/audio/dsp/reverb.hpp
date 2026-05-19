#pragma once

#include <okn/audio/audio_types.hpp>

#include <array>
#include <vector>

namespace okn::audio {

class ReverbNode {
public:
    ReverbNode(const ReverbParams& params = {});

    auto process(f32 left, f32 right, f32& out_left, f32& out_right, u32 sample_rate) -> void;
    void set_params(const ReverbParams& p);

private:
    struct CombFilter {
        std::vector<f32> buffer;
        std::size_t pos = 0;
        f32 feedback = 0.0f;
    };
    struct AllPassFilter {
        std::vector<f32> buffer;
        std::size_t pos = 0;
        f32 feedback = 0.0f;
    };

    std::array<CombFilter, 4> combs_;
    std::array<AllPassFilter, 2> allpasses_;
    ReverbParams params_;
    u32 current_sample_rate_ = 44100;

    auto init(u32 sample_rate) -> void;

    static auto process_comb(CombFilter& cf, f32 input) -> f32;
    static auto process_allpass(AllPassFilter& ap, f32 input) -> f32;
};

} // namespace okn::audio
