#pragma once

#include "hearassist/corrected_wdrc.h"
#include "hearassist/rms_envelope.h"
#include "hearassist/six_band_splitter.h"

#include <array>
#include <cmath>

namespace hearassist {

struct BandCorrection final {
    GainDb soft_gain{0.0f};
    float ratio = 1.0f;
    GainDb makeup_gain{0.0f};
};

struct EarCorrection final {
    std::array<BandCorrection, SixBandSplitter::kBandCount> bands{};
};

// Immutable-by-convention processing parameters. Build/validate a complete
// snapshot off the audio thread, then keep it alive and unchanged for each call.
struct ProcessingSnapshot final {
    DbFS digital_knee{-40.0f};
    GainDb output_gain{0.0f};
    EarCorrection left{};
    EarCorrection right{};
};

class StereoMultibandProcessor final {
public:
    [[nodiscard]] bool prepare(
        double sample_rate,
        float attack_ms,
        float release_ms,
        float gain_smoothing_ms = 10.0f) noexcept {
        prepared_ = false;
        if (!std::isfinite(sample_rate) || sample_rate <= 0.0 ||
            !std::isfinite(gain_smoothing_ms) || gain_smoothing_ms <= 0.0f)
            return false;

        if (!left_splitter_.prepare(sample_rate) ||
            !right_splitter_.prepare(sample_rate))
            return false;

        for (auto& envelope : left_envelopes_)
            if (!envelope.prepare(sample_rate, attack_ms, release_ms))
                return false;
        for (auto& envelope : right_envelopes_)
            if (!envelope.prepare(sample_rate, attack_ms, release_ms))
                return false;

        gain_smoothing_coefficient_ = std::exp(
            -1.0 / (sample_rate * static_cast<double>(gain_smoothing_ms) / 1000.0));
        sample_rate_ = sample_rate;
        reset();
        prepared_ = true;
        return true;
    }

    [[nodiscard]] static bool validate_snapshot(
        const ProcessingSnapshot& snapshot) noexcept {
        if (!std::isfinite(snapshot.digital_knee.value()) ||
            !std::isfinite(snapshot.output_gain.value()))
            return false;

        const auto valid_ear = [](const EarCorrection& ear) {
            for (const auto& band : ear.bands) {
                if (!std::isfinite(band.soft_gain.value()) ||
                    !std::isfinite(band.ratio) || band.ratio < 1.0f ||
                    !std::isfinite(band.makeup_gain.value()))
                    return false;
            }
            return true;
        };

        return valid_ear(snapshot.left) && valid_ear(snapshot.right);
    }

    void reset() noexcept {
        left_splitter_.reset();
        right_splitter_.reset();
        for (auto& envelope : left_envelopes_)
            envelope.reset();
        for (auto& envelope : right_envelopes_)
            envelope.reset();
        left_smoothed_gain_.fill(1.0);
        right_smoothed_gain_.fill(1.0);
    }

    // Returns false if prepare() has not succeeded. The caller owns snapshot
    // lifetime and must not mutate it concurrently with this call.
    [[nodiscard]] bool process_sample(
        float input_left,
        float input_right,
        const ProcessingSnapshot& snapshot,
        float& output_left,
        float& output_right) noexcept {
        if (!prepared_) {
            output_left = input_left;
            output_right = input_right;
            return false;
        }

        if (!std::isfinite(input_left)) input_left = 0.0f;
        if (!std::isfinite(input_right)) input_right = 0.0f;

        const auto left_bands = left_splitter_.process_sample(input_left);
        const auto right_bands = right_splitter_.process_sample(input_right);

        const float corrected_left = process_ear(
            left_bands, left_envelopes_, left_smoothed_gain_,
            snapshot.left, snapshot.digital_knee);
        const float corrected_right = process_ear(
            right_bands, right_envelopes_, right_smoothed_gain_,
            snapshot.right, snapshot.digital_knee);

        const double output_gain = std::exp(
            static_cast<double>(snapshot.output_gain.value()) *
            0.1151292546497022842); // ln(10) / 20

        output_left = static_cast<float>(corrected_left * output_gain);
        output_right = static_cast<float>(corrected_right * output_gain);
        return true;
    }

    [[nodiscard]] double sample_rate() const noexcept {
        return sample_rate_;
    }

private:
    [[nodiscard]] float process_ear(
        const std::array<float, SixBandSplitter::kBandCount>& bands,
        std::array<RmsEnvelopeFollower, SixBandSplitter::kBandCount>& envelopes,
        std::array<double, SixBandSplitter::kBandCount>& smoothed_gains,
        const EarCorrection& correction,
        DbFS digital_knee) noexcept {
        double output = 0.0;

        for (std::size_t band = 0; band < SixBandSplitter::kBandCount; ++band) {
            const DbFS level = envelopes[band].process(bands[band]);

            DigitalWdrcParams params;
            params.knee = digital_knee;
            params.ratio = correction.bands[band].ratio;
            params.makeup_gain = correction.bands[band].makeup_gain;

            const GainDb target_db = CorrectedWdrcCurve::calculate_gain(
                level, correction.bands[band].soft_gain, params);

            const double target_linear = std::exp(
                static_cast<double>(target_db.value()) *
                0.1151292546497022842); // ln(10) / 20

            smoothed_gains[band] =
                gain_smoothing_coefficient_ * smoothed_gains[band] +
                (1.0 - gain_smoothing_coefficient_) * target_linear;

            output += static_cast<double>(bands[band]) * smoothed_gains[band];
        }

        return static_cast<float>(output);
    }

    double sample_rate_ = 0.0;
    double gain_smoothing_coefficient_ = 0.0;
    bool prepared_ = false;

    SixBandSplitter left_splitter_;
    SixBandSplitter right_splitter_;
    std::array<RmsEnvelopeFollower, SixBandSplitter::kBandCount> left_envelopes_{};
    std::array<RmsEnvelopeFollower, SixBandSplitter::kBandCount> right_envelopes_{};
    std::array<double, SixBandSplitter::kBandCount> left_smoothed_gain_{};
    std::array<double, SixBandSplitter::kBandCount> right_smoothed_gain_{};
};

} // namespace hearassist
