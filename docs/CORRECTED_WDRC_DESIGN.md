# Corrected WDRC Design — Version 1

**Status:** design decision for the next implementation increment  
**Date:** 2026-12-24

## Why a separate implementation is required

EarFix has two distinct level domains in its source:
- Model-level threshold parameters are documented in dB SPL.
- The plugin processor detects digital band level in dBFS and applies a fixed -40 dBFS knee.

The model thresholds (NAL 50 dB SPL / MOSL 65 dB SPL) are not used by the processor's WDRC curve. The processor uses the model's compression ratio, but its envelope attack/release are selected globally and do not consistently use the model's timing parameters.

HearAssist preserves that behavior in `EarFixLegacyWdrcCurve`. The corrected path must not silently reinterpret dB SPL values as dBFS.

## Corrected static transfer function

Let:
- (L) = measured band level in dBFS.
- (K) = configured digital knee in dBFS.
- (R) = compression ratio, with (R ge 1).
- (G_s) = prescribed gain for soft input in dB.
- (G_m) = optional makeup gain in dB.

For (L le K):

[
G(L) = G_s + G_m
]

For (L > K):

[
G(L) = G_s + G_m - (L-K)left(1-rac{1}{R}ight)
]

This is the standard static WDRC slope relationship: above the knee, output level changes at (1/R) dB per 1 dB input change. It differs intentionally from EarFix's legacy linear taper, which scales the dB gain itself toward (G_s/R).

No implicit conversion from dB SPL or dB HL is permitted. The digital knee is a dBFS configuration value. An acoustic SPL interpretation requires a separately measured output calibration for the actual DAC, amplifier, headphone, fit, and listening path.

## Parameter ownership

- Model prescription supplies soft gain and a model-derived ratio.
- Digital processing configuration supplies the dBFS knee.
- Attack/release parameters configure the digital envelope detector.
- Makeup gain is an independent digital-domain adjustment.
- Output trim remains separate from the per-band prescription and compressor.

Legacy model thresholds in dB SPL remain visible as source-parity metadata; they are not consumed by this uncalibrated digital compressor.

## Real-time implementation requirements

When the curve is integrated into the streaming DSP:
- Precompute attack/release coefficients when sample rate or parameters change.
- Use an RMS/power envelope detector for level estimation; keep a separate peak limiter for transient protection.
- Do not allocate, lock, log, access files, or access the registry on the audio thread.
- Maintain independent detector state for each band and ear.
- Smooth gain changes and crossfade parameter snapshots.
- Handle silence, denormals, NaN/Inf input, sample-rate changes, and block-size changes.
- Test output peak and true-peak behavior separately from the WDRC curve.

## Acceptance tests

- Exact knee continuity.
- Correct output slope above knee for ratios 1, 1.5, 2, and 3.
- Ratio 1 is transparent to dynamics.
- Makeup gain is additive and independent.
- Positive and negative prescribed gains are supported.
- No dB SPL / dBFS implicit conversion is possible.
- Numerical tests pass before adding the streaming envelope follower.
