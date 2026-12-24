#include "offline_dsp.h"
#include "signal_fixtures.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <string>
#include <sstream>
#include <vector>

using namespace hearassist;
using namespace hearassist::tools;

static double rms(const std::vector<float>& samples) {
    double sum = 0.0;
    for (float sample : samples)
        sum += static_cast<double>(sample) * sample;
    return std::sqrt(sum / static_cast<double>(samples.size()));
}

int main() {
    WavAudio input;
    WavAudio output;
    std::string error;

    assert(make_sine(48000, 2, 1000.0, 0.1f, 0.5, input, &error));

    ProcessingSnapshot snapshot;
    for (auto& band : snapshot.left.bands)
        band.soft_gain = GainDb{6.0f};
    for (auto& band : snapshot.right.bands)
        band.soft_gain = GainDb{6.0f};

    assert(process_stereo_wav(input, snapshot, output, 10.0f, 100.0f, 10.0f, &error));
    assert(error.empty());
    assert(output.sample_rate == input.sample_rate);
    assert(output.channels == 2);
    assert(output.frame_count() == input.frame_count());

    std::vector<float> input_left;
    std::vector<float> output_left;
    input_left.reserve(input.frame_count());
    output_left.reserve(output.frame_count());
    float output_peak = 0.0f;
    for (std::size_t frame = 0; frame < input.frame_count(); ++frame) {
        input_left.push_back(input.interleaved[frame * 2]);
        output_left.push_back(output.interleaved[frame * 2]);
        output_peak = std::max(output_peak, std::fabs(output.interleaved[frame * 2]));
        assert(std::fabs(output.interleaved[frame * 2] -
                         output.interleaved[frame * 2 + 1]) < 1.0e-6f);
    }

    const double measured_gain_db = 20.0 * std::log10(rms(output_left) / rms(input_left));
    assert(std::fabs(measured_gain_db - 6.0) < 0.15);
    assert(output_peak < 1.0f);

    // Offline float WAV export/import preserves the rendered signal.
    std::ostringstream stream(std::ios::binary);
    assert(write_wav_float32(stream, output, &error));
    std::istringstream readback(stream.str(), std::ios::binary);
    WavAudio roundtrip;
    assert(read_wav(readback, roundtrip, &error));
    assert(roundtrip.interleaved.size() == output.interleaved.size());
    for (std::size_t i = 0; i < output.interleaved.size(); ++i)
        assert(std::fabs(roundtrip.interleaved[i] - output.interleaved[i]) < 1.0e-7f);

    // Mono input is rejected rather than silently duplicating or dropping channels.
    WavAudio mono;
    assert(make_sine(48000, 1, 1000.0, 0.1f, 0.1, mono, &error));
    assert(!process_stereo_wav(mono, snapshot, output, 10.0f, 100.0f, 10.0f, &error));
    assert(!error.empty());

    return 0;
}
