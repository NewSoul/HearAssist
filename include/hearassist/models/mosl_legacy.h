#pragma once

#include "hearassist/audiogram.h"
#include "hearassist/compression_params.h"

#include <algorithm>

namespace hearassist {

// Faithful, JUCE-independent port of EarFix MOSLModel.
// "MOSL" here names the EarFix implementation, not a validated clinical prescription.
class MoslLegacyModel final {
public:
    enum class Speed {
        Fast,
        Slow
    };

    enum class BassEmphasis : int {
        Neutral = 0,
        Enhanced = 1,
        Strong = 2
    };

    void set_overall_gain_offset(GainDb offset) noexcept {
        overall_gain_offset_ = offset;
    }

    [[nodiscard]] GainDb overall_gain_offset() const noexcept {
        return overall_gain_offset_;
    }

    void set_brightness_boost(bool enabled) noexcept {
        brightness_boost_ = enabled;
    }

    [[nodiscard]] bool brightness_boost() const noexcept {
        return brightness_boost_;
    }

    void set_compression_speed(Speed speed) noexcept {
        if (speed == Speed::Fast) {
            attack_ms_ = 5.0f;
            release_ms_ = 150.0f;
        } else {
            attack_ms_ = 10.0f;
            release_ms_ = 300.0f;
        }
    }

    void set_compression_threshold(DbSPL threshold) noexcept {
        compression_threshold_ = DbSPL{
            std::clamp(threshold.value(), 50.0f, 75.0f)
        };
    }

    [[nodiscard]] DbSPL compression_threshold() const noexcept {
        return compression_threshold_;
    }

    void set_bass_emphasis(BassEmphasis level) noexcept {
        const int raw = static_cast<int>(level);
        bass_emphasis_ = std::clamp(raw, 0, 2);
    }

    [[nodiscard]] BassEmphasis bass_emphasis() const noexcept {
        return static_cast<BassEmphasis>(bass_emphasis_);
    }

    [[nodiscard]] GainDb calculate_gain(
        Hertz frequency,
        DbHL hearing_loss,
        DbSPL /*input_level*/ = DbSPL{65.0f}) const noexcept {
        float gain = hearing_loss.value() * gain_factor(frequency);

        if (brightness_boost_ && hearing_loss.value() < 60.0f)
            gain += brightness_adjustment(frequency, hearing_loss);

        if (frequency.value() <= 500.0f && hearing_loss.value() > 70.0f) {
            const float excess_loss = hearing_loss.value() - 70.0f;
            gain -= excess_loss * 0.1f;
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
        const float ratio = 1.0f + hearing_loss.value() / 120.0f;
        return std::clamp(ratio, 1.0f, 1.7f);
    }

private:
    [[nodiscard]] float gain_factor(Hertz frequency) const noexcept {
        const float hz = frequency.value();

        if (hz <= 250.0f) {
            if (bass_emphasis_ == 1) return 0.34f;
            if (bass_emphasis_ == 2) return 0.36f;
            return 0.32f;
        }

        if (hz <= 500.0f) {
            const float t = (hz - 250.0f) / 250.0f;
            float factor = 0.32f + t * 0.06f;
            if (bass_emphasis_ >= 1)
                factor += 0.02f;
            return factor;
        }

        if (hz <= 1000.0f) {
            const float t = (hz - 500.0f) / 500.0f;
            return 0.38f + t * 0.04f;
        }

        if (hz <= 2000.0f) {
            const float t = (hz - 1000.0f) / 1000.0f;
            return 0.42f + t * 0.03f;
        }

        if (hz <= 4000.0f) {
            const float t = (hz - 2000.0f) / 2000.0f;
            return 0.45f + t * 0.03f;
        }

        if (hz <= 8000.0f) {
            const float t = (hz - 4000.0f) / 4000.0f;
            return 0.48f - t * 0.03f;
        }

        return 0.40f;
    }

    [[nodiscard]] static float brightness_adjustment(
        Hertz frequency, DbHL hearing_loss) noexcept {
        const float hz = frequency.value();
        if (hz < 3000.0f)
            return 0.0f;

        float max_boost = 1.5f +
            (hearing_loss.value() / 60.0f) * (0.0f - 1.5f);
        max_boost = std::max(0.0f, max_boost);

        if (hz < 6000.0f) {
            const float t = (hz - 3000.0f) / 3000.0f;
            return max_boost * t;
        }

        return max_boost;
    }

    GainDb overall_gain_offset_{0.0f};
    DbSPL compression_threshold_{65.0f};
    float attack_ms_ = 8.0f;
    float release_ms_ = 200.0f;
    bool brightness_boost_ = false;
    int bass_emphasis_ = 1;
};

} // namespace hearassist
