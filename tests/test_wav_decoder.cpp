// Real WAV decode test: build a canonical 16-bit stereo PCM WAV in memory,
// decode it, and assert the format + samples round-trip. Previously WavDecoder
// returned an empty buffer.

#include <doctest/doctest.h>
#include <okn/audio/decode/wav_decoder.hpp>
#include <vector>
#include <cstring>

using namespace okn::audio;

namespace {

void put_u16(std::vector<u8>& b, u16 v) {
    b.push_back(static_cast<u8>(v & 0xFF));
    b.push_back(static_cast<u8>((v >> 8) & 0xFF));
}
void put_u32(std::vector<u8>& b, u32 v) {
    b.push_back(static_cast<u8>(v & 0xFF));
    b.push_back(static_cast<u8>((v >> 8) & 0xFF));
    b.push_back(static_cast<u8>((v >> 16) & 0xFF));
    b.push_back(static_cast<u8>((v >> 24) & 0xFF));
}
void put_tag(std::vector<u8>& b, const char* t) {
    for (int i = 0; i < 4; ++i) { b.push_back(static_cast<u8>(t[i])); }
}

// 4 stereo frames of 16-bit PCM: L,R per frame.
std::vector<u8> make_wav() {
    const u32 rate = 44100, channels = 2, bits = 16;
    const u32 block_align = channels * (bits / 8);
    const std::int16_t samples[8] = {100, -100, 200, -200, 300, -300, 32767, -32768};
    const u32 data_size = sizeof(samples);

    std::vector<u8> w;
    put_tag(w, "RIFF"); put_u32(w, 36 + data_size); put_tag(w, "WAVE");
    put_tag(w, "fmt "); put_u32(w, 16);
    put_u16(w, 1);                       // PCM
    put_u16(w, static_cast<u16>(channels));
    put_u32(w, rate);
    put_u32(w, rate * block_align);      // byte rate
    put_u16(w, static_cast<u16>(block_align));
    put_u16(w, static_cast<u16>(bits));
    put_tag(w, "data"); put_u32(w, data_size);
    const auto* raw = reinterpret_cast<const u8*>(samples);
    w.insert(w.end(), raw, raw + data_size);
    return w;
}

} // namespace

TEST_CASE("wav decoder: decodes a 16-bit stereo PCM buffer") {
    const auto wav = make_wav();
    WavDecoder dec;
    AudioBuffer buf = dec.decode(wav.data(), wav.size());

    REQUIRE(buf.data != nullptr);
    CHECK(buf.sample_rate == 44100);
    CHECK(buf.channels == 2);
    CHECK(buf.frame_count == 4);
    CHECK(buf.format == AudioFormat::kStereo16);
    CHECK(dec.sample_rate() == 44100);
    CHECK(dec.channels() == 2);

    std::int16_t s[8];
    std::memcpy(s, buf.data, sizeof(s));
    CHECK(s[0] == 100);
    CHECK(s[1] == -100);
    CHECK(s[6] == 32767);
    CHECK(s[7] == -32768);

    delete[] buf.data;
}

TEST_CASE("wav decoder: rejects malformed input") {
    WavDecoder dec;
    CHECK(dec.decode(nullptr, 0).data == nullptr);
    const u8 garbage[8] = {'X', 'X', 'X', 'X', 0, 0, 0, 0};
    CHECK(dec.decode(garbage, sizeof(garbage)).data == nullptr);
}
