#include "offline_dsp.h"
#include "signal_fixtures.h"

#include <array>
#include <cassert>
#include <cmath>
#include <string>

using namespace hearassist;
using namespace hearassist::tools;

static double rms_after(const WavAudio& audio, std::size_t first_frame) {
    double sum = 0.0;
    std::size_t count = 0;
    for (std::size_t frame = first_frame; frame < audio.frame_count(); ++frame) {
        const double sample = audio.interleaved[frame * audio.channels];
        sum += sample * sample;
        ++count;
    }
    return std::sqrt(sum / static_cast<double>(count));
}

int main() {
    constexpr std::array<double, 13> frequencies{
        100.0, 250.0, 354.0, 500.0, 707.0, 1000.0, 1414.0,
        2000.0, 2828.0, 4000.0, 5657.0, 8000.0, 16000.0
    };

    ProcessingSnapshot unity;
    for (double frequency : frequencies) {
        WavAudio input;
        WavAudio output;
        std::string error;
        assert(make_sine(48000, 2, frequency, 0.1f, 0.25, input, &error));
        assert(process_stereo_wav(input, unity, output, 10.0f, 100.0f, 10.0f, &error));

        const double input_rms = rms_after(input, 2400);
        const double output_rms = rms_after(output, 2400);
        const double gain_db = 20.0 * std::log10(output_rms / input_rms);
        assert(std::fabs(gain_db) < 0.15);

        for (std::size_t frame = 0; frame < output.frame_count(); ++frame) {
            assert(std::isfinite(output.interleaved[frame * 2]));
            assert(std::isfinite(output.interleaved[frame * 2 + 1]));
        }
    }

    // Impulse response remains finite and below full scale with moderate gain.
    WavAudio impulse;
    WavAudio rendered;
    std::string error;
    assert(make_impulse(48000, 2, 0.1, 0.1f, impulse, &error));
    ProcessingSnapshot boosted;
    for (auto& band : boosted.left.bands)
        band.soft_gain = GainDb{6.0f};
    for (auto& band : boosted.right.bands)
        band.soft_gain = GainDb{6.0f};
    assert(process_stereo_wav(impulse, boosted, rendered, 10.0f, 100.0f, 10.0f, &error));

    float peak = 0.0f;
    for (float sample : rendered.interleaved) {
        assert(std::isfinite(sample));
        peak = std::max(peak, std::fabs(sample));
    }
    assert(peak < 1.0f);

    return 0;
}
