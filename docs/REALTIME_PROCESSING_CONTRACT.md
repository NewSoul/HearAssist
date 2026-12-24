# Real-Time Processing Contract and Future APO Adapter Boundary

**Status:** portable prototype contract; no Windows APO adapter exists yet  
**Date:** 2026-12-24

## Current processing path

```text
Stereo float input
  -> independent left/right LR4 six-band splitters
  -> per-ear, per-band RMS detectors
  -> per-band corrected dBFS WDRC curve
  -> per-band gain smoothing
  -> sum six bands per ear
  -> independent final output trim
  -> stereo float output
```

The six crossover frequencies are 354, 707, 1414, 2828, and 5657 Hz. Each crossover is LR4 (two cascaded Butterworth second-order sections). Previously extracted lower bands are phase-compensated through matching LR4 all-pass sections. End-to-end magnitude reconstruction is tested at 13 frequencies.

## Thread ownership

### Control/configuration thread
- Owns audiogram editing, model selection, parameter calculation, validation, and persistence.
- Builds a complete `ProcessingSnapshot`; never mutates a snapshot after publication.
- Publishes through `ProcessingSnapshotQueue`.
- Is the sole producer of the SPSC queue.
- If the queue is full, publication returns false; retry/coalesce on the control side. Do not block the audio thread.

### Audio processing thread
- Is the sole consumer of the SPSC queue.
- At a safe processing boundary, consumes the newest available snapshot and copies it into audio-thread-owned active state.
- Does not access UI objects, files, registry, network, logging, or device enumeration.
- Does not acquire mutexes or allocate memory.
- Must not call `prepare()`, construct processors, or reconfigure filter coefficients during sample processing.
- Uses only preallocated filters, detector state, arrays, and scalar values.

### Device/service thread
- Owns endpoint discovery, device-change notifications, persistence, diagnostics, and recovery.
- Communicates with the audio processor through validated snapshots and lifecycle/configuration boundaries.
- Never calls into the real-time path while holding a service/UI lock.

## Snapshot queue contract

- Single producer, single consumer only.
- Four storage slots, three usable queue entries.
- Atomic head/tail indices; compile-time requirement that `std::atomic<std::size_t>` is always lock-free on the target.
- Producer validates all numeric snapshot values before publication.
- Consumer drains pending entries and keeps the newest complete snapshot.
- No pointers into mutable UI or configuration storage are published.
- The queue is not a general multi-producer/multi-consumer queue.

## Real-time review findings

The current portable sample processor performs no explicit heap allocation, mutex acquisition, file I/O, registry access, or logging in `process_sample()`.

However, it is not yet performance-qualified:
- Per band it computes an RMS estimate, logarithm, corrected gain, exponential dB-to-linear conversion, and gain smoothing.
- Across stereo this currently means repeated square-root/log/exp operations per sample.
- The six-band phase-compensated splitter performs multiple biquad operations per sample.
- CPU cost, worst-case execution time, and glitch margin have not been measured on the target PC.

Do not optimize based on GitHub-hosted CI timing. Benchmark on representative Windows x64 hardware before selecting lookup tables or approximations, and verify numerical error against the reference tests.

## Safety and output constraints

- The corrected WDRC knee is explicitly dBFS. EarFix model thresholds documented in dB SPL are not silently converted or used as dBFS.
- No acoustic SPL calibration exists yet for the actual DAC/amplifier/headphone path.
- The current processor does not include a final peak limiter. Output can exceed full scale for sufficiently large gain/input combinations; do not claim clipping protection.
- Output trim is a separate final gain and does not replace a limiter.
- Hospital audiogram values remain dB HL inputs and must be preserved unchanged.
- None of these algorithms is clinically validated or a substitute for professional hearing-aid fitting.

## Future APO adapter responsibilities

When Windows driver integration resumes, the adapter should:
1. Negotiate and validate the supported audio formats and channel layouts.
2. Convert incoming formats to the portable core's supported float format, if required.
3. Call `prepare()` and allocate/configure all DSP state outside the real-time processing callback.
4. Drain the snapshot queue at a safe block boundary.
5. Process each frame without blocking or allocation.
6. Handle reset, format changes, stream lock/unlock, endpoint removal, and reinitialization without leaving stale state.
7. Report errors through non-real-time diagnostics, never from the audio callback.
8. Keep peak protection and acoustic calibration as explicit, separately tested components.

No SYSVAD package, APO driver, INF, or Realtek device configuration has been installed or changed. P0 Windows integration remains deferred.
