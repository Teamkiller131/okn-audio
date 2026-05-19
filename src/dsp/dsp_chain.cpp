#include <okn/audio/dsp/dsp_chain.hpp>

namespace okn::audio {

DspChain::DspChain() = default;

void DspChain::add_eq(const EqBand& band)
{
    eq_.add_band(band, sample_rate_);
    has_eq_ = true;
}

void DspChain::add_compressor(const CompressorParams& params)
{
    compressor_.set_params(params);
    has_compressor_ = true;
}

void DspChain::add_reverb(const ReverbParams& params)
{
    reverb_.set_params(params);
    has_reverb_ = true;
}

auto DspChain::process(f32 input) -> f32
{
    f32 output = input;

    if (has_eq_) {
        output = eq_.process(output);
    }

    if (has_compressor_) {
        output = compressor_.process(output, sample_rate_);
    }

    if (has_reverb_) {
        f32 rev_left = 0.0f;
        f32 rev_right = 0.0f;
        reverb_.process(output, output, rev_left, rev_right, sample_rate_);
        output = (rev_left + rev_right) * 0.5f;
    }

    return output;
}

void DspChain::reset(u32 sample_rate)
{
    sample_rate_ = sample_rate;
    eq_.clear_bands();
    has_eq_ = false;
    has_compressor_ = false;
    has_reverb_ = false;
}

} // namespace okn::audio
