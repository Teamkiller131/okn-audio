#include <okn/audio/dsp/filter.hpp>
#include <cmath>
#include <numbers>
namespace okn::audio {
FilterNode::FilterNode(FilterType type, f32 freq, f32 q) : type_(type), freq_(freq), q_(q) {}
auto FilterNode::process(f32 input, u32 sample_rate) -> f32 {
    if (sample_rate != last_sample_rate_) { update_coefficients(sample_rate); last_sample_rate_ = sample_rate; }
    f32 y = b0_ * input + b1_ * x1_ + b2_ * x2_ - a1_ * y1_ - a2_ * y2_;
    x2_ = x1_; x1_ = input; y2_ = y1_; y1_ = y;
    return y;
}
void FilterNode::reset() { x1_ = 0.0f; x2_ = 0.0f; y1_ = 0.0f; y2_ = 0.0f; }
auto FilterNode::update_coefficients(u32 sample_rate) -> void {
    const f32 w0 = 2.0f * std::numbers::pi_v<f32> * freq_ / static_cast<f32>(sample_rate);
    const f32 cos_w0 = std::cos(w0); const f32 sin_w0 = std::sin(w0);
    const f32 alpha = sin_w0 / (2.0f * q_);
    switch (type_) {
    case FilterType::kLowpass: { const f32 a0_inv = 1.0f / (1.0f + alpha); b0_ = ((1.0f - cos_w0) / 2.0f) * a0_inv; b1_ = (1.0f - cos_w0) * a0_inv; b2_ = b0_; a1_ = -2.0f * cos_w0 * a0_inv; a2_ = (1.0f - alpha) * a0_inv; break; }
    case FilterType::kHighpass: { const f32 a0_inv = 1.0f / (1.0f + alpha); b0_ = ((1.0f + cos_w0) / 2.0f) * a0_inv; b1_ = -(1.0f + cos_w0) * a0_inv; b2_ = b0_; a1_ = -2.0f * cos_w0 * a0_inv; a2_ = (1.0f - alpha) * a0_inv; break; }
    case FilterType::kBandpass: { const f32 a0_inv = 1.0f / (1.0f + alpha); b0_ = alpha * a0_inv; b1_ = 0.0f; b2_ = -alpha * a0_inv; a1_ = -2.0f * cos_w0 * a0_inv; a2_ = (1.0f - alpha) * a0_inv; break; }
    case FilterType::kNotch: { const f32 a0_inv = 1.0f / (1.0f + alpha); b0_ = a0_inv; b1_ = -2.0f * cos_w0 * a0_inv; b2_ = a0_inv; a1_ = b1_; a2_ = (1.0f - alpha) * a0_inv; break; }
    }
}
} // namespace okn::audio
