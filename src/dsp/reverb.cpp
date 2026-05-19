#include <okn/audio/dsp/reverb.hpp>

#include <algorithm>
#include <cmath>

namespace okn::audio {

static constexpr std::array<u32, 4> k_comb_delays = {1116, 1188, 1277, 1356};
static constexpr std::array<u32, 2> k_allpass_delays = {556, 441};
static constexpr f32 k_comb_feedback_base = 0.84f;
static constexpr f32 k_allpass_feedback = 0.5f;

ReverbNode::ReverbNode(const ReverbParams& params)
    : params_(params)
{
    init(current_sample_rate_);
}

auto ReverbNode::init(u32 sample_rate) -> void
{
    current_sample_rate_ = sample_rate;

    const f32 damping = std::clamp(params_.damping, 0.0f, 1.0f);
    const f32 room_scale = std::clamp(params_.room_size, 0.1f, 1.0f);

    for (std::size_t i = 0; i < 4; ++i) {
        const u32 delay = static_cast<u32>(static_cast<f32>(k_comb_delays[i]) * room_scale * static_cast<f32>(sample_rate) / 44100.0f);
        combs_[i].buffer.assign(delay, 0.0f);
        combs_[i].pos = 0;
        combs_[i].feedback = k_comb_feedback_base * (1.0f - damping * 0.5f);
    }

    for (std::size_t i = 0; i < 2; ++i) {
        const u32 delay = static_cast<u32>(static_cast<f32>(k_allpass_delays[i]) * room_scale * static_cast<f32>(sample_rate) / 44100.0f);
        allpasses_[i].buffer.assign(delay, 0.0f);
        allpasses_[i].pos = 0;
        allpasses_[i].feedback = k_allpass_feedback;
    }
}

void ReverbNode::set_params(const ReverbParams& p)
{
    params_ = p;
    init(current_sample_rate_);
}

auto ReverbNode::process(f32 left, f32 right, f32& out_left, f32& out_right, u32 sample_rate) -> void
{
    if (sample_rate != current_sample_rate_) {
        init(sample_rate);
    }

    const f32 mono_input = (left + right) * 0.5f;

    f32 wet = 0.0f;
    for (auto& cf : combs_) {
        wet += process_comb(cf, mono_input);
    }

    for (auto& ap : allpasses_) {
        wet = process_allpass(ap, wet);
    }

    const f32 wet_scaled = wet * params_.wet_level;
    const f32 dry_left = left * params_.dry_level;
    const f32 dry_right = right * params_.dry_level;

    out_left = dry_left + wet_scaled * params_.width;
    out_right = dry_right + wet_scaled * (1.0f - params_.width);
}

auto ReverbNode::process_comb(CombFilter& cf, f32 input) -> f32
{
    const f32 output = cf.buffer[cf.pos];
    cf.buffer[cf.pos] = input + cf.feedback * output;
    cf.pos = (cf.pos + 1) % cf.buffer.size();
    return output;
}

auto ReverbNode::process_allpass(AllPassFilter& ap, f32 input) -> f32
{
    const f32 buf_out = ap.buffer[ap.pos];
    const f32 output = buf_out - ap.feedback * input;
    ap.buffer[ap.pos] = input + ap.feedback * buf_out;
    ap.pos = (ap.pos + 1) % ap.buffer.size();
    return output;
}

} // namespace okn::audio
