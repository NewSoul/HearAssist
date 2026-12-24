#include "hearassist/corrected_wdrc.h"

#include <cassert>
#include <cmath>

using hearassist::CorrectedWdrcCurve;
using hearassist::DbFS;
using hearassist::DigitalWdrcParams;
using hearassist::GainDb;

static bool near(float a, float b, float epsilon = 1.0e-5f) {
    return std::fabs(a - b) <= epsilon;
}

int main() {
    DigitalWdrcParams params;
    params.knee = DbFS{-40.0f};
    params.ratio = 2.0f;
    params.makeup_gain = GainDb{0.0f};

    // Continuous at the knee: soft target remains unchanged at/below it.
    assert(near(CorrectedWdrcCurve::calculate_gain(
        DbFS{-80.0f}, GainDb{12.0f}, params).value(), 12.0f));
    assert(near(CorrectedWdrcCurve::calculate_gain(
        DbFS{-40.0f}, GainDb{12.0f}, params).value(), 12.0f));

    // 2:1 compression: 0.5 dB gain reduction for each dB above the knee.
    assert(near(CorrectedWdrcCurve::calculate_gain(
        DbFS{-30.0f}, GainDb{12.0f}, params).value(), 7.0f));
    assert(near(CorrectedWdrcCurve::calculate_gain(
        DbFS{-20.0f}, GainDb{12.0f}, params).value(), 2.0f));
    assert(near(CorrectedWdrcCurve::calculate_gain(
        DbFS{0.0f}, GainDb{12.0f}, params).value(), -8.0f));

    // Ratio 1 is a linear path; makeup gain is independently additive.
    params.ratio = 1.0f;
    params.makeup_gain = GainDb{3.0f};
    assert(near(CorrectedWdrcCurve::calculate_gain(
        DbFS{0.0f}, GainDb{12.0f}, params).value(), 15.0f));

    // 3:1 ratio: slope is one third above knee.
    params.ratio = 3.0f;
    params.makeup_gain = GainDb{0.0f};
    assert(near(CorrectedWdrcCurve::calculate_gain(
        DbFS{-20.0f}, GainDb{12.0f}, params).value(),
        12.0f - 20.0f * (1.0f - 1.0f / 3.0f)));

    // A configured digital knee is not coupled to a model SPL threshold.
    params.knee = DbFS{-30.0f};
    params.ratio = 2.0f;
    assert(near(CorrectedWdrcCurve::calculate_gain(
        DbFS{-30.0f}, GainDb{8.0f}, params).value(), 8.0f));
    assert(near(CorrectedWdrcCurve::calculate_gain(
        DbFS{-20.0f}, GainDb{8.0f}, params).value(), 3.0f));

    // Signed cuts are supported; no artificial positive-gain clamp is applied.
    params.knee = DbFS{-40.0f};
    params.ratio = 2.0f;
    assert(near(CorrectedWdrcCurve::calculate_gain(
        DbFS{-20.0f}, GainDb{-6.0f}, params).value(), -16.0f));

    return 0;
}
