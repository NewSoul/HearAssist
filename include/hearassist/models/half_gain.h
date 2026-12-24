#pragma once

#include "hearassist/units.h"

#include <algorithm>

namespace hearassist {

// EarFix Half-Gain legacy model.
// Formula: clamp(0.5 * hearing loss + user offset, 0, 40) dB.
// This model does not perform dynamic compression.
class HalfGainModel final {
public:
    [[nodiscard]] static constexpr GainDb calculate_gain(
        DbHL hearing_loss,
        GainDb overall_gain_offset = GainDb{0.0f}) noexcept {
        const float requested_gain =
            0.5f * hearing_loss.value() + overall_gain_offset.value();

        return GainDb{std::clamp(requested_gain, 0.0f, 40.0f)};
    }

    [[nodiscard]] static constexpr bool has_compression() noexcept {
        return false;
    }

    [[nodiscard]] static constexpr float compression_ratio() noexcept {
        return 1.0f;
    }
};

} // namespace hearassist
