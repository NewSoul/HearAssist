#pragma once

#include "hearassist/filters/biquad.h"

namespace hearassist {

// Fourth-order Linkwitz-Riley crossover branch: two cascaded Butterworth
// second-order sections (Q = 1/sqrt(2)).
class LinkwitzRiley4Crossover final {
public:
    void prepare(double sample_rate, double cutoff_hz) noexcept {
        low1_.set_lowpass(sample_rate, cutoff_hz);
        low2_.set_lowpass(sample_rate, cutoff_hz);
        high1_.set_highpass(sample_rate, cutoff_hz);
        high2_.set_highpass(sample_rate, cutoff_hz);
    }

    void reset() noexcept {
        low1_.reset(); low2_.reset(); high1_.reset(); high2_.reset();
    }

    [[nodiscard]] float process_low(float input) noexcept {
        return low2_.process(low1_.process(input));
    }

    [[nodiscard]] float process_high(float input) noexcept {
        return high2_.process(high1_.process(input));
    }

private:
    Biquad low1_;
    Biquad low2_;
    Biquad high1_;
    Biquad high2_;
};

// Phase-compensation all-pass formed by summing the matching LR4 low/high
// branches. Each instance has independent state for one band/crossover pair.
class LinkwitzRiley4Allpass final {
public:
    void prepare(double sample_rate, double cutoff_hz) noexcept {
        low1_.set_lowpass(sample_rate, cutoff_hz);
        low2_.set_lowpass(sample_rate, cutoff_hz);
        high1_.set_highpass(sample_rate, cutoff_hz);
        high2_.set_highpass(sample_rate, cutoff_hz);
    }

    void reset() noexcept {
        low1_.reset(); low2_.reset(); high1_.reset(); high2_.reset();
    }

    [[nodiscard]] float process(float input) noexcept {
        const float low = low2_.process(low1_.process(input));
        const float high = high2_.process(high1_.process(input));
        return low + high;
    }

private:
    Biquad low1_;
    Biquad low2_;
    Biquad high1_;
    Biquad high2_;
};

} // namespace hearassist
