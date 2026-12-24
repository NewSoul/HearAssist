#include "hearassist/six_band_splitter.h"

#include <array>
#include <cassert>
#include <cmath>

using hearassist::SixBandSplitter;

static float measure_reconstruction_db(double frequency_hz) {
    constexpr double sample_rate = 48000.0;
    constexpr double pi = 3.14159265358979323846;
    constexpr int warmup_samples = 48000;
    constexpr int measure_samples = 48000;

    SixBandSplitter splitter;
    assert(splitter.prepare(sample_rate));

    double input_power = 0.0;
    double output_power = 0.0;
    for (int i = 0; i < warmup_samples + measure_samples; ++i) {
        const float input = static_cast<float>(
            0.5 * std::sin(2.0 * pi * frequency_hz * i / sample_rate));
        const auto bands = splitter.process_sample(input);
        float output = 0.0f;
        for (float band : bands)
            output += band;

        if (i >= warmup_samples) {
            input_power += static_cast<double>(input) * input;
            output_power += static_cast<double>(output) * output;
        }
    }

    return static_cast<float>(10.0 * std::log10(output_power / input_power));
}

int main() {
    SixBandSplitter splitter;
    assert(!splitter.prepare(0.0));
    assert(splitter.prepare(48000.0));
    assert(splitter.sample_rate() == 48000.0);

    const std::array<double, 5> invalid_crossovers{
        354.0, 707.0, 707.0, 2828.0, 5657.0
    };
    assert(!splitter.prepare(48000.0, invalid_crossovers));

    // Reconstructed six-band output should have a flat magnitude response.
    const std::array<double, 13> frequencies{
        100.0, 250.0, 354.0, 500.0, 707.0, 1000.0, 1414.0,
        2000.0, 2828.0, 4000.0, 5657.0, 8000.0, 16000.0
    };
    for (double frequency : frequencies) {
        const float error_db = measure_reconstruction_db(frequency);
        assert(std::fabs(error_db) < 0.15f);
    }

    // Reset must reproduce the same first-sample response as a fresh instance.
    SixBandSplitter a;
    SixBandSplitter b;
    assert(a.prepare(48000.0));
    assert(b.prepare(48000.0));
    for (int i = 0; i < 100; ++i)
        (void)a.process_sample(static_cast<float>(std::sin(i * 0.1)));
    a.reset();
    const auto after_reset = a.process_sample(1.0f);
    const auto fresh = b.process_sample(1.0f);
    for (std::size_t i = 0; i < after_reset.size(); ++i)
        assert(std::fabs(after_reset[i] - fresh[i]) < 1.0e-7f);

    return 0;
}
