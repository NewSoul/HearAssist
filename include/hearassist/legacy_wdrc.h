#pragma once

#include "hearassist/units.h"

#include <algorithm>

namespace hearassist {

// Exact port of EarFix PluginProcessor::calculateWDRCGain.
// This is the plugin's processor-level gain-taper curve, not a conventional
// static-compressor transfer function.
class EarFixLegacyWdrcCurve final {
public:
    static constexpr float kKneeDbFS = -40.0f;

    [[nodiscard]] static GainDb calculate_gain(
        DbFS input_level,
        GainDb soft_gain,
        float ratio) noexcept {
        if (input_level.value() <= kKneeDbFS || ratio <= 1.0f)
            return soft_gain;

        const float t = std::clamp(
            (input_level.value() - kKneeDbFS) / (0.0f - kKneeDbFS),
            0.0f, 1.0f);

        const float remaining =
            1.0f - t * (1.0f - 1.0f / ratio);

        return GainDb{soft_gain.value() * remaining};
    }
};

} // namespace hearassist
