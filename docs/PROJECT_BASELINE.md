# Project Baseline

**Status:** approved requirements baseline  
**Last consolidated:** 2026-12-23

## 1. Product definition

Build an independent, fully local Windows 10 desktop hearing-assistance application that processes ordinary shared-mode playback from the Windows default playback endpoint. Intended sources include games, video, music, browsers, and system sounds.

Product name: **HearAssist Windows 10 Desktop Edition**.

## 2. Initial supported scope

- One Windows 10 desktop configuration.
- Onboard Realtek ALC897 audio.
- Analog 3.5 mm headphone output, currently connected to the case front panel.
- Default shared-mode playback endpoint.
- Detect endpoint removal/change and recover without leaving the system silent.
- Exclusive-mode applications that bypass the shared audio engine are explicitly outside the initial guarantee.
- No promise to process unrelated physical output devices in the first release.

## 3. Product behavior

- Control panel is opened on demand; it need not remain in the notification area.
- Closing the UI must not stop audio processing.
- A background process/service owns configuration, endpoint monitoring, and recovery.
- Model switching should preserve audiogram data and global output settings.
- Model switching should avoid abrupt gain discontinuities (short crossfade/ramp).
- Provide an output trim workflow based on measured playback level, but do not make it an always-running AGC by default.

## 4. Algorithm and clinical-data requirements

- EarFix is the DSP algorithm reference.
- Preserve the original hospital audiogram values, independently for left and right ears.
- Keep Half-Gain, NAL-derived speech correction, and MOSL music correction as distinct selectable approaches.
- Keep original/legacy EarFix behavior available as an A/B reference where practical.
- Do not label a custom improved model as full NAL-NL2 unless it actually implements and validates the full prescription.
- Distinguish dB HL, dB SPL, and dBFS rigorously. Without acoustic calibration, digital levels must not be represented as absolute SPL.
- Hearing compensation is not a substitute for professional fitting or clinical advice.
- Include conservative output limiting, clipping protection, and safe defaults.

## 5. Explicit exclusions

- Mobile, macOS, Linux, multi-device synchronization.
- Cloud processing, GPT/API, AI features, telemetry dependency.
- REAPER/VST host or Equalizer APO as a final runtime dependency.
- Virtual audio cable as the preferred production architecture (it remains a fallback if endpoint APO proves infeasible).
- Automatic changes to the user's current audio driver or registry.

## 6. Acceptance principles

A feature is not considered complete merely because it compiles. It must have:
1. A reproducible test procedure.
2. Recorded environment and build identifiers.
3. Expected and observed results.
4. Failure/recovery behavior documented.
5. No regression to the user's existing audio path.