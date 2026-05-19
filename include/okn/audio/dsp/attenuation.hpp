#pragma once
#include <okn/audio/audio_types.hpp>
namespace okn::audio {
struct AttenuationParams { f32 min_distance = 1.0f; f32 max_distance = 100.0f; f32 rolloff = 1.0f; };
class AttenuationNode {
public:
    AttenuationNode(const AttenuationParams& params = {});
    auto process(f32 input, f32 distance) -> f32;
    void set_params(const AttenuationParams& p) { params_ = p; }
private:
    AttenuationParams params_;
};
} // namespace okn::audio
