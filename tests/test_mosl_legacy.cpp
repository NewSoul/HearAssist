#include "hearassist/models/mosl_legacy.h"

#include <cassert>
#include <cmath>

using BassEmphasis = hearassist::MoslLegacyModel::BassEmphasis;
using hearassist::DbHL;
using hearassist::DbSPL;
using hearassist::GainDb;
using hearassist::Hertz;
using hearassist::MoslLegacyModel;

static bool near(float a, float b, float epsilon = 1.0e-5f) {
    return std::fabs(a - b) <= epsilon;
}

int main() {
    MoslLegacyModel mosl;

    // Default bass emphasis is Enhanced (1), as in EarFix source.
    assert(mosl.bass_emphasis() == BassEmphasis::Enhanced);
    assert(near(mosl.calculate_gain(Hertz{250.0f}, DbHL{50.0f}).value(), 17.0f));
    assert(near(mosl.calculate_gain(Hertz{500.0f}, DbHL{50.0f}).value(), 20.0f));
    assert(near(mosl.calculate_gain(Hertz{1000.0f}, DbHL{50.0f}).value(), 21.0f));
    assert(near(mosl.calculate_gain(Hertz{2000.0f}, DbHL{50.0f}).value(), 22.5f));
    assert(near(mosl.calculate_gain(Hertz{4000.0f}, DbHL{50.0f}).value(), 24.0f));
    assert(near(mosl.calculate_gain(Hertz{8000.0f}, DbHL{50.0f}).value(), 22.5f));
    assert(near(mosl.calculate_gain(Hertz{9000.0f}, DbHL{50.0f}).value(), 20.0f));

    // Bass emphasis values and low-frequency interpolation match the source.
    mosl.set_bass_emphasis(BassEmphasis::Neutral);
    assert(near(mosl.calculate_gain(Hertz{250.0f}, DbHL{50.0f}).value(), 16.0f));
    assert(near(mosl.calculate_gain(Hertz{375.0f}, DbHL{50.0f}).value(), 17.5f));
    mosl.set_bass_emphasis(BassEmphasis::Strong);
    assert(near(mosl.calculate_gain(Hertz{250.0f}, DbHL{50.0f}).value(), 18.0f));
    // EarFix adds the same +0.02 interpolation offset for both Enhanced and Strong.
    assert(near(mosl.calculate_gain(Hertz{500.0f}, DbHL{50.0f}).value(), 20.0f));

    // Severe low-frequency loss applies a gentle 0.1 dB per excess dB above 70.
    assert(near(mosl.calculate_gain(Hertz{500.0f}, DbHL{80.0f}).value(), 31.0f));
    assert(near(mosl.calculate_gain(Hertz{1000.0f}, DbHL{80.0f}).value(), 33.6f));

    // Brightness boost is disabled by default; enabled boost follows the 3-6 kHz shelf.
    mosl.set_bass_emphasis(BassEmphasis::Enhanced);
    assert(!mosl.brightness_boost());
    assert(near(mosl.calculate_gain(Hertz{6000.0f}, DbHL{30.0f}).value(), 13.95f));
    mosl.set_brightness_boost(true);
    assert(near(mosl.calculate_gain(Hertz{2000.0f}, DbHL{30.0f}).value(), 13.5f));
    assert(near(mosl.calculate_gain(Hertz{3000.0f}, DbHL{30.0f}).value(), 13.95f));
    assert(near(mosl.calculate_gain(Hertz{6000.0f}, DbHL{30.0f}).value(), 14.7f));
    assert(near(mosl.calculate_gain(Hertz{6000.0f}, DbHL{60.0f}).value(), 27.9f));
    // Brightness boost only applies for HL < 60 dB.
    assert(near(mosl.calculate_gain(Hertz{6000.0f}, DbHL{60.0f}).value(), 28.8f));

    // Compression ratio and threshold limits.
    assert(near(MoslLegacyModel::compression_ratio(DbHL{0.0f}), 1.0f));
    assert(near(MoslLegacyModel::compression_ratio(DbHL{60.0f}), 1.5f));
    assert(near(MoslLegacyModel::compression_ratio(DbHL{84.0f}), 1.7f));
    assert(near(MoslLegacyModel::compression_ratio(DbHL{120.0f}), 1.7f));
    mosl.set_compression_threshold(DbSPL{10.0f});
    assert(near(mosl.compression_threshold().value(), 50.0f));
    mosl.set_compression_threshold(DbSPL{90.0f});
    assert(near(mosl.compression_threshold().value(), 75.0f));

    mosl.set_compression_speed(MoslLegacyModel::Speed::Fast);
    auto fast = mosl.compression_params(Hertz{1000.0f}, DbHL{60.0f});
    assert(near(fast.threshold.value(), 75.0f));
    assert(near(fast.ratio, 1.5f));
    assert(near(fast.attack_ms, 5.0f));
    assert(near(fast.release_ms, 150.0f));
    assert(near(fast.makeup_gain.value(), 0.0f));

    mosl.set_compression_speed(MoslLegacyModel::Speed::Slow);
    auto slow = mosl.compression_params(Hertz{1000.0f}, DbHL{60.0f});
    assert(near(slow.attack_ms, 10.0f));
    assert(near(slow.release_ms, 300.0f));

    // Overall offset and final clamp.
    mosl.set_overall_gain_offset(GainDb{5.0f});
    assert(near(mosl.calculate_gain(Hertz{1000.0f}, DbHL{50.0f}).value(), 26.0f));
    mosl.set_overall_gain_offset(GainDb{100.0f});
    assert(near(mosl.calculate_gain(Hertz{1000.0f}, DbHL{50.0f}).value(), 40.0f));
    mosl.set_overall_gain_offset(GainDb{-100.0f});
    assert(near(mosl.calculate_gain(Hertz{1000.0f}, DbHL{50.0f}).value(), 0.0f));

    assert(MoslLegacyModel::has_compression());
    return 0;
}
