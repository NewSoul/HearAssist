#pragma once

#include "hearassist/units.h"

#include <algorithm>
#include <cmath>

namespace hearassist {

// One-pole RMS/power envelope follower. Prepare/configure off the audio thread;
// process() performs no allocation, locking, I/O, or logging.
class RmsEnvelopeFollower final {
public:
    [[nodiscard]] bool prepare(
        double sample_rate,
        float attack_ms,
        float release_ms) noexcept {
        if (!std::isfinite(sample_rate) || sample_rate <= 0.0 ||
            !std::isfinite(attack_ms) || attack_ms <= 0.0f ||
            !std::isfinite(release_ms) || release_ms <= 0.0f) {
            return false;
        }

        const double attack_seconds =
            static_cast<double>(attack_ms) / 1000.0;
        const double release_seconds =
            static_cast<double>(release_ms) / 1000.0;

        attack_coefficient_ =
            std::exp(-1.0 / (sample_rate * attack_seconds));
        release_coefficient_ =
            std::exp(-1.0 / (sample_rate * release_seconds));

        return true;
    }

    void reset() noexcept {
        power_ = 0.0;
    }

    [[nodiscard]] DbFS process(float sample) noexcept {
        const double finite_sample =
            std::isfinite(sample) ? static_cast<double>(sample) : 0.0;
        const double sample_power = finite_sample * finite_sample;
        const double coefficient =
            (sample_power > power_) ? attack_coefficient_
                                    : release_coefficient_;

        power_ = coefficient * power_ +
                 (1.0 - coefficient) * sample_power;

        return level_dbfs();
    }

    [[nodiscard]] DbFS level_dbfs() const noexcept {
        constexpr double kPowerFloor = 1.0e-12; // -120 dBFS
        const double safe_power = std::max(power_, kPowerFloor);
        return DbFS{static_cast<float>(10.0 * std::log10(safe_power))};
    }

    [[nodiscard]] double power() const noexcept {
        return power_;
    }

private:
    double power_ = 0.0;
    double attack_coefficient_ = 0.0;
    double release_coefficient_ = 0.0;
};

} // namespace hearassist
