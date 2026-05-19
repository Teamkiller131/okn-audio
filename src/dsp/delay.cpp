#include <okn/audio/dsp/delay.hpp>
#include <algorithm>
#include <cmath>
namespace okn::audio {
DelayNode::DelayNode(f32 time_ms, f32 feedback, f32 wet_mix) : time_ms_(time_ms), feedback_(feedback), wet_mix_(wet_mix) { buffer_.resize(88200, 0.0f); }
void DelayNode::set_time(f32 ms) { time_ms_ = std::max(1.0f, ms); }
auto DelayNode::process(f32 input, u32 sample_rate) -> f32 {
    delay_samples_ = static_cast<usize>(time_ms_ * static_cast<f32>(sample_rate) / 1000.0f);
    delay_samples_ = std::min(delay_samples_, buffer_.size() - 1);
    usize read_pos = (write_pos_ + buffer_.size() - delay_samples_) % buffer_.size();
    f32 delayed = buffer_[read_pos];
    buffer_[write_pos_] = input + delayed * feedback_;
    write_pos_ = (write_pos_ + 1) % buffer_.size();
    return input * (1.0f - wet_mix_) + delayed * wet_mix_;
}
void DelayNode::reset() { std::fill(buffer_.begin(), buffer_.end(), 0.0f); write_pos_ = 0; }
} // namespace okn::audio
