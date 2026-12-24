# Test Results and Evidence Ledger

**Last updated:** 2026-12-24

Evidence classes:
- **Measured:** tested on user's machine with recorded output.
- **CI-confirmed:** built/tested on specified GitHub-hosted runner.
- **Source-confirmed:** observed in source code or INF content.
- **Documented:** supported by vendor documentation, not tested here.
- **Hypothesis:** design proposal awaiting evidence.

## Environment measurements
| Item | Result | Evidence |
|---|---|---|
| Windows | Windows 10 Pro 10.0.19045, build 19045 | Measured |
| Realtek target | ALC897, hardware ID `...DEV_0897...` | Measured |
| Realtek INF | `oem85.inf`, version 6.0.9239.1 | Measured |
| Extension class enumeration | No entries returned | Measured |
| VS/WDK standard paths | Not detected at initial inspection | Measured |

## Source observations
| Item | Result | Evidence |
|---|---|---|
| Current SFX/MFX/EFX | Equalizer APO Pre-Mix / Realtek RtkAPOMFX / Equalizer APO Post-Mix | Source/configuration-confirmed |
| Base INF inspected sections | No componentized AddComponent section found | Source-confirmed |
| Half-Gain | 0.5 × hearing loss + offset, clamped 0..40 dB; no compression | Source-confirmed |
| Audiogram | Six points; EarFix interpolation is linear in frequency | Source-confirmed |
| NAL Legacy | Half-gain base, frequency shaping, thresholded level reduction, HL-derived CR, 5/50 or 10/150 ms | Source-confirmed |

## Portable DSP CI
| Run | Commit | Scope | Result |
|---|---|---|---|
| #4 | `b2528114` | Initial CMake configure/build/test | PASS |
| #12 | `350bf2ec` | Strong units, Half-Gain, audiogram interpolation tests | PASS |
| #16 | `82fd5517` | First NAL Legacy compile attempt | FAIL — `Hertz` declaration was not included in the NAL header; corrected in commit `bfaa1a1a` |

| #17 | `bfaa1a1a` | NAL Legacy implementation and tests; shared Hertz declaration included | PASS — Configure, Build, Test all succeeded |
| #22 | `4be665e2` | MOSL Legacy implementation and numeric tests (before shared compression type extraction) | FAIL — shared CompressionParams declaration missing |
| #25 | `4c01e3bc` | MOSL Legacy implementation with shared CompressionParams header | PASS — Configure, Build, Test all succeeded |
| #28 | `1f3d7e37` | Adds typed dBFS EarFix legacy WDRC gain curve and boundary tests | PASS — Configure, Build, Test all succeeded |
| #31 | `f717eff4` | Adds corrected conventional dBFS WDRC static curve and tests | PASS — Configure, Build, Test all succeeded |
| #35 | `f7b80a08` | First asymmetric power detector attempt | FAIL — steady-state sine test showed detector bias; implementation redesigned with a separate RMS integration stage |
| #37 | `1a76eb1b` | Two-stage RMS envelope detector with independent attack/release smoothing | PASS — Configure, Build, Test all succeeded |
| #39 | `10af5bbe` | Initial offline WAV PCM/float reader-writer | PASS — Configure, Build, Test all succeeded |
| #43 | `c8d359c7` | WAV reader/writer with PCM24 RIFF padding fixture correction | PASS — Configure, Build, Test all succeeded |
| #46 | `fb26a4fa` | Adds deterministic signal fixture tests | FAIL — sine test indexed interleaved stereo as mono; fixed in `73c1f8c6` |
| #47 | `73c1f8c6` | Corrected stereo fixture sample index | PASS — Configure, Build, Test all succeeded |
| #54 | `04fc6673` | Adds LR4 six-band splitter with phase-compensated reconstruction tests | PASS — Configure, Build, Test all succeeded |
| #59 | `ddb73691` | First stereo multiband processor integration test | FAIL — test assumed a single total-signal RMS level rather than per-band levels; revised test compares quiet/loud response |
| #60 | `650ce14e` | Revised multiband WDRC integration test | PASS — Configure, Build, Test all succeeded |
| #64 | `0983ac0f` | Offline WAV-to-stereo-processor integration utility and tests | PASS — Configure, Build, Test all succeeded |
| #67 | `d824a97b` | Adds end-to-end frequency response at 13 frequencies and impulse headroom test | PASS — Configure, Build, Test all succeeded |
| #70 | `ad173ab7` | Adds bounded SPSC snapshot queue and concurrent stress test | PASS — Configure, Build, Test all succeeded |
| #72 | `3e8c8ae7` | Adds snapshot validation and lock-free atomic compile-time requirement | PASS — Configure, Build, all 15 CTest tests passed |

[Open GitHub Actions](https://github.com/NewSoul/HearAssist/actions)

CI applies only to portable C++ and synthetic tests. It does not mean local compilation, Windows audio integration, APO validation, or clinical validation.

## Not yet proven
- NAL Legacy tests pass in CI.
- MOSL parity tests pass.
- Corrected compressor behavior has been validated.
- HearAssist APO compiled, loaded, or processed audio.
- SYSVAD or Realtek componentized APO deployment works on the target machine.
- Clinical safety or NAL-NL2 compliance.

## Test record template
- Date/time:
- Commit / source revision:
- OS / compiler:
- Exact command / procedure:
- Expected result:
- Actual result:
- Logs / measurements:
- Outcome: PASS / FAIL / INCONCLUSIVE
- Follow-up:
