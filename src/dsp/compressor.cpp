#include <okn/audio/dsp/compressor.hpp>

#include <algorithm>
#include <cmath>

namespace okn::audio {

CompressorNode::CompressorNode(const CompressorParams& params)
    : params_(params)
{
}

auto CompressorNode::db_to_linear(f32 db) -> f32
{
    return std::pow(10.0f, db / 20.0f);
}

auto CompressorNode::linear_to_db(f32 lin) -> f32
{
    if (lin < 1e-10f) {
        return -200.0f;
    }
    return 20.0f * std::log10(lin);
}

auto CompressorNode::process(f32 input, u32 sample_rate) -> f32
{
    const f32 sr = static_cast<f32>(sample_rate);

    const f32 attack_coeff = std::exp(-1.0f / (sr * params_.attack_ms / 1000.0f));
    const f32 release_coeff = std::exp(-1.0f / (sr * params_.release_ms / 1000.0f));

    const f32 abs_input = std::abs(input);

    if (abs_input > envelope_) {
        envelope_ = attack_coeff * envelope_ + (1.0f - attack_coeff) * abs_input;
    } else {
        envelope_ = release_coeff * envelope_ + (1.0f - release_coeff) * abs_input;
    }

    const f32 envelope_db = linear_to_db(std::max(envelope_, 1e-10f));
    f32 output_db;

    if (envelope_db > params_.threshold_db) {
        output_db = params_.threshold_db + (envelope_db - params_.threshold_db) / params_.ratio;
    } else {
        output_db = envelope_db;
    }

    gain_reduction_db_ = output_db - envelope_db;

    const f32 total_gain_db = gain_reduction_db_ + params_.makeup_gain_db;
    const f32 gain_linear = db_to_linear(total_gain_db);

    return input * gain_linear;
}

} // namespace okn::audio
