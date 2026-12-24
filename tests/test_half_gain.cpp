#include "hearassist/models/half_gain.h"

#include <cassert>

using hearassist::DbHL;
using hearassist::GainDb;
using hearassist::HalfGainModel;

int main() {
    // EarFix legacy half-gain formula.
    assert(HalfGainModel::calculate_gain(DbHL{40.0f}).value() == 20.0f);
    assert(HalfGainModel::calculate_gain(DbHL{60.0f}).value() == 30.0f);

    // Overall user adjustment is applied before the legacy 0..40 dB clamp.
    assert(HalfGainModel::calculate_gain(
               DbHL{40.0f}, GainDb{-5.0f}).value() == 15.0f);
    assert(HalfGainModel::calculate_gain(
               DbHL{40.0f}, GainDb{5.0f}).value() == 25.0f);

    // Lower and upper bounds match juce::jlimit(0, 40, gain).
    assert(HalfGainModel::calculate_gain(DbHL{-20.0f}).value() == 0.0f);
    assert(HalfGainModel::calculate_gain(DbHL{100.0f}).value() == 40.0f);
    assert(HalfGainModel::calculate_gain(
               DbHL{0.0f}, GainDb{-10.0f}).value() == 0.0f);

    assert(!HalfGainModel::has_compression());
    assert(HalfGainModel::compression_ratio() == 1.0f);
    return 0;
}
