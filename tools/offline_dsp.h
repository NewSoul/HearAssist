#pragma once

// Offline integration utility only; this function is not the real-time host.

#include "hearassist/stereo_multiband_processor.h"
#include "wav_io.h"

#include <string>
#include <utility>

namespace hearassist::tools {

inline bool process_stereo_wav(
    const WavAudio& input,
    const ProcessingSnapshot& snapshot,
    WavAudio& output,
    float attack_ms = 10.0f,
    float release_ms = 100.0f,
    float gain_smoothing_ms = 10.0f,
    std::string* error = nullptr) {
    auto fail = [error](const char* message) {
        if (error != nullptr) *error = message;
        return false;
    };

    if (input.channels != 2 || input.sample_rate == 0 ||
        input.interleaved.size() % 2 != 0)
        return fail("offline processor requires valid stereo WAV input");
    if (!StereoMultibandProcessor::validate_snapshot(snapshot))
        return fail("processing snapshot contains invalid values");

    StereoMultibandProcessor processor;
    if (!processor.prepare(input.sample_rate, attack_ms, release_ms, gain_smoothing_ms))
        return fail("failed to prepare stereo multiband processor");

    WavAudio rendered;
    rendered.sample_rate = input.sample_rate;
    rendered.channels = 2;
    rendered.interleaved.resize(input.interleaved.size());

    for (std::size_t frame = 0; frame < input.frame_count(); ++frame) {
        float left = 0.0f;
        float right = 0.0f;
        if (!processor.process_sample(
                input.interleaved[frame * 2],
                input.interleaved[frame * 2 + 1],
                snapshot, left, right))
            return fail("stereo multiband processor rejected a sample");

        rendered.interleaved[frame * 2] = left;
        rendered.interleaved[frame * 2 + 1] = right;
    }

    output = std::move(rendered);
    if (error != nullptr) error->clear();
    return true;
}

} // namespace hearassist::tools
