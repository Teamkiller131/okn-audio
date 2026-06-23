// Decodes real (ffmpeg-generated) mp3/flac/ogg fixtures and checks malformed
// input is rejected. Fixtures are 0.12s 440Hz mono 8kHz tones in tests/fixtures.

#include <doctest/doctest.h>

#include <okn/audio/decode/decoder_flac.hpp>
#include <okn/audio/decode/decoder_mp3.hpp>
#include <okn/audio/decode/decoder_vorbis.hpp>

#include <fstream>
#include <iterator>
#include <string>
#include <vector>

using namespace okn::audio;

namespace {

auto load_fixture(const std::string& name) -> std::vector<u8> {
#ifdef OKN_AUDIO_FIXTURES
    std::ifstream f(std::string(OKN_AUDIO_FIXTURES) + "/" + name, std::ios::binary);
    if (!f) { return {}; }
    return std::vector<u8>((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
#else
    (void)name;
    return {};
#endif
}

template <class Decoder>
void check_decodes(const std::string& file) {
    const auto bytes = load_fixture(file);
    if (bytes.empty()) {
        MESSAGE("fixture missing, skipping: " << file);
        return;
    }
    Decoder dec;
    AudioBuffer buf = dec.decode(bytes.data(), bytes.size());
    REQUIRE(buf.data != nullptr);
    CHECK(buf.channels == 1);
    CHECK(buf.sample_rate == 8000);
    CHECK(buf.frame_count > 0);
    CHECK(buf.format == AudioFormat::kMono16);
    CHECK(dec.channels() == 1);
    CHECK(dec.sample_rate() == 8000);
    delete[] buf.data;
}

}  // namespace

TEST_CASE("Mp3Decoder - decodes a real MP3 (miniaudio/dr_mp3)") {
    check_decodes<Mp3Decoder>("tone.mp3");
}

TEST_CASE("FlacDecoder - decodes a real FLAC (miniaudio/dr_flac)") {
    check_decodes<FlacDecoder>("tone.flac");
}

TEST_CASE("VorbisDecoder - decodes a real OGG/Vorbis (stb_vorbis)") {
    check_decodes<VorbisDecoder>("tone.ogg");
}

TEST_CASE("decoders - reject malformed input") {
    const u8 garbage[16] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    Mp3Decoder mp3;
    FlacDecoder flac;
    VorbisDecoder vorbis;
    CHECK(mp3.decode(garbage, sizeof(garbage)).data == nullptr);
    CHECK(flac.decode(garbage, sizeof(garbage)).data == nullptr);
    CHECK(vorbis.decode(garbage, sizeof(garbage)).data == nullptr);
    CHECK(mp3.decode(nullptr, 0).data == nullptr);
    CHECK(flac.decode(nullptr, 0).data == nullptr);
    CHECK(vorbis.decode(nullptr, 0).data == nullptr);
}
