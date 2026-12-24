#include "hearassist/units.h"

#include <cassert>
#include <type_traits>

using hearassist::DbFS;
using hearassist::DbHL;
using hearassist::DbSPL;
using hearassist::GainDb;

static_assert(!std::is_convertible<DbHL, DbSPL>::value,
              "dB HL must not implicitly convert to dB SPL");
static_assert(!std::is_convertible<DbSPL, DbFS>::value,
              "dB SPL must not implicitly convert to dBFS");
static_assert(!std::is_convertible<DbHL, DbFS>::value,
              "dB HL must not implicitly convert to dBFS");
static_assert(!std::is_convertible<GainDb, DbFS>::value,
              "Gain in dB is not an absolute dBFS level");

int main() {
    constexpr DbHL audiogramThreshold{45.0f};
    constexpr DbSPL couplerLevel{70.0f};
    constexpr DbFS digitalPeak{-12.0f};
    constexpr GainDb prescribedGain{18.0f};

    assert(audiogramThreshold.value() == 45.0f);
    assert(couplerLevel.value() == 70.0f);
    assert(digitalPeak.value() == -12.0f);
    assert(prescribedGain.value() == 18.0f);
    return 0;
}
