# EarFix Legacy Model Parity Notes

**Status:** model source ports CI-confirmed; processor WDRC curve added, CI pending  
**Date:** 2026-12-24

This document records the behavior intentionally preserved by the portable C++ model ports. "Parity" here means reproducing the audited EarFix model formulas and parameter defaults. It does not mean clinical validation, NAL-NL2 compliance, or equivalence of the complete JUCE plugin signal path.

## Model overview

| Property | Half-Gain | NAL Legacy | MOSL Legacy |
|---|---|---|---|
| Base gain | 0.5 × HL | 0.5 × HL | HL × frequency factor |
| Frequency shaping | None | Low/high frequency reductions | Six-region gain factor curve |
| Compression | No | Yes; HL-dependent ratio | Yes; gentle HL-dependent ratio |
| Default threshold | N/A | 50 dB SPL | 65 dB SPL |
| Default attack/release | N/A | 5 / 100 ms | 8 / 200 ms |
| Default compression ratio | 1:1 | clamp(1 + HL/40, 1.5, 3.0) | clamp(1 + HL/120, 1.0, 1.7) |
| Gain clamp | 0..40 dB | 0..40 dB | 0..40 dB |

## NAL Legacy source behavior

- Gain starts at half the audiogram threshold.
- At frequencies <=500 Hz, an adjustment is linearly mapped from -5 dB at 250 Hz to -3 dB at 500 Hz.
- 1000..2000 Hz receives no adjustment.
- At >=4000 Hz, HL >60 dB maps a reduction from -5 dB at 60 dB HL to -10 dB at 80 dB HL. This mapping is not clamped before use, matching JUCE jmap behavior.
- At >=4000 Hz and 40 < HL <=60 dB, the adjustment is -2 dB.
- Other frequencies receive no frequency adjustment.
- If the supplied input level exceeds the threshold, the static model calculation reduces gain above threshold using the HL-derived compression ratio.
- Compression ratio is clamped to 1.5..3.0.
- Fast is 5/50 ms; Slow is 10/150 ms. Constructor defaults are 5/100 ms.
- Threshold setter clamps to 30..60 dB SPL.
- Overall offset is added before final 0..40 dB clamp.

## MOSL Legacy source behavior

- Frequency factors are piecewise linearly interpolated:
  - <=250 Hz: 0.32 / 0.34 / 0.36 for bass emphasis 0 / 1 / 2.
  - 250..500 Hz: interpolate 0.32..0.38, then add 0.02 whenever bass emphasis >=1. Thus Enhanced and Strong have the same interpolated factor in this interval; this source quirk is preserved.
  - 500..1000 Hz: 0.38..0.42.
  - 1000..2000 Hz: 0.42..0.45.
  - 2000..4000 Hz: 0.45..0.48.
  - 4000..8000 Hz: 0.48..0.45.
  - >8000 Hz: 0.40.
- Brightness boost is off by default. When enabled and HL <60 dB, a 3..6 kHz shelf is added, reaching the full boost at 6 kHz and above.
- The brightness maximum is linearly mapped from 1.5 dB at 0 dB HL to 0 dB at 60 dB HL, then lower-bounded at 0 dB.
- At <=500 Hz and HL >70 dB, subtract 0.1 dB for each dB of HL above 70.
- The input-level argument is ignored by MOSL's calculateGain implementation.
- Compression ratio is clamp(1 + HL/120, 1.0, 1.7).
- Fast is 5/150 ms; Slow is 10/300 ms. Constructor defaults are 8/200 ms.
- Threshold setter clamps to 50..75 dB SPL.
- Bass emphasis defaults to 1 (Enhanced), despite a source comment describing it as neutral.
- Overall offset is added before final 0..40 dB clamp.

## Important integration distinction

The model classes expose both a static gain calculation and compression parameters. The original plugin processor also has its own multiband envelope/WDRC implementation. Its signal-level domain is dBFS, while the model thresholds are documented as dB SPL. The processor samples the uncompressed model target using a fixed +25 dBFS reference, then applies its own level-dependent curve with a fixed -40 dBFS knee. It uses model compression ratios but not model thresholds; it also uses global 5/50 or 10/150 ms envelope timing, so MOSL's 8/200, 5/150, and 10/300 ms model timing is not actually used by that processor path. This custom gain-taper curve does not constitute a calibrated SPL compressor merely because the model exposes a dB SPL threshold.

HearAssist therefore keeps:
1. Legacy model formulas and parameters for reproducible parity.
2. The processor-level legacy WDRC gain-taper curve as a separate dBFS function.
3. A separate, future corrected processing layer with explicit dBFS-to-acoustic-calibration boundaries.

No conversion between dB HL, dB SPL, and dBFS is inferred from numeric values alone. Any absolute SPL mapping requires an explicit transducer/output calibration procedure.

## Current implementation files

- `include/hearassist/models/half_gain.h`
- `include/hearassist/models/nal_legacy.h`
- `include/hearassist/models/mosl_legacy.h`
- `include/hearassist/compression_params.h`
- `include/hearassist/legacy_wdrc.h`
- `tests/test_half_gain.cpp`
- `tests/test_nal_legacy.cpp`
- `tests/test_mosl_legacy.cpp`

## Validation status

- Half-Gain and audiogram tests: CI-confirmed.
- NAL Legacy tests: CI-confirmed (run #17).
- MOSL Legacy tests: CI-confirmed (run #25).
- Legacy WDRC curve tests: CI pending (run #28 at last inspection).
- Complete audio-block multiband processing, latency, clipping, and real-time behavior: not yet implemented or validated.
