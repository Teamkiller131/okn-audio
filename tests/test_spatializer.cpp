#include <doctest/doctest.h>

#include <okn/audio/dsp/spatializer.hpp>
#include <okn/math/algebra/vec3.hpp>

namespace okn::audio {
namespace {
using okn::math::Vec3;
const Vec3 kFwd{0.0f, 0.0f, -1.0f};   // listener looks toward -Z, so right = +X
const Vec3 kUp{0.0f, 1.0f, 0.0f};
}  // namespace

TEST_CASE("okn::audio::SpatializerNode - a source straight ahead is centered (equal-power)") {
    SpatializerNode sp;
    f32 l = 0.0f, r = 0.0f;
    sp.process(1.0f, 1.0f, Vec3{0, 0, -1}, Vec3{0, 0, 0}, kFwd, kUp, l, r, 48000);
    CHECK(sp.pan() == doctest::Approx(0.0f).epsilon(0.001f));
    CHECK(l == doctest::Approx(r));                 // centered
    CHECK(l * l + r * r == doctest::Approx(1.0f));  // equal-power (attenuation 1 at min dist)
}

TEST_CASE("okn::audio::SpatializerNode - a source to the right favors the right channel") {
    SpatializerNode sp;
    f32 l = 0.0f, r = 0.0f;
    sp.process(1.0f, 1.0f, Vec3{1, 0, 0}, Vec3{0, 0, 0}, kFwd, kUp, l, r, 48000);  // +X = right
    CHECK(sp.pan() > 0.9f);
    CHECK(r > l);
    CHECK(l == doctest::Approx(0.0f).epsilon(0.001f));  // hard right -> left silent
}

TEST_CASE("okn::audio::SpatializerNode - turning the listener moves the image") {
    SpatializerNode sp;
    f32 l = 0.0f, r = 0.0f;
    // Same source at +X, but the listener now faces +Z, so +X is on its LEFT.
    sp.process(1.0f, 1.0f, Vec3{1, 0, 0}, Vec3{0, 0, 0}, Vec3{0, 0, 1}, kUp, l, r, 48000);
    CHECK(sp.pan() < -0.9f);
    CHECK(l > r);
}

TEST_CASE("okn::audio::SpatializerNode - distance attenuates via the inverse model") {
    SpatializerNode sp;   // min 1, rolloff 1
    CHECK(sp.attenuation(0.5f) == doctest::Approx(1.0f));        // within min -> full
    CHECK(sp.attenuation(1.0f) == doctest::Approx(1.0f));
    CHECK(sp.attenuation(3.0f) == doctest::Approx(1.0f / 3.0f)); // 1 / (1 + 1*(3-1))
    sp.set_rolloff(0.0f);
    CHECK(sp.attenuation(100.0f) == doctest::Approx(1.0f));      // rolloff 0 -> never attenuates
}

TEST_CASE("okn::audio::SpatializerNode - a far source is quieter than a near one, still centered") {
    SpatializerNode sp;
    f32 ln = 0.0f, rn = 0.0f, lf = 0.0f, rf = 0.0f;
    sp.process(1.0f, 1.0f, Vec3{0, 0, -1}, Vec3{0, 0, 0}, kFwd, kUp, ln, rn, 48000);  // dist 1
    sp.process(1.0f, 1.0f, Vec3{0, 0, -5}, Vec3{0, 0, 0}, kFwd, kUp, lf, rf, 48000);  // dist 5
    CHECK(lf < ln);                     // farther -> quieter
    CHECK(lf == doctest::Approx(rf));   // straight ahead -> still centered
}

TEST_CASE("okn::audio::SpatializerNode - a source at the listener is centered at full gain") {
    SpatializerNode sp;
    f32 l = 0.0f, r = 0.0f;
    sp.process(1.0f, 1.0f, Vec3{0, 0, 0}, Vec3{0, 0, 0}, kFwd, kUp, l, r, 48000);
    CHECK(sp.pan() == doctest::Approx(0.0f));
    CHECK(l == doctest::Approx(r));
    CHECK(l == doctest::Approx(1.0f));
}

}  // namespace okn::audio
