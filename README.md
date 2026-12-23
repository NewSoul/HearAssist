# HearAssist Windows 10 Desktop Edition

HearAssist is a planned, fully local Windows desktop hearing-assistance application.

**Current phase:** P0 — feasibility and architecture validation  
**Status date:** 2026-12-23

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

## Project documents
- [Project baseline](docs/PROJECT_BASELINE.md)
- [Architecture](docs/ARCHITECTURE.md)
- [Technical decisions](docs/TECHNICAL_DECISIONS.md)
- [Roadmap](docs/DEVELOPMENT_ROADMAP.md)
- [Environment](docs/ENVIRONMENT.md)
- [EarFix algorithm analysis](docs/EARFIX_ALGORITHM_ANALYSIS.md)
- [Windows APO research](docs/WINDOWS_APO_RESEARCH.md)
- [Test results and evidence ledger](docs/TEST_RESULTS.md)
- [Session handoff](docs/SESSION_HANDOFF.md)

Source directories will be added after P0 validation.