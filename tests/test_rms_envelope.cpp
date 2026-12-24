#include "hearassist/rms_envelope.h"

#include <cassert>
#include <cmath>
#include <limits>

using hearassist::DbFS;
using hearassist::RmsEnvelopeFollower;

static bool near(float a, float b, float epsilon = 1.0e-3f) {
    return std::fabs(a - b) <= epsilon;
}

int main() {
    RmsEnvelopeFollower follower;

    // Invalid timing/sample-rate values are rejected.
    assert(!follower.prepare(0.0, 10.0f, 100.0f));
    assert(!follower.prepare(48000.0, 0.0f, 100.0f));
    assert(!follower.prepare(48000.0, 10.0f, -1.0f));

    assert(follower.prepare(48000.0, 10.0f, 100.0f));
    assert(near(follower.level_dbfs().value(), -120.0f));

    // A constant full-scale signal converges to 0 dBFS.
    for (int i = 0; i < 48000; ++i)
        follower.process(1.0f);
    assert(near(follower.level_dbfs().value(), 0.0f));

    // Reset returns the detector to its silence floor.
    follower.reset();
    assert(near(follower.level_dbfs().value(), -120.0f));

    // A full-scale sine converges to RMS 1/sqrt(2), or approximately -3.0103 dBFS.
    constexpr double pi = 3.14159265358979323846;
    for (int i = 0; i < 48000; ++i) {
        const float sample = static_cast<float>(
            std::sin(2.0 * pi * 1000.0 * static_cast<double>(i) / 48000.0));
        follower.process(sample);
    }
    assert(near(follower.level_dbfs().value(), -3.0103f, 0.02f));

    // Attack and release use independent time constants.
    RmsEnvelopeFollower timing;
    assert(timing.prepare(1000.0, 10.0f, 20.0f));
    for (int i = 0; i < 1000; ++i)
        timing.process(1.0f);
    assert(near(timing.level_dbfs().value(), 0.0f));

    timing.process(0.0f);
    const float expected_after_release =
        static_cast<float>(10.0 * std::log10(std::exp(-0.05)));
    assert(near(timing.level_dbfs().value(), expected_after_release));

    // Non-finite samples are treated as silence instead of poisoning detector state.
    timing.process(std::numeric_limits<float>::quiet_NaN());
    assert(std::isfinite(timing.level_dbfs().value()));

    return 0;
}
