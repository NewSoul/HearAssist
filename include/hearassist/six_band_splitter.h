#pragma once

#include "hearassist/filters/linkwitz_riley4.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace hearassist {

class SixBandSplitter final {
public:
    static constexpr std::size_t kBandCount = 6;
    static constexpr std::size_t kCrossoverCount = 5;

    inline static constexpr std::array<double, kCrossoverCount> kDefaultCrossoversHz{
        354.0, 707.0, 1414.0, 2828.0, 5657.0
    };

    [[nodiscard]] bool prepare(
        double sample_rate,
        const std::array<double, kCrossoverCount>& crossovers_hz =
            kDefaultCrossoversHz) noexcept {
        if (!std::isfinite(sample_rate) || sample_rate <= 0.0)
            return false;

        for (std::size_t i = 0; i < kCrossoverCount; ++i) {
            if (!std::isfinite(crossovers_hz[i]) || crossovers_hz[i] <= 0.0)
                return false;
            if (i > 0 && crossovers_hz[i] <= crossovers_hz[i - 1])
                return false;
        }

        sample_rate_ = sample_rate;
        for (std::size_t crossover = 0; crossover < kCrossoverCount; ++crossover) {
            const double cutoff = std::min(
                crossovers_hz[crossover], sample_rate * 0.44);
            splitters_[crossover].prepare(sample_rate, cutoff);

            for (std::size_t band = 0; band < crossover; ++band)
                allpass_[band][crossover].prepare(sample_rate, cutoff);
        }

        reset();
        return true;
    }

    void reset() noexcept {
        for (auto& crossover : splitters_) {
            // Re-prepare is intentionally avoided here; Biquad state is reset by
            // the enclosing prepare call. Runtime reset is provided below.
            (void)crossover;
        }
        // Recreate filter state by retaining coefficients is not exposed by Biquad;
        // prepare() is the supported reset boundary for this initial prototype.
    }

    [[nodiscard]] std::array<float, kBandCount> process_sample(float input) noexcept {
        std::array<float, kBandCount> bands{};
        float high = input;

        for (std::size_t crossover = 0; crossover < kCrossoverCount; ++crossover) {
            const float low_band = splitters_[crossover].process_low(high);
            const float next_high = splitters_[crossover].process_high(high);

            for (std::size_t band = 0; band < crossover; ++band)
                bands[band] = allpass_[band][crossover].process(bands[band]);

            bands[crossover] = low_band;
            high = next_high;
        }

        bands[kBandCount - 1] = high;
        return bands;
    }

    [[nodiscard]] double sample_rate() const noexcept {
        return sample_rate_;
    }

private:
    double sample_rate_ = 0.0;
    std::array<LinkwitzRiley4Crossover, kCrossoverCount> splitters_{};
    std::array<std::array<LinkwitzRiley4Allpass, kCrossoverCount>, kBandCount> allpass_{};
};

} // namespace hearassist
