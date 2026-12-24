#include "hearassist/legacy_wdrc.h"

#include <cassert>
#include <cmath>

using hearassist::DbFS;
using hearassist::EarFixLegacyWdrcCurve;
using hearassist::GainDb;

static bool near(float a, float b, float epsilon = 1.0e-5f) {
    return std::fabs(a - b) <= epsilon;
}

int main() {
    // At and below the -40 dBFS knee, the full soft-sound target is applied.
    assert(near(EarFixLegacyWdrcCurve::calculate_gain(
        DbFS{-80.0f}, GainDb{12.0f}, 2.0f).value(), 12.0f));
    assert(near(EarFixLegacyWdrcCurve::calculate_gain(
        DbFS{-40.0f}, GainDb{12.0f}, 2.0f).value(), 12.0f));

    // The source linearly tapers the signed gain toward gain/ratio.
    assert(near(EarFixLegacyWdrcCurve::calculate_gain(
        DbFS{-30.0f}, GainDb{12.0f}, 2.0f).value(), 10.5f));
    assert(near(EarFixLegacyWdrcCurve::calculate_gain(
        DbFS{-20.0f}, GainDb{12.0f}, 2.0f).value(), 9.0f));
    assert(near(EarFixLegacyWdrcCurve::calculate_gain(
        DbFS{0.0f}, GainDb{12.0f}, 2.0f).value(), 6.0f));
    assert(near(EarFixLegacyWdrcCurve::calculate_gain(
        DbFS{6.0f}, GainDb{12.0f}, 2.0f).value(), 6.0f));

    // Ratios <=1 disable the taper.
    assert(near(EarFixLegacyWdrcCurve::calculate_gain(
        DbFS{0.0f}, GainDb{12.0f}, 1.0f).value(), 12.0f));
    assert(near(EarFixLegacyWdrcCurve::calculate_gain(
        DbFS{0.0f}, GainDb{12.0f}, 0.5f).value(), 12.0f));

    // Signed cuts are tapered toward zero in the same way.
    assert(near(EarFixLegacyWdrcCurve::calculate_gain(
        DbFS{0.0f}, GainDb{-6.0f}, 2.0f).value(), -3.0f));

    // Larger ratios reduce the remaining gain at full scale.
    assert(near(EarFixLegacyWdrcCurve::calculate_gain(
        DbFS{0.0f}, GainDb{12.0f}, 3.0f).value(), 4.0f));

    return 0;
}
