#include <doctest/doctest.h>
#include <okn/audio/dsp/eq.hpp>
#include <okn/audio/dsp/compressor.hpp>
#include <okn/audio/dsp/reverb.hpp>
#include <okn/audio/dsp/dsp_chain.hpp>

#include <cmath>

namespace okn::audio {
namespace {

constexpr u32 k_test_sample_rate = 44100;

} // namespace

TEST_CASE("okn::audio::EqNode - basic operation") {
    EqNode eq;
    eq.add_band(EqBand{1000.0f, 3.0f, 1.0f}, k_test_sample_rate);
    eq.add_band(EqBand{4000.0f, -6.0f, 0.7f}, k_test_sample_rate);

    auto out = eq.process(0.5f);
    CHECK(std::abs(out) < 10.0f);

    out = eq.process(0.0f);
    CHECK(std::abs(out) < 1.0f);
}

TEST_CASE("okn::audio::EqNode - bypass") {
    EqNode eq;
    eq.add_band(EqBand{1000.0f, 12.0f, 1.0f}, k_test_sample_rate);
    eq.set_bypass(true);

    auto out = eq.process(0.5f);
    CHECK(out == doctest::Approx(0.5f).epsilon(0.001f));
}

TEST_CASE("okn::audio::EqNode - clear bands") {
    EqNode eq;
    eq.add_band(EqBand{1000.0f, 6.0f, 1.0f}, k_test_sample_rate);
    eq.clear_bands();

    auto out = eq.process(0.5f);
    CHECK(out == doctest::Approx(0.5f).epsilon(0.001f));
}

TEST_CASE("okn::audio::EqNode - lowpass filter") {
    EqNode eq;
    eq.add_band(EqBand{5000.0f, 0.0f, 0.707f}, k_test_sample_rate);

    auto out = eq.process(1.0f);
    CHECK(std::abs(out) < 2.0f);
}

TEST_CASE("okn::audio::EqNode - highpass filter") {
    EqNode eq;
    eq.add_band(EqBand{20000.0f, 0.0f, 0.707f}, k_test_sample_rate);

    auto out = eq.process(1.0f);
    CHECK(std::abs(out) < 2.0f);
}

TEST_CASE("okn::audio::CompressorNode - basic operation") {
    CompressorNode comp(CompressorParams{-10.0f, 4.0f, 1.0f, 50.0f, 0.0f});

    auto out = comp.process(0.1f, k_test_sample_rate);
    CHECK(std::abs(out) < 1.0f);

    out = comp.process(0.0f, k_test_sample_rate);
    CHECK(std::abs(out) < 1.0f);
}

TEST_CASE("okn::audio::CompressorNode - above threshold") {
    CompressorNode comp(CompressorParams{-10.0f, 100.0f, 0.1f, 100.0f, 0.0f});

    for (int i = 0; i < 100; ++i) {
        comp.process(1.0f, k_test_sample_rate);
    }

    auto compressed = comp.process(1.0f, k_test_sample_rate);
    CHECK(std::abs(compressed) < std::abs(1.0f));
}

TEST_CASE("okn::audio::CompressorNode - set params") {
    CompressorNode comp;
    comp.set_params(CompressorParams{-5.0f, 2.0f, 5.0f, 80.0f, 3.0f});

    auto out = comp.process(0.5f, k_test_sample_rate);
    CHECK(std::abs(out) < 10.0f);
}

TEST_CASE("okn::audio::ReverbNode - basic operation") {
    ReverbNode reverb(ReverbParams{0.5f, 0.5f, 0.3f, 0.4f, 1.0f});

    f32 out_left = 0.0f;
    f32 out_right = 0.0f;
    reverb.process(0.5f, 0.5f, out_left, out_right, k_test_sample_rate);

    CHECK(std::abs(out_left) < 2.0f);
    CHECK(std::abs(out_right) < 2.0f);
}

TEST_CASE("okn::audio::ReverbNode - dry signal passes through") {
    ReverbNode reverb(ReverbParams{0.5f, 0.5f, 0.0f, 1.0f, 1.0f});

    f32 out_left = 0.0f;
    f32 out_right = 0.0f;
    reverb.process(0.7f, 0.3f, out_left, out_right, k_test_sample_rate);

    CHECK(out_left == doctest::Approx(0.7f).epsilon(0.01f));
    CHECK(out_right == doctest::Approx(0.3f).epsilon(0.01f));
}

TEST_CASE("okn::audio::ReverbNode - set params") {
    ReverbNode reverb;
    reverb.set_params(ReverbParams{0.8f, 0.3f, 0.5f, 0.5f, 0.5f});

    f32 out_left = 0.0f;
    f32 out_right = 0.0f;
    reverb.process(0.3f, 0.3f, out_left, out_right, k_test_sample_rate);

    CHECK(std::abs(out_left) < 2.0f);
    CHECK(std::abs(out_right) < 2.0f);
}

TEST_CASE("okn::audio::DspChain - empty chain passes through") {
    DspChain chain;

    auto out = chain.process(0.5f);
    CHECK(out == doctest::Approx(0.5f).epsilon(0.001f));
}

TEST_CASE("okn::audio::DspChain - eq only") {
    DspChain chain;
    chain.reset(k_test_sample_rate);
    chain.add_eq(EqBand{1000.0f, 3.0f, 1.0f});

    auto out = chain.process(0.3f);
    CHECK(std::abs(out) < 5.0f);
}

TEST_CASE("okn::audio::DspChain - compressor only") {
    DspChain chain;
    chain.reset(k_test_sample_rate);
    chain.add_compressor(CompressorParams{-10.0f, 4.0f, 1.0f, 50.0f, 0.0f});

    auto out = chain.process(0.4f);
    CHECK(std::abs(out) < 2.0f);
}

TEST_CASE("okn::audio::DspChain - reverb only") {
    DspChain chain;
    chain.reset(k_test_sample_rate);
    chain.add_reverb(ReverbParams{0.5f, 0.5f, 0.3f, 0.4f, 1.0f});

    auto out = chain.process(0.2f);
    CHECK(std::abs(out) < 2.0f);
}

TEST_CASE("okn::audio::DspChain - full chain") {
    DspChain chain;
    chain.reset(k_test_sample_rate);
    chain.add_eq(EqBand{2000.0f, 2.0f, 0.707f});
    chain.add_compressor(CompressorParams{-12.0f, 3.0f, 2.0f, 60.0f, 2.0f});
    chain.add_reverb(ReverbParams{0.6f, 0.4f, 0.25f, 0.5f, 0.8f});

    auto out = chain.process(0.25f);
    CHECK(std::abs(out) < 5.0f);
}

TEST_CASE("okn::audio::DspChain - node accessors") {
    DspChain chain;
    chain.reset(k_test_sample_rate);

    auto& eq = chain.eq_node();
    auto& comp = chain.compressor_node();
    auto& rev = chain.reverb_node();

    eq.add_band(EqBand{1500.0f, 1.0f, 1.0f}, k_test_sample_rate);
    comp.set_params(CompressorParams{});
    rev.set_params(ReverbParams{});

    auto out = chain.process(0.1f);
    CHECK(std::abs(out) < 2.0f);
}

} // namespace okn::audio
