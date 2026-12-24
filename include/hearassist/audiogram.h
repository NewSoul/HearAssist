#pragma once

#include "hearassist/units.h"

#include <array>

namespace hearassist {

struct Hertz final {
    explicit constexpr Hertz(float value) noexcept : value_(value) {}
    [[nodiscard]] constexpr float value() const noexcept { return value_; }

private:
    float value_;
};

// EarFix uses six audiogram points and linear interpolation in frequency.
inline constexpr std::array<float, 6> kAudiogramFrequenciesHz{
    250.0f, 500.0f, 1000.0f, 2000.0f, 4000.0f, 8000.0f
};

struct EarAudiogram final {
    std::array<DbHL, kAudiogramFrequenciesHz.size()> thresholds{};
};

struct BinauralAudiogram final {
    EarAudiogram left;
    EarAudiogram right;
};

[[nodiscard]] inline DbHL interpolate_hearing_loss(
    const EarAudiogram& audiogram, Hertz frequency) noexcept {
    const float hz = frequency.value();

    if (hz <= kAudiogramFrequenciesHz.front()) {
        return audiogram.thresholds.front();
    }

    if (hz >= kAudiogramFrequenciesHz.back()) {
        return audiogram.thresholds.back();
    }

    for (std::size_t i = 0; i + 1 < kAudiogramFrequenciesHz.size(); ++i) {
        const float lower_hz = kAudiogramFrequenciesHz[i];
        const float upper_hz = kAudiogramFrequenciesHz[i + 1];

        if (hz >= lower_hz && hz <= upper_hz) {
            const float t = (hz - lower_hz) / (upper_hz - lower_hz);
            const float lower_loss = audiogram.thresholds[i].value();
            const float upper_loss = audiogram.thresholds[i + 1].value();
            return DbHL{lower_loss + t * (upper_loss - lower_loss)};
        }
    }

    return DbHL{0.0f};
}

} // namespace hearassist
