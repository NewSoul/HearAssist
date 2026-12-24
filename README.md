# HearAssist Windows 10 Desktop Edition

HearAssist is a planned, fully local Windows desktop hearing-assistance application.

**Current phase:** P1 — portable DSP core  
**Status date:** 2026-12-24

## Product constraints
- Local processing only; no GPT, cloud API, telemetry dependency, or AI service.
- Independent application; no REAPER/VST host or Equalizer APO runtime dependency in the final product.
- EarFix is the DSP reference and migration baseline, not a requirement to copy every implementation detail.
- Preserve original hospital audiogram values; never silently rewrite clinical input.
- Prioritize sound quality, latency, stability, and hearing safety.
- Keep the current Equalizer APO + EarFix setup as a known-good comparison path during development.
- Do not alter the user's Realtek driver, endpoint FxProperties, Equalizer APO configuration, Test Signing, or Secure Boot without a separately reviewed plan and explicit approval.

## Initial target
- Windows 10 Pro 22H2, build 19045.
- Realtek ALC897 onboard audio; front-panel 3.5 mm headphone output.
- Hardware ID: `HDAUDIO\\FUNC_01&VEN_10EC&DEV_0897&SUBSYS_10EC0897&REV_1004`.
- Active endpoint: Speakers (Realtek High Definition Audio).
- Endpoint GUID: `{EC675CF8-EAFB-4332-813C-8C882DB53595}`.
- Driver INF `oem85.inf`, Realtek 6.0.9239.1.

## Development strategy
- Build the portable DSP core in standard C++17, independent of JUCE and Windows driver APIs.
- Use GitHub Actions hosted Windows runners for the first MSVC build/test cycle; no local VS/WDK installation is required for this phase.
- Defer SYSVAD/APO and local WDK setup until the DSP core is validated.

## Project documents
- [Project baseline](docs/PROJECT_BASELINE.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Technical decisions](docs/TECHNICAL_DECISIONS.md)
- [Roadmap](docs/DEVELOPMENT_ROADMAP.md)
- [P1 DSP core plan](docs/P1_DSP_CORE_PLAN.md)
- [EarFix legacy model parity](docs/LEGACY_MODEL_PARITY.md)
- [Corrected WDRC design](docs/CORRECTED_WDRC_DESIGN.md)
- [Real-time processing contract](docs/REALTIME_PROCESSING_CONTRACT.md)
- [Environment](docs/ENVIRONMENT.md)
- [EarFix algorithm analysis](docs/EARFIX_ALGORITHM_ANALYSIS.md)
- [Windows APO research](docs/WINDOWS_APO_RESEARCH.md)
- [Test results and evidence ledger](docs/TEST_RESULTS.md)
- [Session handoff](docs/SESSION_HANDOFF.md)

Initial portable build scaffold is under `include/hearassist/`, `tests/`, `tools/`, and `.github/workflows/`. The DSP core includes an LR4 six-band splitter and a stereo multiband processing prototype. The WAV utilities, synthetic signal fixtures, and WAV-to-processor integration harness are offline test tools, not part of the real-time audio path.
