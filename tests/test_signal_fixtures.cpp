#include "signal_fixtures.h"

#include <cassert>
#include <cmath>
#include <string>

using namespace hearassist::tools;

int main() {
    WavAudio audio;
    std::string error;

    assert(make_silence(48000, 2, 0.1, audio, &error));
    assert(audio.sample_rate == 48000 && audio.channels == 2);
    assert(audio.frame_count() == 4800);
    for (float sample : audio.interleaved)
        assert(sample == 0.0f);

    assert(make_impulse(48000, 2, 0.1, 0.75f, audio, &error));
    assert(audio.interleaved[0] == 0.75f);
    assert(audio.interleaved[1] == 0.75f);
    assert(audio.interleaved[2] == 0.0f);

    assert(make_sine(48000, 2, 1000.0, 0.5f, 0.1, audio, &error));
    assert(audio.frame_count() == 4800);
    assert(audio.interleaved[0] == 0.0f);
    assert(std::fabs(audio.interleaved[24] - 0.5f) < 1.0e-5f);
    assert(audio.interleaved[100] == audio.interleaved[101]);

    assert(make_log_sweep(48000, 1, 20.0, 20000.0, 0.5f, 1.0, audio, &error));
    assert(audio.frame_count() == 48000);
    assert(std::fabs(audio.interleaved[1000]) <= 0.5f);

    assert(make_level_step(48000, 2, 0.1f, 0.8f, 0.1, audio, &error));
    assert(audio.interleaved[0] == 0.1f);
    assert(audio.interleaved[(audio.frame_count() / 2 - 1) * 2] == 0.1f);
    assert(audio.interleaved[(audio.frame_count() / 2) * 2] == 0.8f);

    // Reject invalid frequency and non-positive duration.
    assert(!make_sine(48000, 1, 24000.0, 0.5f, 1.0, audio, &error));
    assert(!make_silence(48000, 1, 0.0, audio, &error));
    assert(!error.empty());

    return 0;
}
