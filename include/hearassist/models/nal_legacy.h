#pragma once

#include "hearassist/audiogram.h"

#include <algorithm>

namespace hearassist {

struct CompressionParams final {
    DbSPL threshold{50.0f};
    float ratio = 1.0f;
    float attack_ms = 5.0f;
    float release_ms = 100.0f;
    GainDb makeup_gain{0.0f};
};

// Faithful, JUCE-independent port of EarFix NALModel.
// This is an NAL-inspired legacy model, not a claim of NAL-NL2 compliance.
class NalLegacyModel final {
public:
    enum class Speed {
        Fast,
        Slow
    };

    constexpr NalLegacyModel() noexcept = default;

    void set_overall_gain_offset(GainDb offset) noexcept {
        overall_gain_offset_ = offset;
    }

    [[nodiscard]] GainDb overall_gain_offset() const noexcept {
        return overall_gain_offset_;
    }

    void set_compression_speed(Speed speed) noexcept {
        speed_ = speed;
        if (speed == Speed::Fast) {
            attack_ms_ = 5.0f;
            release_ms_ = 50.0f;
        } else {
            attack_ms_ = 10.0f;
            release_ms_ = 150.0f;
        }
    }

    void set_compression_threshold(DbSPL threshold) noexcept {
        compression_threshold_ = DbSPL{
            std::clamp(threshold.value(), 30.0f, 60.0f)
        };
    }

    [[nodiscard]] DbSPL compression_threshold() const noexcept {
        return compression_threshold_;
    }

    [[nodiscard]] GainDb calculate_gain(
        Hertz frequency,
        DbHL hearing_loss,
        DbSPL input_level = DbSPL{65.0f}) const noexcept {
        float gain = 0.5f * hearing_loss.value();
        gain += frequency_adjustment(frequency, hearing_loss);

        if (input_level.value() > compression_threshold_.value()) {
            const float ratio = compression_ratio(hearing_loss);
            const float above_threshold =
                input_level.value() - compression_threshold_.value();
            const float compressed_above = above_threshold / ratio;
            gain -= (above_threshold - compressed_above);
        }

        gain += overall_gain_offset_.value();
        return GainDb{std::clamp(gain, 0.0f, 40.0f)};
    }

    [[nodiscard]] CompressionParams compression_params(
        Hertz /*frequency*/, DbHL hearing_loss) const noexcept {
        CompressionParams params;
        params.threshold = compression_threshold_;
        params.ratio = compression_ratio(hearing_loss);
        params.attack_ms = attack_ms_;
        params.release_ms = release_ms_;
        params.makeup_gain = GainDb{0.0f};
        return params;
    }

    [[nodiscard]] static constexpr bool has_compression() noexcept {
        return true;
    }

    [[nodiscard]] static float compression_ratio(DbHL hearing_loss) noexcept {
        const float ratio = 1.0f + hearing_loss.value() / 40.0f;
        return std::clamp(ratio, 1.5f, 3.0f);
    }

private:
    [[nodiscard]] static float frequency_adjustment(
        Hertz frequency, DbHL hearing_loss) noexcept {
        const float hz = frequency.value();
        const float hl = hearing_loss.value();

        if (hz <= 500.0f) {
            // JUCE jmap(f, 250, 500, -5, -3), deliberately unclamped.
            const float t = (hz - 250.0f) / (500.0f - 250.0f);
            return -5.0f + t * (-3.0f - (-5.0f));
        }

        if (hz >= 1000.0f && hz <= 2000.0f)
            return 0.0f;

        if (hz >= 4000.0f) {
            if (hl > 60.0f) {
                // JUCE jmap(hl, 60, 80, -5, -10), deliberately unclamped.
                const float t = (hl - 60.0f) / (80.0f - 60.0f);
                return -5.0f + t * (-10.0f - (-5.0f));
            }
            if (hl > 40.0f)
                return -2.0f;
        }

        return 0.0f;
    }

    GainDb overall_gain_offset_{0.0f};
    DbSPL compression_threshold_{50.0f};
    float attack_ms_ = 5.0f;
    float release_ms_ = 100.0f;
    Speed speed_ = Speed::Fast;
};

} // namespace hearassist
