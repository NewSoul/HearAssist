#pragma once

#include "hearassist/units.h"

namespace hearassist {

// Digital-domain WDRC parameters. The knee is explicitly dBFS and is never
// inferred from a model's dB SPL threshold.
struct DigitalWdrcParams final {
    DbFS knee{ -40.0f };
    float ratio = 1.0f;
    GainDb makeup_gain{0.0f};
};

// Corrected conventional static WDRC transfer curve.
// Above the knee, output level has a 1:ratio slope. This intentionally differs
// from EarFixLegacyWdrcCurve and must remain a separately versioned behavior.
class CorrectedWdrcCurve final {
public:
    [[nodiscard]] static GainDb calculate_gain(
        DbFS input_level,
        GainDb soft_gain,
        const DigitalWdrcParams& params) noexcept {
        const float ratio = params.ratio;
        float gain = soft_gain.value() + params.makeup_gain.value();

        if (input_level.value() <= params.knee.value() || ratio <= 1.0f)
            return GainDb{gain};

        const float over_knee = input_level.value() - params.knee.value();
        gain -= over_knee * (1.0f - 1.0f / ratio);
        return GainDb{gain};
    }
};

} // namespace hearassist
