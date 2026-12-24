#pragma once

#include <cmath>

namespace hearassist {

class Biquad final {
public:
    void set_lowpass(double sample_rate, double cutoff_hz) noexcept {
        set_coefficients(sample_rate, cutoff_hz, true);
    }

    void set_highpass(double sample_rate, double cutoff_hz) noexcept {
        set_coefficients(sample_rate, cutoff_hz, false);
    }

    void reset() noexcept {
        z1_ = 0.0;
        z2_ = 0.0;
    }

    [[nodiscard]] float process(float input) noexcept {
        const double x = static_cast<double>(input);
        const double y = b0_ * x + z1_;
        z1_ = b1_ * x - a1_ * y + z2_;
        z2_ = b2_ * x - a2_ * y;
        return static_cast<float>(y);
    }

private:
    void set_coefficients(double sample_rate, double cutoff_hz, bool lowpass) noexcept {
        constexpr double kQ = 0.70710678118654752440;
        constexpr double kPi = 3.14159265358979323846;

        const double omega = 2.0 * kPi * cutoff_hz / sample_rate;
        const double cosine = std::cos(omega);
        const double sine = std::sin(omega);
        const double alpha = sine / (2.0 * kQ);
        const double a0 = 1.0 + alpha;

        if (lowpass) {
            b0_ = ((1.0 - cosine) * 0.5) / a0;
            b1_ = (1.0 - cosine) / a0;
            b2_ = ((1.0 - cosine) * 0.5) / a0;
        } else {
            b0_ = ((1.0 + cosine) * 0.5) / a0;
            b1_ = -(1.0 + cosine) / a0;
            b2_ = ((1.0 + cosine) * 0.5) / a0;
        }

        a1_ = (-2.0 * cosine) / a0;
        a2_ = (1.0 - alpha) / a0;
        reset();
    }

    double b0_ = 1.0;
    double b1_ = 0.0;
    double b2_ = 0.0;
    double a1_ = 0.0;
    double a2_ = 0.0;
    double z1_ = 0.0;
    double z2_ = 0.0;
};

} // namespace hearassist
