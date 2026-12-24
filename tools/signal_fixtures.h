#pragma once

// Synthetic offline test signals. These helpers allocate memory and must not be
// called from the real-time audio processing path.

#include "wav_io.h"

#include <cmath>
#include <cstdint>
#include <limits>
#include <string>

namespace hearassist::tools {

namespace signal_detail {

inline bool valid_shape(
    std::uint32_t sample_rate,
    std::uint16_t channels,
    double duration_seconds,
    std::size_t& frames,
    std::string* error) {
    auto fail = [error](const char* message) {
        if (error != nullptr) *error = message;
        return false;
    };

    if (sample_rate == 0 || channels == 0 || channels > 8)
        return fail("invalid sample rate or channel count");
    if (!std::isfinite(duration_seconds) || duration_seconds <= 0.0)
        return fail("duration must be finite and positive");

    const double frame_count = static_cast<double>(sample_rate) * duration_seconds;
    if (frame_count < 1.0 ||
        frame_count > static_cast<double>(std::numeric_limits<std::size_t>::max() / channels))
        return fail("requested signal duration exceeds addressable size");

    frames = static_cast<std::size_t>(frame_count);
    return true;
}

inline void set_audio_shape(
    WavAudio& output,
    std::uint32_t sample_rate,
    std::uint16_t channels,
    std::size_t frames) {
    output.sample_rate = sample_rate;
    output.channels = channels;
    output.interleaved.assign(frames * channels, 0.0f);
}

} // namespace signal_detail

inline bool make_silence(
    std::uint32_t sample_rate,
    std::uint16_t channels,
    double duration_seconds,
    WavAudio& output,
    std::string* error = nullptr) {
    std::size_t frames = 0;
    if (!signal_detail::valid_shape(sample_rate, channels, duration_seconds, frames, error))
        return false;
    signal_detail::set_audio_shape(output, sample_rate, channels, frames);
    if (error != nullptr) error->clear();
    return true;
}

inline bool make_impulse(
    std::uint32_t sample_rate,
    std::uint16_t channels,
    double duration_seconds,
    float amplitude,
    WavAudio& output,
    std::string* error = nullptr) {
    if (!std::isfinite(amplitude)) {
        if (error != nullptr) *error = "amplitude must be finite";
        return false;
    }
    if (!make_silence(sample_rate, channels, duration_seconds, output, error))
        return false;
    for (std::uint16_t channel = 0; channel < channels; ++channel)
        output.interleaved[channel] = amplitude;
    return true;
}

inline bool make_sine(
    std::uint32_t sample_rate,
    std::uint16_t channels,
    double frequency_hz,
    float amplitude,
    double duration_seconds,
    WavAudio& output,
    std::string* error = nullptr) {
    if (!std::isfinite(frequency_hz) || frequency_hz <= 0.0 ||
        frequency_hz >= static_cast<double>(sample_rate) * 0.5) {
        if (error != nullptr) *error = "sine frequency must be below Nyquist";
        return false;
    }
    if (!std::isfinite(amplitude)) {
        if (error != nullptr) *error = "amplitude must be finite";
        return false;
    }

    std::size_t frames = 0;
    if (!signal_detail::valid_shape(sample_rate, channels, duration_seconds, frames, error))
        return false;

    signal_detail::set_audio_shape(output, sample_rate, channels, frames);
    constexpr double pi = 3.14159265358979323846;
    const double phase_step = 2.0 * pi * frequency_hz / sample_rate;

    for (std::size_t frame = 0; frame < frames; ++frame) {
        const float value = amplitude * static_cast<float>(std::sin(phase_step * frame));
        for (std::uint16_t channel = 0; channel < channels; ++channel)
            output.interleaved[frame * channels + channel] = value;
    }

    if (error != nullptr) error->clear();
    return true;
}

inline bool make_log_sweep(
    std::uint32_t sample_rate,
    std::uint16_t channels,
    double start_frequency_hz,
    double end_frequency_hz,
    float amplitude,
    double duration_seconds,
    WavAudio& output,
    std::string* error = nullptr) {
    const double nyquist = static_cast<double>(sample_rate) * 0.5;
    if (!std::isfinite(start_frequency_hz) || !std::isfinite(end_frequency_hz) ||
        start_frequency_hz <= 0.0 || end_frequency_hz <= 0.0 ||
        start_frequency_hz >= nyquist || end_frequency_hz >= nyquist) {
        if (error != nullptr) *error = "sweep frequencies must be positive and below Nyquist";
        return false;
    }
    if (!std::isfinite(amplitude)) {
        if (error != nullptr) *error = "amplitude must be finite";
        return false;
    }

    std::size_t frames = 0;
    if (!signal_detail::valid_shape(sample_rate, channels, duration_seconds, frames, error))
        return false;

    signal_detail::set_audio_shape(output, sample_rate, channels, frames);
    constexpr double pi = 3.14159265358979323846;
    const double duration = static_cast<double>(frames) / sample_rate;
    const double log_ratio = std::log(end_frequency_hz / start_frequency_hz);

    double phase = 0.0;
    for (std::size_t frame = 0; frame < frames; ++frame) {
        const double time = static_cast<double>(frame) / sample_rate;
        const double frequency = start_frequency_hz *
            std::exp(log_ratio * time / duration);
        const float value = amplitude * static_cast<float>(std::sin(phase));
        for (std::uint16_t channel = 0; channel < channels; ++channel)
            output.interleaved[frame * channels + channel] = value;
        phase += 2.0 * pi * frequency / sample_rate;
    }

    if (error != nullptr) error->clear();
    return true;
}

inline bool make_level_step(
    std::uint32_t sample_rate,
    std::uint16_t channels,
    float first_amplitude,
    float second_amplitude,
    double duration_seconds,
    WavAudio& output,
    std::string* error = nullptr) {
    if (!std::isfinite(first_amplitude) || !std::isfinite(second_amplitude)) {
        if (error != nullptr) *error = "step amplitudes must be finite";
        return false;
    }

    std::size_t frames = 0;
    if (!signal_detail::valid_shape(sample_rate, channels, duration_seconds, frames, error))
        return false;

    signal_detail::set_audio_shape(output, sample_rate, channels, frames);
    const std::size_t split_frame = frames / 2;
    for (std::size_t frame = 0; frame < frames; ++frame) {
        const float value = frame < split_frame ? first_amplitude : second_amplitude;
        for (std::uint16_t channel = 0; channel < channels; ++channel)
            output.interleaved[frame * channels + channel] = value;
    }

    if (error != nullptr) error->clear();
    return true;
}

} // namespace hearassist::tools
