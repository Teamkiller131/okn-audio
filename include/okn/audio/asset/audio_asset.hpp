#pragma once

#include <okn/core/api/types.hpp>
#include <okn/audio/audio_types.hpp>

#include <string>
#include <unordered_map>

namespace okn::audio {

struct AudioAsset {
    AudioBuffer buffer;
    bool loaded = false;
};

class AudioAssetManager {
public:
    auto load(const std::string& path) -> AudioAsset;
    void unload(AudioAsset& asset);

private:
    std::unordered_map<std::string, AudioAsset> cache_;
};

} // namespace okn::audio
