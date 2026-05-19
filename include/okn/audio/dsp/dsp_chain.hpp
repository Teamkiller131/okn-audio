#pragma once

#include <okn/audio/audio_types.hpp>
#include <okn/audio/dsp/eq.hpp>
#include <okn/audio/dsp/compressor.hpp>
#include <okn/audio/dsp/reverb.hpp>

namespace okn::audio {

class DspChain {
public:
    DspChain();

    void add_eq(const EqBand& band);
    void add_compressor(const CompressorParams& params);
    void add_reverb(const ReverbParams& params);

    auto process(f32 input) -> f32;
    void reset(u32 sample_rate);

    auto eq_node() -> EqNode& { return eq_; }
    auto compressor_node() -> CompressorNode& { return compressor_; }
    auto reverb_node() -> ReverbNode& { return reverb_; }

private:
    EqNode eq_;
    CompressorNode compressor_;
    ReverbNode reverb_;
    u32 sample_rate_ = 44100;
    bool has_eq_ = false;
    bool has_compressor_ = false;
    bool has_reverb_ = false;
};

} // namespace okn::audio
