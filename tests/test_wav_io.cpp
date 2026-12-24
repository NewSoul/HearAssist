#include "wav_io.h"

#include <cassert>
#include <cmath>
#include <cstdint>
#include <sstream>
#include <string>
#include <vector>

using hearassist::tools::WavAudio;
using hearassist::tools::read_wav;
using hearassist::tools::write_wav_float32;

static void put16(std::ostream& out, std::uint16_t v) {
    const char b[2] = {static_cast<char>(v & 0xffu), static_cast<char>((v >> 8) & 0xffu)};
    out.write(b, 2);
}

static void put32(std::ostream& out, std::uint32_t v) {
    const char b[4] = {
        static_cast<char>(v & 0xffu), static_cast<char>((v >> 8) & 0xffu),
        static_cast<char>((v >> 16) & 0xffu), static_cast<char>((v >> 24) & 0xffu)
    };
    out.write(b, 4);
}

static std::string make_pcm_fixture(std::uint16_t bits, const std::vector<std::uint32_t>& values) {
    const std::uint32_t bytes_per_sample = bits / 8;
    const std::uint32_t data_size = static_cast<std::uint32_t>(values.size()) * bytes_per_sample;
    std::ostringstream out(std::ios::binary);
    out.write("RIFF", 4); put32(out, 36u + data_size + (data_size & 1u)); out.write("WAVE", 4);
    out.write("fmt ", 4); put32(out, 16);
    put16(out, 1); put16(out, 1); put32(out, 48000);
    put32(out, 48000u * bytes_per_sample);
    put16(out, static_cast<std::uint16_t>(bytes_per_sample));
    put16(out, bits);
    out.write("data", 4); put32(out, data_size);
    for (std::uint32_t value : values) {
        for (std::uint32_t byte = 0; byte < bytes_per_sample; ++byte)
            out.put(static_cast<char>((value >> (byte * 8)) & 0xffu));
    }
    if ((data_size & 1u) != 0u)
        out.put('\\0'); // RIFF chunks are word-aligned.
    return out.str();
}

int main() {
    // Float32 stereo round-trip.
    WavAudio source;
    source.sample_rate = 48000;
    source.channels = 2;
    source.interleaved = {-1.0f, 1.0f, -0.5f, 0.5f, 0.0f, 0.125f};

    std::ostringstream output(std::ios::binary);
    std::string error;
    assert(write_wav_float32(output, source, &error));
    assert(error.empty());

    std::istringstream input(output.str(), std::ios::binary);
    WavAudio decoded;
    assert(read_wav(input, decoded, &error));
    assert(error.empty());
    assert(decoded.sample_rate == 48000);
    assert(decoded.channels == 2);
    assert(decoded.frame_count() == 3);
    assert(decoded.interleaved.size() == source.interleaved.size());
    for (std::size_t i = 0; i < source.interleaved.size(); ++i)
        assert(std::fabs(decoded.interleaved[i] - source.interleaved[i]) < 1.0e-7f);

    // PCM16 decoding including signed minimum and maximum.
    std::istringstream pcm16(make_pcm_fixture(16, {0x8000u, 0u, 0x7fffu}), std::ios::binary);
    WavAudio pcm;
    assert(read_wav(pcm16, pcm, &error));
    assert(pcm.sample_rate == 48000);
    assert(pcm.channels == 1);
    assert(pcm.frame_count() == 3);
    assert(pcm.interleaved[0] == -1.0f);
    assert(pcm.interleaved[1] == 0.0f);
    assert(std::fabs(pcm.interleaved[2] - (32767.0f / 32768.0f)) < 1.0e-7f);

    // PCM24 decoding and sign extension.
    std::istringstream pcm24(make_pcm_fixture(24, {0x800000u, 0u, 0x7fffffu}), std::ios::binary);
    WavAudio pcm24_audio;
    assert(read_wav(pcm24, pcm24_audio, &error));
    assert(pcm24_audio.interleaved[0] == -1.0f);
    assert(pcm24_audio.interleaved[1] == 0.0f);
    assert(std::fabs(pcm24_audio.interleaved[2] - (8388607.0f / 8388608.0f)) < 1.0e-7f);

    // PCM32 decoding and signed range.
    std::istringstream pcm32(make_pcm_fixture(32, {0x80000000u, 0u, 0x7fffffffu}), std::ios::binary);
    WavAudio pcm32_audio;
    assert(read_wav(pcm32, pcm32_audio, &error));
    assert(pcm32_audio.interleaved[0] == -1.0f);
    assert(pcm32_audio.interleaved[1] == 0.0f);
    assert(pcm32_audio.interleaved[2] > 0.999999f);

    // Reject malformed and truncated streams.
    std::istringstream invalid("not a wave", std::ios::binary);
    assert(!read_wav(invalid, decoded, &error));
    assert(!error.empty());

    std::istringstream truncated("RIFF", std::ios::binary);
    assert(!read_wav(truncated, decoded, &error));

    // Reject invalid writer input.
    WavAudio invalid_audio;
    invalid_audio.sample_rate = 48000;
    invalid_audio.channels = 2;
    invalid_audio.interleaved = {0.0f};
    std::ostringstream invalid_output(std::ios::binary);
    assert(!write_wav_float32(invalid_output, invalid_audio, &error));

    return 0;
}
