#pragma once

#include "hearassist/units.h"

namespace hearassist {

struct CompressionParams final {
    DbSPL threshold{50.0f};
    float ratio = 1.0f;
    float attack_ms = 5.0f;
    float release_ms = 100.0f;
    GainDb makeup_gain{0.0f};
};

} // namespace hearassist
