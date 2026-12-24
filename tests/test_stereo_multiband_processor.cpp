#include "hearassist/stereo_multiband_processor.h"

#include <array>
#include <cassert>
#include <cmath>

using hearassist::GainDb;
using hearassist::ProcessingSnapshot;
using hearassist::StereoMultibandProcessor;

static float db_ratio(double output_power, double input_power) {
    return static_cast<float>(10.0 * std::log10(output_power / input_power));
}

int main() {
    constexpr double sample_rate = 48000.0;
    constexpr double pi = 3.14159265358979323846;
    constexpr int warmup = 48000;
    constexpr int measured = 48000;

    StereoMultibandProcessor processor;
    float out_l = 0.0f;
    float out_r = 0.0f;
    ProcessingSnapshot snapshot;

    // Processing before prepare is rejected and passes the input through unchanged.
    assert(!processor.process_sample(0.25f, -0.25f, snapshot, out_l, out_r));
    assert(out_l == 0.25f && out_r == -0.25f);

    assert(processor.prepare(sample_rate, 10.0f, 100.0f));
    assert(processor.sample_rate() == sample_rate);
    assert(StereoMultibandProcessor::validate_snapshot(snapshot));
    auto invalid_snapshot = snapshot;
    invalid_snapshot.left.bands[0].ratio = 0.5f;
    assert(!StereoMultibandProcessor::validate_snapshot(invalid_snapshot));

    // Flat zero-gain snapshot reconstructs both channels at unity.
    double input_power = 0.0;
    double output_power = 0.0;
    for (int i = 0; i < warmup + measured; ++i) {
        const float input = static_cast<float>(
            0.1 * std::sin(2.0 * pi * 1000.0 * i / sample_rate));
        assert(processor.process_sample(input, input, snapshot, out_l, out_r));
        if (i >= warmup) {
            input_power += static_cast<double>(input) * input;
            output_power += static_cast<double>(out_l) * out_l;
            assert(std::fabs(out_l - out_r) < 1.0e-7f);
        }
    }
    assert(std::fabs(db_ratio(output_power, input_power)) < 0.15f);

    // Left and right prescriptions remain independent.
    processor.reset();
    for (auto& band : snapshot.left.bands)
        band.soft_gain = GainDb{6.0f};
    input_power = 0.0;
    double left_power = 0.0;
    double right_power = 0.0;
    for (int i = 0; i < warmup + measured; ++i) {
        const float input = static_cast<float>(
            0.05 * std::sin(2.0 * pi * 1000.0 * i / sample_rate));
        assert(processor.process_sample(input, input, snapshot, out_l, out_r));
        if (i >= warmup) {
            input_power += static_cast<double>(input) * input;
            left_power += static_cast<double>(out_l) * out_l;
            right_power += static_cast<double>(out_r) * out_r;
        }
    }
    assert(std::fabs(db_ratio(left_power, right_power) - 6.0f) < 0.15f);

    // Corrected WDRC responds to level using the digital knee and model ratio.
    processor.reset();
    snapshot.left = {};
    snapshot.right = {};
    for (auto& band : snapshot.left.bands) {
        band.soft_gain = GainDb{12.0f};
        band.ratio = 2.0f;
    }
    for (auto& band : snapshot.right.bands) {
        band.soft_gain = GainDb{12.0f};
        band.ratio = 2.0f;
    }
    snapshot.digital_knee = hearassist::DbFS{-40.0f};
    const auto measure_compressed_gain = [&](float amplitude) {
        processor.reset();
        double in_power = 0.0;
        double out_power = 0.0;
        for (int i = 0; i < warmup + measured; ++i) {
            const float input = static_cast<float>(
                amplitude * std::sin(2.0 * pi * 1000.0 * i / sample_rate));
            assert(processor.process_sample(input, input, snapshot, out_l, out_r));
            if (i >= warmup) {
                in_power += static_cast<double>(input) * input;
                out_power += static_cast<double>(out_l) * out_l;
            }
        }
        return db_ratio(out_power, in_power);
    };

    const float quiet_gain_db = measure_compressed_gain(0.01f);
    const float loud_gain_db = measure_compressed_gain(0.1f);
    assert(quiet_gain_db > 11.5f);
    assert(loud_gain_db < quiet_gain_db - 1.0f);
    assert(loud_gain_db > 0.0f);

    // Output trim is a separate final-stage gain.
    processor.reset();
    snapshot.left = {};
    snapshot.right = {};
    snapshot.output_gain = GainDb{3.0f};
    input_power = 0.0;
    output_power = 0.0;
    for (int i = 0; i < warmup + measured; ++i) {
        const float input = static_cast<float>(
            0.05 * std::sin(2.0 * pi * 1000.0 * i / sample_rate));
        assert(processor.process_sample(input, input, snapshot, out_l, out_r));
        if (i >= warmup) {
            input_power += static_cast<double>(input) * input;
            output_power += static_cast<double>(out_l) * out_l;
        }
    }
    assert(std::fabs(db_ratio(output_power, input_power) - 3.0f) < 0.15f);

    return 0;
}
