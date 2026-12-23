# EarFix Algorithm Analysis

**Status:** source-level analysis consolidated from prior project review  
**Important:** this document records code observations, not clinical validation.

## Source project
- EarFix: https://github.com/sneakinhysteria/EarFix
- Reference project: https://github.com/liangliang205/hearing-assist-platform
- EarFix license identified: MIT (copyright BrighterRealities 2024).
- JUCE dependency/license must be reviewed separately before redistributing any derived code.

## Model behavior

### Half-Gain
- Base compensation is approximately `0.5 × hearing-loss dB`.
- No dynamic compression in the Half-Gain model.
- Preserve as a predictable baseline.

### NAL-derived model (EarFix legacy)
- `calculateGain()` uses `hearingLossDb * 0.5f` as a base.
- Frequency-dependent adjustment is applied.
- Compression ratio is derived from hearing loss and clamped to approximately 1.5–3.0.
- Gain is clamped to 0–40 dB.
- Default compression threshold is 50.0 with comments in dB SPL; processor path uses dBFS. This is a unit mismatch.
- Attack/release defaults and Fast/Slow values exist in the model, but the processor does not consistently use all model parameters.
- Source describes the model as NAL-inspired; do not call it a complete NAL-NL2 implementation.

### MOSL
- Separate music-oriented model.
- Default attack/release approximately 8 ms / 200 ms; Fast 5/150 ms; Slow 10/300 ms.
- Threshold default approximately 65.
- Compression ratio derived from hearing loss and limited to about 1.0–1.7.
- Bass-emphasis comments and implementation appear inconsistent; verify before porting.

## Processor observations
- Processor uses a common WDRC knee around -40 dBFS.
- It calculates frequency-band gains and per-band envelope behavior.
- Model threshold/attack/release settings are not consistently propagated into the actual processor.
- The model's `inputLevelDb` expectations and processor dBFS domain are inconsistent.
- Headphone EQ profile changes may race with audio-thread processing because mutable profile/filter state is accessed without a robust immutable snapshot or synchronization strategy.

## Auto Output
- Processor measures recent RMS over roughly 400 ms.
- Clicking Auto uses recent measurement to calculate a one-shot output trim.
- It is not continuous AGC.
- Preserve the conceptual one-shot trim, with clear indication of measurement window and suggested adjustment.

## Porting rules
1. Reproduce legacy numerical behavior first in tests.
2. Make units explicit in types/names and conversion boundaries.
3. Keep left/right audiograms independent.
4. Preserve original audiogram values unchanged.
5. Keep model-specific attack/release/threshold settings effective.
6. Use real-time-safe immutable parameter snapshots.
7. Validate with deterministic WAV fixtures and reference output comparisons.
8. Only then develop improved NAL Speech v2; label it accurately and document deviations.