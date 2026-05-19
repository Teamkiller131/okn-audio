#include <doctest/doctest.h>
#include <okn/audio/mixer/mixer.hpp>

namespace okn::audio {
namespace {

class FakeEngine {};

} // namespace

TEST_CASE("okn::audio::AudioMixer - create bus") {
    FakeEngine engine;
    AudioMixer mixer(reinterpret_cast<AudioEngine&>(engine));

    auto bus_id = mixer.create_bus("master");
    CHECK(bus_id == 0);
    CHECK(mixer.bus_count() == 1);

    auto bus_id2 = mixer.create_bus("sfx");
    CHECK(bus_id2 == 1);
    CHECK(mixer.bus_count() == 2);
}

TEST_CASE("okn::audio::AudioMixer - set bus volume") {
    FakeEngine engine;
    AudioMixer mixer(reinterpret_cast<AudioEngine&>(engine));

    auto bus_id = mixer.create_bus("master");
    mixer.set_bus_volume(bus_id, 0.5f);

    mixer.set_bus_volume(999, 0.0f);
}

TEST_CASE("okn::audio::AudioMixer - route sound") {
    FakeEngine engine;
    AudioMixer mixer(reinterpret_cast<AudioEngine&>(engine));

    auto bus_id = mixer.create_bus("music");
    mixer.route_sound(42, bus_id);
    mixer.route_sound(42, bus_id);

    mixer.route_sound(99, 999);
}

TEST_CASE("okn::audio::AudioMixer - process empty") {
    FakeEngine engine;
    AudioMixer mixer(reinterpret_cast<AudioEngine&>(engine));

    std::vector<f32> buffer(256, -1.0f);
    mixer.process(buffer.data(), 128, 2);

    for (auto v : buffer) {
        CHECK(v == doctest::Approx(0.0f).epsilon(0.001f));
    }
}

TEST_CASE("okn::audio::AudioMixer - process with bus") {
    FakeEngine engine;
    AudioMixer mixer(reinterpret_cast<AudioEngine&>(engine));

    mixer.create_bus("master");
    mixer.master_volume = 0.8f;

    std::vector<f32> buffer(64, 0.0f);
    mixer.process(buffer.data(), 32, 2);

    for (auto v : buffer) {
        CHECK(v == doctest::Approx(0.8f).epsilon(0.01f));
    }
}

TEST_CASE("okn::audio::AudioMixer - master volume") {
    FakeEngine engine;
    AudioMixer mixer(reinterpret_cast<AudioEngine&>(engine));
    CHECK(mixer.master_volume == doctest::Approx(1.0f));

    mixer.master_volume = 0.5f;
    CHECK(mixer.master_volume == doctest::Approx(0.5f));
}

TEST_CASE("okn::audio::AudioMixer - multiple buses") {
    FakeEngine engine;
    AudioMixer mixer(reinterpret_cast<AudioEngine&>(engine));

    mixer.create_bus("a");
    mixer.create_bus("b");
    mixer.master_volume = 1.0f;

    std::vector<f32> buffer(32, 0.0f);
    mixer.process(buffer.data(), 16, 2);

    for (auto v : buffer) {
        CHECK(v == doctest::Approx(2.0f).epsilon(0.01f));
    }
}

} // namespace okn::audio
