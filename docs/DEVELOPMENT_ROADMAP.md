# Development Roadmap

**Current phase:** P1 — portable DSP core  
**Status date:** 2026-12-24

## P0 — Windows audio integration feasibility

### Completed / established
- Captured product scope and constraints.
- Identified target Windows 10 19045 / Realtek ALC897 device.
- Inspected active Realtek driver identity and selected INF.
- Inspected endpoint FxProperties and COM registrations.
- Confirmed current EFX/SFX slots contain Equalizer APO registrations; Realtek MFX remains present.
- Reviewed base INF sections; no componentized APO `AddComponent` section was found in the inspected base INF.
- Reviewed Microsoft's componentized APO / Extension INF model at the mechanism level.
- Established that absence of an installed Extension-class device does not imply lack of OS support.

### Deferred
- Local VS/SDK/WDK installation and SYSVAD build.
- APO load/signal-path validation on an isolated test endpoint.
- Exact Realtek Extension INF matching and PnP relationship validation.
- Signing, installation, rollback, and target-device deployment research.

P0 remains incomplete. The driver path is deferred, not proven or rejected. No driver changes are authorized.

## P1 — portable DSP core (active)

1. Create a pure C++17 DSP core and independent deterministic test harness.
2. Port EarFix Half-Gain, NAL legacy behavior, and MOSL behavior with numerical parity tests.
3. Normalize units and make threshold/attack/release parameter propagation explicit.
4. Implement immutable parameter snapshots and real-time-safe handoff.
5. Validate frequency response, gain, compression curves, stereo independence, clipping, and transient behavior.
6. Only after legacy parity, design and validate NAL Speech v2.
7. Keep algorithm versions explicit; never silently replace legacy results.

### P1.1 initial scaffold
- CMake project and dependency-free test executable added.
- Strongly typed wrappers introduced for dB HL, dB SPL, dBFS, and gain dB.
- GitHub Actions Windows CI workflow added to build and run tests on a hosted Windows runner.
- CI result is pending; source files have not yet been locally compiled on the user's PC.

## P2 — APO integration (deferred)

- Integrate the validated DSP core into an APO.
- Validate shared-mode endpoint processing.
- Implement robust initialization, format changes, reset, and error paths.
- Add configuration handoff from controller to APO.
- Measure latency and CPU cost.
- Requires a later decision on local WDK/toolchain installation or another supported build environment.

## P3 — service and control panel

- Endpoint monitoring and recovery.
- Persistent profiles and audiogram management.
- Speech / Music / Basic modes.
- Model-specific parameters.
- Output trim measurement and one-shot recommendation.
- UI status and diagnostics.

## P4 — release hardening

- Signed package and supported installation/uninstallation.
- Upgrade/rollback and recovery validation.
- Long-duration playback and sleep/wake/device-change testing.
- Documentation, versioning, and release artifacts.
