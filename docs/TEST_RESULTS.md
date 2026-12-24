# Test Results and Evidence Ledger

**Last updated:** 2026-12-24

Use the labels below consistently:
- **Measured:** directly tested on the user's machine with output recorded.
- **CI-confirmed:** built and tested on the specified GitHub-hosted runner.
- **Source-confirmed:** observed in source code or INF content.
- **Documented:** supported by vendor documentation, not yet tested on this machine.
- **Hypothesis:** design proposal awaiting evidence.

## Confirmed environment measurements
| Item | Result | Evidence class |
|---|---|---|
| Windows | Windows 10 Pro 10.0.19045, build 19045 | Measured |
| Realtek target | ALC897, hardware ID `...DEV_0897...` | Measured |
| Realtek INF | `oem85.inf`, version 6.0.9239.1 | Measured |
| Extension class enumeration | No entries returned | Measured |
| VS/WDK standard paths | Not detected | Measured |

## Source/configuration observations
| Item | Result | Evidence class |
|---|---|---|
| Current SFX | Equalizer APO Pre-Mix CLSID | Source/configuration-confirmed |
| Current MFX | Realtek RtkAPOMFX CLSID | Source/configuration-confirmed |
| Current EFX | Equalizer APO Post-Mix CLSID | Source/configuration-confirmed |
| Base INF inspected sections | No componentized AddComponent section found | Source-confirmed |
| EarFix Half-Gain formula | 0.5 × hearing loss + overall offset, clamped 0–40 dB; no compression | Source-confirmed |
| EarFix audiogram | Six points at 250, 500, 1000, 2000, 4000, 8000 Hz; linear-in-Hz interpolation | Source-confirmed |

## Portable DSP CI
| Commit / run | Scope | Result | Evidence |
|---|---|---|---|
| `b2528114` / run #4 | Initial CMake configure, MSVC build, and unit test on hosted Windows runner | PASS | Configure, Build, Test all succeeded |
| `350bf2ec` / run #12 | Separate unit/model/audiogram test executables; runtime assertions enabled in Release | PENDING at last check | [GitHub Actions run #12](https://github.com/NewSoul/HearAssist/actions/runs/51588375063) |

The CI result applies only to the portable DSP source and synthetic tests. It is not a local build on the user's PC, Windows audio integration, APO validation, or clinical validation.

## Documented mechanism (not device-tested)
- Windows Extension INF can extend a base device and create software components.
- Componentized APO deployment uses a separate APO component INF.
- SYSVAD provides a Microsoft reference implementation.

## Not yet proven
- NAL legacy and MOSL parity tests pass.
- HearAssist APO compiled or loaded into audiodg.
- Audio demonstrably passed through HearAssist APO.
- SYSVAD installation and processing test passed.
- Realtek Extension INF installed and bound.
- HearAssist EFX activated on ALC897.

## Test record template
For every test, record:
- Date/time:
- Commit / source revision:
- OS build:
- SDK / WDK / VS versions:
- Device and endpoint:
- Exact command / procedure:
- Expected result:
- Actual result:
- Logs / screenshots / measurements:
- Outcome: PASS / FAIL / INCONCLUSIVE
- Follow-up:
