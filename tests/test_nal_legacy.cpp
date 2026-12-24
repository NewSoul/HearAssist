#include "hearassist/models/nal_legacy.h"

#include <cassert>
#include <cmath>

using hearassist::DbHL;
using hearassist::DbSPL;
using hearassist::GainDb;
using hearassist::Hertz;
using hearassist::NalLegacyModel;

static bool near(float a, float b, float epsilon = 1.0e-5f) {
    return std::fabs(a - b) <= epsilon;
}

int main() {
    NalLegacyModel nal;

    // Half-gain base plus frequency-specific legacy corrections.
    assert(near(nal.calculate_gain(Hertz{250.0f}, DbHL{40.0f}, DbSPL{50.0f}).value(), 15.0f));
    assert(near(nal.calculate_gain(Hertz{500.0f}, DbHL{40.0f}, DbSPL{50.0f}).value(), 17.0f));
    assert(near(nal.calculate_gain(Hertz{1000.0f}, DbHL{40.0f}, DbSPL{50.0f}).value(), 20.0f));
    assert(near(nal.calculate_gain(Hertz{4000.0f}, DbHL{50.0f}, DbSPL{50.0f}).value(), 23.0f));
    assert(near(nal.calculate_gain(Hertz{4000.0f}, DbHL{60.0f}, DbSPL{50.0f}).value(), 28.0f));
    assert(near(nal.calculate_gain(Hertz{4000.0f}, DbHL{70.0f}, DbSPL{50.0f}).value(), 27.5f));
    assert(near(nal.calculate_gain(Hertz{8000.0f}, DbHL{80.0f}, DbSPL{50.0f}).value(), 30.0f));

    // Frequency adjustment is zero in the middle bands not explicitly shaped.
    assert(near(nal.calculate_gain(Hertz{750.0f}, DbHL{40.0f}, DbSPL{50.0f}).value(), 20.0f));
    assert(near(nal.calculate_gain(Hertz{3000.0f}, DbHL{40.0f}, DbSPL{50.0f}).value(), 20.0f));

    // Compression is applied above threshold; at/below threshold the half-gain target remains.
    assert(near(nal.calculate_gain(Hertz{1000.0f}, DbHL{40.0f}, DbSPL{50.0f}).value(), 20.0f));
    assert(near(nal.calculate_gain(Hertz{1000.0f}, DbHL{40.0f}, DbSPL{70.0f}).value(), 10.0f));

    // Compression ratio follows HL and clamps to 1.5..3.0.
    assert(near(NalLegacyModel::compression_ratio(DbHL{0.0f}), 1.5f));
    assert(near(NalLegacyModel::compression_ratio(DbHL{40.0f}), 2.0f));
    assert(near(NalLegacyModel::compression_ratio(DbHL{80.0f}), 3.0f));
    assert(near(NalLegacyModel::compression_ratio(DbHL{120.0f}), 3.0f));

    // Threshold setter clamps to the source range 30..60 dB SPL.
    nal.set_compression_threshold(DbSPL{10.0f});
    assert(near(nal.compression_threshold().value(), 30.0f));
    nal.set_compression_threshold(DbSPL{90.0f});
    assert(near(nal.compression_threshold().value(), 60.0f));

    // Fast/Slow time constants match EarFix.
    nal.set_compression_speed(NalLegacyModel::Speed::Fast);
    auto fast = nal.compression_params(Hertz{1000.0f}, DbHL{40.0f});
    assert(near(fast.threshold.value(), 60.0f));
    assert(near(fast.ratio, 2.0f));
    assert(near(fast.attack_ms, 5.0f));
    assert(near(fast.release_ms, 50.0f));
    assert(near(fast.makeup_gain.value(), 0.0f));

    nal.set_compression_speed(NalLegacyModel::Speed::Slow);
    auto slow = nal.compression_params(Hertz{1000.0f}, DbHL{40.0f});
    assert(near(slow.attack_ms, 10.0f));
    assert(near(slow.release_ms, 150.0f));

    // Overall offset is added before the final 0..40 dB clamp.
    nal.set_overall_gain_offset(GainDb{5.0f});
    assert(near(nal.calculate_gain(Hertz{1000.0f}, DbHL{40.0f}, DbSPL{60.0f}).value(), 25.0f));
    nal.set_overall_gain_offset(GainDb{100.0f});
    assert(near(nal.calculate_gain(Hertz{1000.0f}, DbHL{40.0f}, DbSPL{50.0f}).value(), 40.0f));
    nal.set_overall_gain_offset(GainDb{-100.0f});
    assert(near(nal.calculate_gain(Hertz{1000.0f}, DbHL{40.0f}, DbSPL{50.0f}).value(), 0.0f));

    assert(NalLegacyModel::has_compression());
    return 0;
}
