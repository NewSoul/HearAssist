#pragma once

#include "hearassist/units.h"

#include <algorithm>
#include <cmath>

namespace hearassist {

// Two-stage RMS detector:
// 1) 20 ms one-pole mean-square integration for a stable RMS estimate.
// 2) Independent attack/release smoothing of the RMS amplitude envelope.
//
// Configure with prepare() off the audio thread. process() performs no allocation,
// locking, I/O, or logging.
class RmsEnvelopeFollower final {
public:
    static constexpr float kRmsIntegrationMs = 20.0f;

    [[nodiscard]] bool prepare(
        double sample_rate,
        float attack_ms,
        float release_ms) noexcept {
        if (!std::isfinite(sample_rate) || sample_rate <= 0.0 ||
            !std::isfinite(attack_ms) || attack_ms <= 0.0f ||
            !std::isfinite(release_ms) || release_ms <= 0.0f) {
            return false;
        }

        const double integration_seconds =
            static_cast<double>(kRmsIntegrationMs) / 1000.0;
        const double attack_seconds =
            static_cast<double>(attack_ms) / 1000.0;
        const double release_seconds =
            static_cast<double>(release_ms) / 1000.0;

        rms_power_coefficient_ =
            std::exp(-1.0 / (sample_rate * integration_seconds));
        attack_coefficient_ =
            std::exp(-1.0 / (sample_rate * attack_seconds));
        release_coefficient_ =
            std::exp(-1.0 / (sample_rate * release_seconds));

        return true;
    }

    void reset() noexcept {
        mean_square_ = 0.0;
        rms_envelope_ = 0.0;
    }

    [[nodiscard]] DbFS process(float sample) noexcept {
        const double finite_sample =
            std::isfinite(sample) ? static_cast<double>(sample) : 0.0;
        const double sample_power = finite_sample * finite_sample;

        mean_square_ =
            rms_power_coefficient_ * mean_square_ +
            (1.0 - rms_power_coefficient_) * sample_power;

        const double instantaneous_rms =
            std::sqrt(std::max(mean_square_, 0.0));
        const double coefficient =
            (instantaneous_rms > rms_envelope_)
                ? attack_coefficient_
                : release_coefficient_;

        rms_envelope_ =
            coefficient * rms_envelope_ +
            (1.0 - coefficient) * instantaneous_rms;

        return level_dbfs();
    }

    [[nodiscard]] DbFS level_dbfs() const noexcept {
        constexpr double kAmplitudeFloor = 1.0e-6; // -120 dBFS
        const double safe_amplitude = std::max(rms_envelope_, kAmplitudeFloor);
        return DbFS{static_cast<float>(20.0 * std::log10(safe_amplitude))};
    }

    [[nodiscard]] double mean_square() const noexcept {
        return mean_square_;
    }

private:
    double mean_square_ = 0.0;
    double rms_envelope_ = 0.0;
    double rms_power_coefficient_ = 0.0;
    double attack_coefficient_ = 0.0;
    double release_coefficient_ = 0.0;
};

} // namespace hearassist
