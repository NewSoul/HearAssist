# Test Results and Evidence Ledger

**Last updated:** 2026-12-24

Use the labels below consistently:
- **Measured:** directly tested on the user's machine with output recorded.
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
| EarFix model behavior | See EARFIX_ALGORITHM_ANALYSIS.md | Source-confirmed |

## Documented mechanism (not device-tested)
- Windows Extension INF can extend a base device and create software components.
- Componentized APO deployment uses a separate APO component INF.
- SYSVAD provides a Microsoft reference implementation.

## Not yet proven
- HearAssist APO compiled.
- HearAssist APO loaded into audiodg.
- Audio demonstrably passed through HearAssist APO.
- SYSVAD installation and processing test passed.
- Realtek Extension INF installed and bound.
- HearAssist EFX activated on ALC897.

## Portable DSP CI

| Commit / run | Scope | Result | Evidence |
|---|---|---|---|
| `b2528114` / run #4 | CMake configure, MSVC build, initial unit tests on GitHub-hosted Windows runner | PASS | All three workflow steps completed successfully |
| `2c63a760` / run #7 | Adds EarFix Half-Gain legacy formula and boundary tests | IN PROGRESS at last check | GitHub Actions run 51588177203 |

The hosted CI result validates the repository's portable C++ build only. It does not mean the code has been compiled on the user's PC, integrated with Windows audio, or clinically validated.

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