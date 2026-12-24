#pragma once

// Offline test utility only. This code is not part of the real-time DSP path.

#include <cstdint>
#include <cstring>
#include <istream>
#include <limits>
#include <ostream>
#include <string>
#include <vector>

namespace hearassist::tools {

struct WavAudio final {
    std::uint32_t sample_rate = 0;
    std::uint16_t channels = 0;
    std::vector<float> interleaved;

    [[nodiscard]] std::size_t frame_count() const noexcept {
        return channels == 0 ? 0 : interleaved.size() / channels;
    }
};

namespace wav_detail {

inline std::uint16_t u16(const unsigned char* p) noexcept {
    return static_cast<std::uint16_t>(p[0]) |
           static_cast<std::uint16_t>(static_cast<std::uint16_t>(p[1]) << 8);
}

inline std::uint32_t u32(const unsigned char* p) noexcept {
    return static_cast<std::uint32_t>(p[0]) |
           (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16) |
           (static_cast<std::uint32_t>(p[3]) << 24);
}

inline void put_u16(std::ostream& out, std::uint16_t v) {
    const unsigned char b[2] = {
        static_cast<unsigned char>(v & 0xffu),
        static_cast<unsigned char>((v >> 8) & 0xffu)
    };
    out.write(reinterpret_cast<const char*>(b), 2);
}

inline void put_u32(std::ostream& out, std::uint32_t v) {
    const unsigned char b[4] = {
        static_cast<unsigned char>(v & 0xffu),
        static_cast<unsigned char>((v >> 8) & 0xffu),
        static_cast<unsigned char>((v >> 16) & 0xffu),
        static_cast<unsigned char>((v >> 24) & 0xffu)
    };
    out.write(reinterpret_cast<const char*>(b), 4);
}

inline bool read_exact(std::istream& in, char* dst, std::size_t count) {
    in.read(dst, static_cast<std::streamsize>(count));
    return in.gcount() == static_cast<std::streamsize>(count);
}

} // namespace wav_detail

// Reads RIFF/WAVE PCM16/24/32 or IEEE-float32 into normalized float samples.
// Chunk order is flexible; unsupported codecs/bit depths are rejected.
inline bool read_wav(
    std::istream& in,
    WavAudio& output,
    std::string* error = nullptr) {
    auto fail = [error](const char* message) {
        if (error != nullptr) *error = message;
        return false;
    };

    char riff_header[12]{};
    if (!wav_detail::read_exact(in, riff_header, sizeof(riff_header)))
        return fail("truncated RIFF header");
    if (std::memcmp(riff_header, "RIFF", 4) != 0 ||
        std::memcmp(riff_header + 8, "WAVE", 4) != 0)
        return fail("not a RIFF/WAVE file");

    bool have_format = false;
    bool have_data = false;
    std::uint16_t format_tag = 0;
    std::uint16_t channels = 0;
    std::uint16_t bits_per_sample = 0;
    std::uint16_t block_align = 0;
    std::uint32_t sample_rate = 0;
    std::vector<unsigned char> data;

    for (;;) {
        char chunk_header[8]{};
        in.read(chunk_header, sizeof(chunk_header));
        const auto got = in.gcount();
        if (got == 0)
            break;
        if (got != static_cast<std::streamsize>(sizeof(chunk_header)))
            return fail("truncated chunk header");

        const auto chunk_size = wav_detail::u32(
            reinterpret_cast<const unsigned char*>(chunk_header + 4));
        if (chunk_size > 256u * 1024u * 1024u)
            return fail("chunk exceeds 256 MiB test-utility limit");

        std::vector<unsigned char> chunk(chunk_size);
        if (chunk_size != 0 &&
            !wav_detail::read_exact(in, reinterpret_cast<char*>(chunk.data()), chunk_size))
            return fail("truncated chunk data");

        if (std::memcmp(chunk_header, "fmt ", 4) == 0) {
            if (chunk_size < 16)
                return fail("fmt chunk is shorter than 16 bytes");
            format_tag = wav_detail::u16(chunk.data());
            channels = wav_detail::u16(chunk.data() + 2);
            sample_rate = wav_detail::u32(chunk.data() + 4);
            block_align = wav_detail::u16(chunk.data() + 12);
            bits_per_sample = wav_detail::u16(chunk.data() + 14);
            have_format = true;
        } else if (std::memcmp(chunk_header, "data", 4) == 0) {
            if (have_data)
                return fail("multiple data chunks are not supported");
            data = std::move(chunk);
            have_data = true;
        }

        if ((chunk_size & 1u) != 0u) {
            char padding = 0;
            if (!wav_detail::read_exact(in, &padding, 1))
                return fail("missing RIFF chunk padding byte");
        }
    }

    if (!have_format || !have_data)
        return fail("missing fmt or data chunk");
    if (channels == 0 || channels > 8 || sample_rate == 0)
        return fail("invalid channel count or sample rate");

    const bool pcm = format_tag == 1;
    const bool ieee_float = format_tag == 3 && bits_per_sample == 32;
    if (!pcm && !ieee_float)
        return fail("unsupported WAV encoding");
    if (pcm && bits_per_sample != 16 &&
        bits_per_sample != 24 && bits_per_sample != 32)
        return fail("unsupported PCM bit depth");

    const std::uint16_t bytes_per_sample =
        static_cast<std::uint16_t>(bits_per_sample / 8);
    const std::uint16_t expected_align =
        static_cast<std::uint16_t>(channels * bytes_per_sample);
    if (block_align != expected_align || block_align == 0)
        return fail("invalid block alignment");
    if (data.size() % block_align != 0)
        return fail("data size is not a whole number of frames");

    WavAudio decoded;
    decoded.sample_rate = sample_rate;
    decoded.channels = channels;
    decoded.interleaved.reserve(data.size() / bytes_per_sample);

    for (std::size_t offset = 0; offset < data.size(); offset += bytes_per_sample) {
        const auto* p = data.data() + offset;
        float sample = 0.0f;

        if (ieee_float) {
            const std::uint32_t bits = wav_detail::u32(p);
            static_assert(sizeof(float) == sizeof(bits), "float32 WAV requires 32-bit float");
            std::memcpy(&sample, &bits, sizeof(sample));
        } else if (bits_per_sample == 16) {
            const std::uint16_t raw = wav_detail::u16(p);
            const std::int32_t signed_value =
                (raw & 0x8000u) ? static_cast<std::int32_t>(raw) - 0x10000
                                : static_cast<std::int32_t>(raw);
            sample = static_cast<float>(signed_value / 32768.0);
        } else if (bits_per_sample == 24) {
            const std::uint32_t raw =
                static_cast<std::uint32_t>(p[0]) |
                (static_cast<std::uint32_t>(p[1]) << 8) |
                (static_cast<std::uint32_t>(p[2]) << 16);
            const std::int32_t signed_value =
                (raw & 0x800000u) ? static_cast<std::int32_t>(raw) - 0x1000000
                                  : static_cast<std::int32_t>(raw);
            sample = static_cast<float>(signed_value / 8388608.0);
        } else {
            const std::uint32_t raw = wav_detail::u32(p);
            const std::int64_t signed_value =
                (raw & 0x80000000u)
                    ? static_cast<std::int64_t>(raw) - 0x100000000LL
                    : static_cast<std::int64_t>(raw);
            sample = static_cast<float>(signed_value / 2147483648.0);
        }

        decoded.interleaved.push_back(sample);
    }

    output = std::move(decoded);
    if (error != nullptr) error->clear();
    return true;
}

// Writes normalized interleaved float samples as a 32-bit IEEE-float RIFF/WAVE.
inline bool write_wav_float32(
    std::ostream& out,
    const WavAudio& audio,
    std::string* error = nullptr) {
    auto fail = [error](const char* message) {
        if (error != nullptr) *error = message;
        return false;
    };

    if (audio.sample_rate == 0 || audio.channels == 0 || audio.channels > 8)
        return fail("invalid sample rate or channel count");
    if (audio.interleaved.size() % audio.channels != 0)
        return fail("interleaved sample count is not a whole number of frames");

    const std::uint64_t data_size_64 =
        static_cast<std::uint64_t>(audio.interleaved.size()) * sizeof(float);
    if (data_size_64 > std::numeric_limits<std::uint32_t>::max() - 36u)
        return fail("WAV data exceeds RIFF size limit");

    const auto data_size = static_cast<std::uint32_t>(data_size_64);
    const auto block_align = static_cast<std::uint16_t>(audio.channels * sizeof(float));
    if (audio.sample_rate > std::numeric_limits<std::uint32_t>::max() /
                                static_cast<std::uint32_t>(block_align))
        return fail("byte rate exceeds WAV format limit");
    const auto byte_rate = audio.sample_rate * static_cast<std::uint32_t>(block_align);

    out.write("RIFF", 4);
    wav_detail::put_u32(out, 36u + data_size);
    out.write("WAVE", 4);

    out.write("fmt ", 4);
    wav_detail::put_u32(out, 16u);
    wav_detail::put_u16(out, 3u); // IEEE float
    wav_detail::put_u16(out, audio.channels);
    wav_detail::put_u32(out, audio.sample_rate);
    wav_detail::put_u32(out, byte_rate);
    wav_detail::put_u16(out, block_align);
    wav_detail::put_u16(out, 32u);

    out.write("data", 4);
    wav_detail::put_u32(out, data_size);

    for (float sample : audio.interleaved) {
        std::uint32_t bits = 0;
        std::memcpy(&bits, &sample, sizeof(bits));
        wav_detail::put_u32(out, bits);
    }

    if (!out)
        return fail("failed writing WAV stream");
    if (error != nullptr) error->clear();
    return true;
}

} // namespace hearassist::tools
