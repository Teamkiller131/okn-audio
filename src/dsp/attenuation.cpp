#include <okn/audio/dsp/attenuation.hpp>
#include <algorithm>
#include <cmath>
namespace okn::audio {
AttenuationNode::AttenuationNode(const AttenuationParams& params) : params_(params) {}
auto AttenuationNode::process(f32 input, f32 distance) -> f32 {
    f32 d = std::max(params_.min_distance, std::min(distance, params_.max_distance));
    f32 gain = params_.min_distance / (params_.min_distance + params_.rolloff * (d - params_.min_distance));
    return input * gain;
}
} // namespace okn::audio
