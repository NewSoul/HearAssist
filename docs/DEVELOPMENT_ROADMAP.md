# Development Roadmap

**Current phase:** P0 — feasibility and architecture validation  
**Status date:** 2026-12-23

## P0 — feasibility and architecture

### Completed / established
- Captured product scope and constraints.
- Identified target Windows 10 19045 / Realtek ALC897 device.
- Inspected active Realtek driver identity and selected INF.
- Inspected endpoint FxProperties and COM registrations.
- Confirmed current EFX/SFX slots contain Equalizer APO registrations; Realtek MFX remains present.
- Reviewed base INF sections; no componentized APO `AddComponent` section was found in the inspected base INF.
- Reviewed Microsoft's componentized APO / Extension INF model at the mechanism level.
- Established that absence of an installed Extension-class device does not imply lack of OS support.

### Pending
- Build environment setup: Visual Studio, MSVC, Windows SDK, WDK.
- Acquire and inspect compatible Microsoft SYSVAD source/sample and build instructions.
- Build a minimal componentized APO sample for x64.
- Validate APO loading and audible/measurable processing on an isolated test endpoint.
- Record APO lifecycle, format negotiation, latency, and recovery tests.
- Review exact Realtek Extension INF matching and PnP relationship.
- Establish signing and rollback plan before any target-device installation.
- Complete license audit for all source dependencies and copied sample code.

### P0 exit criteria
- Reproducible x64 build.
- APO demonstrably loaded and processing on an isolated test device.
- No Realtek/Equalizer APO configuration modified.
- Realtek association feasibility classified with evidence (proven / blocked / unresolved).
- Deployment and rollback design reviewed.

## P1 — DSP core

1. Create pure C++ DSP core and independent WAV test harness.
2. Port EarFix Half-Gain, NAL legacy behavior, and MOSL behavior with numerical parity tests.
3. Normalize units and fix threshold/attack/release parameter propagation.
4. Implement immutable parameter snapshots and lock-free/RT-safe handoff.
5. Validate frequency response, gain, compression curves, stereo independence, clipping, and transient behavior.
6. Only after legacy parity, design and validate NAL Speech v2.
7. Keep algorithm versions explicit; never silently replace legacy results.

## P2 — APO integration

- Integrate DSP core into APO.
- Validate shared-mode endpoint processing.
- Implement robust initialization, format changes, reset, and error paths.
- Add configuration handoff from controller to APO.
- Measure latency and CPU cost.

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