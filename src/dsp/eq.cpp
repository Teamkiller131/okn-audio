#include <okn/audio/dsp/eq.hpp>

#include <cmath>
#include <numbers>

namespace okn::audio {

EqNode::EqNode() = default;

auto EqNode::add_band(const EqBand& band, u32 sample_rate) -> void
{
    Biquad bq;
    if (band.gain_db == 0.0f) {
        if (band.frequency < sample_rate * 0.25f) {
            bq = design_lowpass(band.frequency, band.q, static_cast<f32>(sample_rate));
        } else {
            bq = design_highpass(band.frequency, band.q, static_cast<f32>(sample_rate));
        }
    } else {
        bq = design_peaking(band.frequency, band.gain_db, band.q, static_cast<f32>(sample_rate));
    }
    bands_.push_back(bq);
}

void EqNode::clear_bands()
{
    bands_.clear();
}

auto EqNode::process(f32 input) -> f32
{
    if (bypass_ || bands_.empty()) {
        return input;
    }

    f32 output = input;
    for (auto& bq : bands_) {
        f32 y = bq.b0 * output + bq.b1 * bq.x1 + bq.b2 * bq.x2 - bq.a1 * bq.y1 - bq.a2 * bq.y2;
        bq.x2 = bq.x1;
        bq.x1 = output;
        bq.y2 = bq.y1;
        bq.y1 = y;
        output = y;
    }
    return output;
}

auto EqNode::design_peaking(f32 freq, f32 gain_db, f32 q, f32 sample_rate) -> Biquad
{
    const f32 w0 = 2.0f * std::numbers::pi_v<f32> * freq / sample_rate;
    const f32 cos_w0 = std::cos(w0);
    const f32 sin_w0 = std::sin(w0);
    const f32 alpha = sin_w0 / (2.0f * q);
    const f32 a = std::pow(10.0f, gain_db / 40.0f);

    const f32 a0_inv = 1.0f / (1.0f + alpha / a);

    Biquad bq;
    bq.b0 = (1.0f + alpha * a) * a0_inv;
    bq.b1 = (-2.0f * cos_w0) * a0_inv;
    bq.b2 = (1.0f - alpha * a) * a0_inv;
    bq.a1 = (-2.0f * cos_w0) * a0_inv;
    bq.a2 = (1.0f - alpha / a) * a0_inv;
    return bq;
}

auto EqNode::design_lowpass(f32 freq, f32 q, f32 sample_rate) -> Biquad
{
    const f32 w0 = 2.0f * std::numbers::pi_v<f32> * freq / sample_rate;
    const f32 cos_w0 = std::cos(w0);
    const f32 sin_w0 = std::sin(w0);
    const f32 alpha = sin_w0 / (2.0f * q);

    const f32 a0_inv = 1.0f / (1.0f + alpha);

    Biquad bq;
    bq.b0 = ((1.0f - cos_w0) / 2.0f) * a0_inv;
    bq.b1 = (1.0f - cos_w0) * a0_inv;
    bq.b2 = ((1.0f - cos_w0) / 2.0f) * a0_inv;
    bq.a1 = (-2.0f * cos_w0) * a0_inv;
    bq.a2 = (1.0f - alpha) * a0_inv;
    return bq;
}

auto EqNode::design_highpass(f32 freq, f32 q, f32 sample_rate) -> Biquad
{
    const f32 w0 = 2.0f * std::numbers::pi_v<f32> * freq / sample_rate;
    const f32 cos_w0 = std::cos(w0);
    const f32 sin_w0 = std::sin(w0);
    const f32 alpha = sin_w0 / (2.0f * q);

    const f32 a0_inv = 1.0f / (1.0f + alpha);

    Biquad bq;
    bq.b0 = ((1.0f + cos_w0) / 2.0f) * a0_inv;
    bq.b1 = (-(1.0f + cos_w0)) * a0_inv;
    bq.b2 = ((1.0f + cos_w0) / 2.0f) * a0_inv;
    bq.a1 = (-2.0f * cos_w0) * a0_inv;
    bq.a2 = (1.0f - alpha) * a0_inv;
    return bq;
}

} // namespace okn::audio
