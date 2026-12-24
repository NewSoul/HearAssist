#include "hearassist/audiogram.h"

#include <cassert>

using hearassist::BinauralAudiogram;
using hearassist::DbHL;
using hearassist::Hertz;
using hearassist::interpolate_hearing_loss;

int main() {
    BinauralAudiogram audiogram{};
    audiogram.left.thresholds = {
        DbHL{10.0f}, DbHL{20.0f}, DbHL{40.0f},
        DbHL{50.0f}, DbHL{60.0f}, DbHL{70.0f}
    };
    audiogram.right.thresholds = {
        DbHL{15.0f}, DbHL{25.0f}, DbHL{45.0f},
        DbHL{55.0f}, DbHL{65.0f}, DbHL{75.0f}
    };

    // Exact audiogram frequencies return the original entered values.
    assert(interpolate_hearing_loss(audiogram.left, Hertz{250.0f}).value() == 10.0f);
    assert(interpolate_hearing_loss(audiogram.left, Hertz{1000.0f}).value() == 40.0f);
    assert(interpolate_hearing_loss(audiogram.right, Hertz{8000.0f}).value() == 75.0f);

    // EarFix legacy behavior: linear interpolation in Hz, not log frequency.
    assert(interpolate_hearing_loss(audiogram.left, Hertz{375.0f}).value() == 15.0f);
    assert(interpolate_hearing_loss(audiogram.left, Hertz{750.0f}).value() == 30.0f);

    // Frequencies outside the measured range clamp to the nearest endpoint.
    assert(interpolate_hearing_loss(audiogram.left, Hertz{100.0f}).value() == 10.0f);
    assert(interpolate_hearing_loss(audiogram.left, Hertz{12000.0f}).value() == 70.0f);

    // Left and right audiograms remain independent.
    assert(interpolate_hearing_loss(audiogram.right, Hertz{250.0f}).value() == 15.0f);
    return 0;
}
