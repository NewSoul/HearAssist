# Technical Decisions and Decision Log

**Last consolidated:** 2026-12-23

| ID | Decision | Status | Rationale / boundary |
|---|---|---|---|
| D-001 | Independent Windows desktop application | Accepted | Final product must not depend on REAPER/VST host or Equalizer APO runtime. |
| D-002 | EarFix as algorithm reference | Accepted | Preserve useful NAL-derived, MOSL, Half-Gain behavior while allowing corrections and improvements. |
| D-003 | GPT/API/AI is not part of product | Accepted | User mentioned API only as a concern about web development capability, not as a desired dependency. |
| D-004 | First target is Windows 10 + Realtek ALC897 analog output | Accepted | Narrow scope improves feasibility and testability. |
| D-005 | Endpoint APO / EFX is preferred architecture | Proposed, validation pending | Best fit for shared-mode mixed endpoint audio. |
| D-006 | Componentized APO via separate Extension INF + APO INF | Research-supported, device validation pending | Base Realtek INF has no visible componentized APO section; this does not by itself preclude a separate Extension INF. |
| D-007 | Do not modify current Realtek INF/FxProperties during P0 | Accepted safety constraint | Preserve known-good audio configuration. |
| D-008 | SYSVAD virtual device used for initial APO prototype | Accepted next step | Validate APO loading and processing independently of Realtek-specific association. |
| D-009 | Pure C++ DSP core, avoid JUCE dependency in HearAssist core | Proposed | Reduce runtime/deployment complexity and isolate EarFix algorithm migration. |
| D-010 | Existing Equalizer APO + EarFix retained as comparison baseline during development | Accepted | Do not remove until HearAssist is proven. |

## Rejected / deferred options

- REAPER as final host: rejected due to visible taskbar/process and recovery/autostart limitations.
- Virtual audio cable as initial production architecture: deferred; possible fallback only.
- Editing the vendor Realtek base INF: not selected; independent Extension INF is the research route.
- Direct registry/endpoint property modifications as an early experiment: prohibited until reviewed deployment and rollback plan exists.

## Decision change policy

Any change to an accepted decision must include:
1. Evidence motivating the change.
2. Impact on product requirements, installation, latency, reliability, and maintenance.
3. Alternatives considered.
4. Explicit user approval if it changes scope, device configuration, or safety constraints.