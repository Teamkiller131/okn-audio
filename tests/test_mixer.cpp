#include <doctest/doctest.h>
#include <okn/audio/mixer/mixer.hpp>

#include <vector>

namespace okn::audio {
namespace {

class FakeEngine {};

// The mixer never dereferences the engine in the tested paths, so a fake is fine.
auto make_mixer(FakeEngine& e) -> AudioMixer {
    return AudioMixer(reinterpret_cast<AudioEngine&>(e));
}

} // namespace

TEST_CASE("okn::audio::AudioMixer - create bus") {
    FakeEngine engine;
    auto mixer = make_mixer(engine);

    auto bus_id = mixer.create_bus("master");
    CHECK(bus_id == 0);
    CHECK(mixer.bus_count() == 1);

    auto bus_id2 = mixer.create_bus("sfx");
    CHECK(bus_id2 == 1);
    CHECK(mixer.bus_count() == 2);
}

TEST_CASE("okn::audio::AudioMixer - set bus volume out of range is ignored") {
    FakeEngine engine;
    auto mixer = make_mixer(engine);

    auto bus_id = mixer.create_bus("master");
    mixer.set_bus_volume(bus_id, 0.5f);
    mixer.set_bus_volume(999, 0.0f);  // must not crash
    CHECK(mixer.bus_count() == 1);
}

TEST_CASE("okn::audio::AudioMixer - route sound dedups and ignores bad bus") {
    FakeEngine engine;
    auto mixer = make_mixer(engine);

    auto bus_id = mixer.create_bus("music");
    mixer.route_sound(42, bus_id);
    mixer.route_sound(42, bus_id);  // duplicate, ignored
    mixer.route_sound(99, 999);     // bad bus, ignored
    CHECK(mixer.bus_count() == 1);
}

TEST_CASE("okn::audio::AudioMixer - empty mix is silence") {
    FakeEngine engine;
    auto mixer = make_mixer(engine);

    std::vector<f32> buffer(256, -1.0f);
    mixer.process(buffer.data(), 128, 2);

    for (auto v : buffer) {
        CHECK(v == doctest::Approx(0.0f).epsilon(0.001f));
    }
}

TEST_CASE("okn::audio::AudioMixer - a bus with no submitted sound is silent") {
    FakeEngine engine;
    auto mixer = make_mixer(engine);

    mixer.create_bus("master");
    mixer.master_volume = 0.8f;

    std::vector<f32> buffer(64, 0.0f);
    mixer.process(buffer.data(), 32, 2);

    // No sound routed/submitted -> silence (NOT a DC offset of the bus volume).
    for (auto v : buffer) {
        CHECK(v == doctest::Approx(0.0f).epsilon(0.001f));
    }
}

TEST_CASE("okn::audio::AudioMixer - routed sound is mixed and volume-scaled") {
    FakeEngine engine;
    auto mixer = make_mixer(engine);

    const u32 bus = mixer.create_bus("sfx");
    mixer.route_sound(7, bus);

    std::vector<f32> pcm(16, 0.5f);
    mixer.submit_samples(7, pcm.data(), static_cast<u32>(pcm.size()));

    std::vector<f32> buffer(16, 0.0f);
    mixer.set_bus_volume(bus, 0.5f);
    mixer.master_volume = 0.5f;
    mixer.process(buffer.data(), 8, 2);

    // 0.5 (sample) * 0.5 (bus) * 0.5 (master) = 0.125
    for (auto v : buffer) {
        CHECK(v == doctest::Approx(0.125f).epsilon(0.001f));
    }
}

TEST_CASE("okn::audio::AudioMixer - staged samples are one-shot per block") {
    FakeEngine engine;
    auto mixer = make_mixer(engine);

    const u32 bus = mixer.create_bus("sfx");
    mixer.route_sound(1, bus);

    std::vector<f32> pcm(8, 1.0f);
    mixer.submit_samples(1, pcm.data(), static_cast<u32>(pcm.size()));

    std::vector<f32> buffer(8, 0.0f);
    mixer.process(buffer.data(), 4, 2);
    for (auto v : buffer) { CHECK(v == doctest::Approx(1.0f).epsilon(0.001f)); }

    // Second block with nothing re-submitted -> silence again.
    mixer.process(buffer.data(), 4, 2);
    for (auto v : buffer) { CHECK(v == doctest::Approx(0.0f).epsilon(0.001f)); }
}

TEST_CASE("okn::audio::AudioMixer - summed sounds clamp to [-1, 1]") {
    FakeEngine engine;
    auto mixer = make_mixer(engine);

    const u32 bus = mixer.create_bus("sfx");
    mixer.route_sound(1, bus);
    mixer.route_sound(2, bus);

    std::vector<f32> a(8, 0.7f), b(8, 0.7f);
    mixer.submit_samples(1, a.data(), static_cast<u32>(a.size()));
    mixer.submit_samples(2, b.data(), static_cast<u32>(b.size()));

    std::vector<f32> buffer(8, 0.0f);
    mixer.process(buffer.data(), 4, 2);

    // 0.7 + 0.7 = 1.4 -> clamped to 1.0
    for (auto v : buffer) { CHECK(v == doctest::Approx(1.0f).epsilon(0.001f)); }
}

TEST_CASE("okn::audio::AudioMixer - master volume default and set") {
    FakeEngine engine;
    auto mixer = make_mixer(engine);
    CHECK(mixer.master_volume == doctest::Approx(1.0f));

    mixer.master_volume = 0.5f;
    CHECK(mixer.master_volume == doctest::Approx(0.5f));
}

TEST_CASE("okn::audio::AudioMixer - bus hierarchy chains gain up to the root") {
    FakeEngine engine;
    auto mixer = make_mixer(engine);
    const auto master = mixer.create_bus("master");
    const auto sfx = mixer.create_bus("sfx", master);   // parented under master
    mixer.set_bus_volume(master, 0.8f);
    mixer.set_bus_volume(sfx, 0.5f);

    CHECK(mixer.effective_gain(master) == doctest::Approx(0.8f));
    CHECK(mixer.effective_gain(sfx) == doctest::Approx(0.4f));   // 0.5 * 0.8

    // A constant-1.0 sound on sfx mixes at master_volume(1) * 0.5 * 0.8 = 0.4.
    mixer.route_sound(100, sfx);
    const std::vector<f32> pcm(4, 1.0f);
    mixer.submit_samples(100, pcm.data(), 4);
    std::vector<float> out(4, 0.0f);
    mixer.process(out.data(), 4, 1);
    CHECK(out[0] == doctest::Approx(0.4f));
    CHECK(out[3] == doctest::Approx(0.4f));
}

TEST_CASE("okn::audio::AudioMixer - ducking dips a bus while another has audio") {
    FakeEngine engine;
    auto mixer = make_mixer(engine);
    const auto music = mixer.create_bus("music");
    const auto sfx = mixer.create_bus("sfx");
    mixer.route_sound(1, music);
    mixer.route_sound(2, sfx);
    mixer.set_duck(music, sfx, 0.25f);   // music -> 25% while sfx has audio

    const std::vector<f32> loud(4, 1.0f);
    const std::vector<f32> silent(4, 0.0f);   // active (non-empty) but contributes nothing

    // Block A: only music staged -> no duck -> full.
    mixer.submit_samples(1, loud.data(), 4);
    std::vector<float> a(4, 0.0f);
    mixer.process(a.data(), 4, 1);
    CHECK(a[0] == doctest::Approx(1.0f));

    // Block B: music + an ACTIVE sfx -> music ducked to 0.25 (sfx itself adds silence).
    mixer.submit_samples(1, loud.data(), 4);
    mixer.submit_samples(2, silent.data(), 4);
    std::vector<float> b(4, 0.0f);
    mixer.process(b.data(), 4, 1);
    CHECK(b[0] == doctest::Approx(0.25f));
}

TEST_CASE("okn::audio::AudioMixer - a flat bus mixes exactly as before (backward compatible)") {
    FakeEngine engine;
    auto mixer = make_mixer(engine);
    const auto bus = mixer.create_bus("flat");   // no parent
    mixer.set_bus_volume(bus, 0.5f);
    mixer.master_volume = 0.5f;

    CHECK(mixer.effective_gain(bus) == doctest::Approx(0.5f));

    mixer.route_sound(7, bus);
    const std::vector<f32> pcm(2, 1.0f);
    mixer.submit_samples(7, pcm.data(), 2);
    std::vector<float> out(2, 0.0f);
    mixer.process(out.data(), 2, 1);
    CHECK(out[0] == doctest::Approx(0.25f));   // 1.0 * 0.5(bus) * 0.5(master) — old formula
}

} // namespace okn::audio
