#include <okn/audio/stream/stream.hpp>
#include <okn/core/api/types.hpp>

#include <algorithm>
#include <fstream>
#include <vector>

namespace okn::audio {

StreamPlayer::StreamPlayer(AudioEngine& engine)
    : engine_(&engine)
{
}

auto StreamPlayer::load(const std::string& path) -> bool
{
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        return false;
    }

    const auto file_size = file.tellg();
    if (file_size < 44) {
        return false;
    }

    file.seekg(0, std::ios::beg);

    std::vector<unsigned char> header(44);
    if (!file.read(reinterpret_cast<char*>(header.data()), 44)) {
        return false;
    }

    if (header[0] != 'R' || header[1] != 'I' || header[2] != 'F' || header[3] != 'F') {
        return false;
    }

    const unsigned short num_channels = static_cast<unsigned short>(header[22] | (header[23] << 8));
    const u32 sr = static_cast<u32>(header[24] | (header[25] << 8) | (header[26] << 16) | (header[27] << 24));
    const unsigned short bits_per_sample = static_cast<unsigned short>(header[34] | (header[35] << 8));

    sample_rate_ = sr;
    channels_ = static_cast<u32>(num_channels);

    const auto data_size = static_cast<std::size_t>(file_size - static_cast<std::streamoff>(44));
    const u32 total_samples = static_cast<u32>(data_size / (bits_per_sample / 8));
    stream_buffer_.resize(total_samples);

    if (bits_per_sample == 16) {
        std::vector<short> raw_samples(total_samples);
        if (!file.read(reinterpret_cast<char*>(raw_samples.data()), static_cast<std::streamsize>(data_size))) {
            stream_buffer_.clear();
            return false;
        }
        for (u32 i = 0; i < total_samples; ++i) {
            stream_buffer_[i] = static_cast<f32>(raw_samples[i]) / 32768.0f;
        }
    } else if (bits_per_sample == 8) {
        std::vector<unsigned char> raw_samples(total_samples);
        if (!file.read(reinterpret_cast<char*>(raw_samples.data()), static_cast<std::streamsize>(data_size))) {
            stream_buffer_.clear();
            return false;
        }
        for (u32 i = 0; i < total_samples; ++i) {
            stream_buffer_[i] = (static_cast<f32>(raw_samples[i]) - 128.0f) / 128.0f;
        }
    }

    read_pos_ = 0;
    write_pos_ = 0;
    return true;
}

void StreamPlayer::play()
{
    playing_ = true;
    read_pos_ = 0;
}

void StreamPlayer::stop()
{
    playing_ = false;
}

void StreamPlayer::update()
{
    if (!playing_) {
        return;
    }
    read_pos_ += 256;
    if (read_pos_ >= stream_buffer_.size()) {
        read_pos_ = 0;
        playing_ = false;
    }
}

auto StreamPlayer::fill_buffer(f32* output, u32 frame_count, u32 channels) -> u32
{
    if (!playing_ || stream_buffer_.empty()) {
        std::fill(output, output + frame_count * channels, 0.0f);
        return frame_count;
    }

    const u32 total_samples = frame_count * channels;
    u32 samples_written = 0;

    for (u32 i = 0; i < total_samples && read_pos_ < stream_buffer_.size(); ++i) {
        output[i] = stream_buffer_[read_pos_];
        ++read_pos_;
        ++samples_written;
    }

    if (read_pos_ >= stream_buffer_.size()) {
        playing_ = false;
    }

    for (u32 i = samples_written; i < total_samples; ++i) {
        output[i] = 0.0f;
    }

    return frame_count;
}

} // namespace okn::audio
