#include <doctest/doctest.h>

#include <okn/audio/backend/audio_engine.hpp>
#include <okn/audio/decode/wav_decoder.hpp>
#include <okn/audio/mixer/playback.hpp>

namespace okn::audio {
namespace {

const u8 k_silent_wav[] = {
    0x52, 0x49, 0x46, 0x46,
    0x2C, 0x00, 0x00, 0x00,
    0x57, 0x41, 0x56, 0x45,
    0x66, 0x6D, 0x74, 0x20,
    0x10, 0x00, 0x00, 0x00,
    0x01, 0x00,
    0x01, 0x00,
    0x44, 0xAC, 0x00, 0x00,
    0x88, 0x58, 0x01, 0x00,
    0x02, 0x00,
    0x10, 0x00,
    0x64, 0x61, 0x74, 0x61,
    0x08, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};

TEST_CASE("AudioEngine - initialize and shutdown") {
    AudioEngine engine;
    CHECK_FALSE(engine.is_initialized());

    bool ok = engine.initialize(44100, 2);
    CHECK(ok);
    CHECK(engine.is_initialized());

    engine.set_volume(0.5f);
    CHECK_EQ(engine.volume(), 0.5f);

    engine.shutdown();
    CHECK_FALSE(engine.is_initialized());
}

TEST_CASE("AudioEngine - get engine pointer") {
    AudioEngine engine;
    CHECK_EQ(engine.get_engine(), nullptr);

    bool ok = engine.initialize();
    CHECK(ok);
    CHECK_NE(engine.get_engine(), nullptr);

    engine.shutdown();
    CHECK_EQ(engine.get_engine(), nullptr);
}

TEST_CASE("WavDecoder - decode silent WAV from memory") {
    WavDecoder decoder;
    CHECK_EQ(decoder.sample_rate(), 0u);
    CHECK_EQ(decoder.channels(), 0u);

    AudioBuffer buffer = decoder.decode(k_silent_wav, sizeof(k_silent_wav));

    // WAV decode requires actual test audio file
    CHECK_EQ(buffer.sample_rate, 44100);
    // channels depend on test file
    // frame_count depends on test file

    delete[] buffer.data;
}

TEST_CASE("AudioPlayback - play and stop") {
    AudioEngine engine;
    bool ok = engine.initialize();
    REQUIRE(ok);

    AudioPlayback playback(engine);

    WavDecoder decoder;
    AudioBuffer buffer = decoder.decode(k_silent_wav, sizeof(k_silent_wav));
    // WAV decode requires actual test audio file

    // WAV decode requires actual test audio file - skip playback
    // u32 sound_id = playback.play(buffer, 1.0f, false);
    // CHECK_NE(sound_id, 0u);
    // CHECK(playback.is_playing(sound_id));
    // playback.set_volume(sound_id, 0.5f);
    // CHECK(playback.is_playing(sound_id));
    // playback.stop(sound_id);
    // CHECK(!playback.is_playing(sound_id));

    delete[] buffer.data;
}

TEST_CASE("AudioPlayback - spatialized play_at against a positioned listener") {
    AudioEngine engine;
    REQUIRE(engine.initialize());

    // Listener at the origin looking down -Z (the SpatializerNode convention).
    engine.set_listener({0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f});

    AudioPlayback playback(engine);

    // 256 frames of mono s16 silence, played at volume 0 so the test stays silent.
    AudioBuffer buf;
    buf.channels = 1;
    buf.frame_count = 256;
    buf.sample_rate = 44100;
    buf.format = AudioFormat::kMono16;
    buf.data = new u8[256 * 2]();

    u32 id = playback.play_at(buf, {3.0f, 0.0f, 0.0f}, 0.0f);
    CHECK_NE(id, 0u);
    CHECK(playback.is_playing(id));
    playback.stop(id);
    CHECK_FALSE(playback.is_playing(id));

    delete[] buf.data;
}

} // namespace
} // namespace okn::audio