#pragma once

#include <okn/audio/audio_types.hpp>

namespace okn::audio {

class CompressorNode {
public:
    CompressorNode(const CompressorParams& params = {});

    auto process(f32 input, u32 sample_rate) -> f32;
    void set_params(const CompressorParams& p) { params_ = p; }

private:
    CompressorParams params_;
    f32 envelope_ = 0.0f;
    f32 gain_reduction_db_ = 0.0f;

    static auto db_to_linear(f32 db) -> f32;
    static auto linear_to_db(f32 lin) -> f32;
};

} // namespace okn::audio
