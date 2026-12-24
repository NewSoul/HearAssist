# P1 DSP Core — Implementation Plan

**Status:** active; local Windows driver toolchain deferred  
**Updated:** 2026-12-24

## Goal

Develop and validate HearAssist's algorithm core without installing Visual Studio, Windows SDK, or WDK on the target PC. The DSP core must be portable standard C++ and independent of JUCE, Windows APIs, APO interfaces, UI, and device drivers.

## Build strategy

- Use C++17 and CMake for the portable core.
- Use GitHub Actions on a hosted Windows runner with MSVC to compile and run tests.
- Keep a local build optional. The user's PC does not need a compiler for the first implementation iterations.
- Do not add a dependency on a hosted audio service or send user audio to CI. Tests use synthetic deterministic signals and generated WAV fixtures.
- Add Windows APO/driver integration only after the DSP core has stable numerical tests. WDK installation remains deferred.

## Scope of the first increments

### P1.1 — Numerical foundation
- Introduce distinct types for dB HL, dB SPL, dBFS, and gain in dB.
- Prevent accidental implicit mixing of absolute level domains.
- Do not provide conversions between dB HL, dB SPL, and dBFS without explicit calibration data.
- Add a minimal dependency-free test executable and Windows CI.

### P1.2 — EarFix legacy parity
- Port Half-Gain, NAL-derived legacy, and MOSL formulas from the audited EarFix source.
- Preserve legacy behavior as an explicit reference version.
- Create deterministic tests for audiogram interpolation, frequency adjustments, gain limits, compression ratios, and model parameters.
- Do not silently “fix” legacy behavior in the parity implementation.

### P1.3 — Corrected processing model
- Define a consistent digital signal level domain and explicit calibration boundary.
- Make threshold, ratio, attack, and release parameters effective in the actual compressor.
- Separate model prescription from signal-level calibration.
- Validate compressor curves and time response against reference fixtures.

### P1.4 — Real-time-safe processing
- Calculate coefficients and immutable parameter snapshots off the audio thread.
- Ensure the processing path performs no blocking locks, heap allocation, file I/O, registry access, or logging.
- Validate stereo independence, parameter transitions, clipping protection, and denormal handling.

### P1.5 — WAV test harness
- Add a small PCM WAV reader/writer for test fixtures only.
- Test deterministic tones, sweeps, speech-like mixtures, music-like mixtures, silence, impulses, and level transitions.
- Compare output RMS, peak, frequency response, and compression response.
- Keep clinical safety and acoustic output calibration as separate acceptance requirements.

## Initial repository layout

```text
include/hearassist/   Public DSP types and interfaces
src/                  DSP implementation
tests/                Dependency-free deterministic tests
tools/                Offline WAV test utilities
.github/workflows/    Hosted Windows build and test
docs/                 Design decisions and evidence
```

## Non-goals in this phase

- No APO, SYSVAD, INF, driver installation, signing, or TESTSIGNING.
- No changes to the user's Realtek device, FxProperties, Equalizer APO, or current audio path.
- No claim of NAL-NL2 compliance or clinical validation.
- No automatic installation of build tools on the user's PC.

## Exit criteria

- Windows CI builds the core reproducibly.
- Numerical tests pass and are tied to a commit.
- Legacy model parity is documented before corrected model behavior is introduced.
- Unit boundaries and calibration assumptions are explicit.
