#include <okn/audio/dsp/limiter.hpp>
#include <cmath>
namespace okn::audio {
LimiterNode::LimiterNode(f32 threshold_db, f32 release_ms) : threshold_db_(threshold_db), release_ms_(release_ms) {}
auto LimiterNode::process(f32 input, u32 sample_rate) -> f32 {
    const f32 abs_in = std::fabs(input);
    const f32 threshold_linear = db_to_linear(threshold_db_);
    if (abs_in > threshold_linear) {
        const f32 target_gain = threshold_linear / abs_in;
        const f32 alpha = std::exp(-1000.0f / (release_ms_ * static_cast<f32>(sample_rate)));
        envelope_ = alpha * envelope_ + (1.0f - alpha) * target_gain;
        gain_reduction_db_ = -20.0f * std::log10(std::max(envelope_, 0.0001f));
        return input * envelope_;
    }
    const f32 alpha = std::exp(-1000.0f / (release_ms_ * static_cast<f32>(sample_rate)));
    envelope_ = alpha * envelope_ + (1.0f - alpha);
    gain_reduction_db_ = 0.0f;
    return input;
}
void LimiterNode::reset() { envelope_ = 1.0f; gain_reduction_db_ = 0.0f; }
auto LimiterNode::db_to_linear(f32 db) -> f32 { return std::pow(10.0f, db / 20.0f); }
} // namespace okn::audio
