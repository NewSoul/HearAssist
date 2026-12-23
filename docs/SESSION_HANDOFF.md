# Session Handoff — HearAssist

**Updated:** 2026-12-23  
**Current phase:** P0 — feasibility and architecture validation  
**Next task:** establish Windows C++ / SDK / WDK build environment, then build isolated SYSVAD componentized APO prototype.

## Current project state
- Product baseline and initial target device are established.
- Preferred architecture is independent local application + endpoint APO (EFX) + background controller + on-demand UI.
- EarFix is the DSP algorithm reference; production core should avoid JUCE runtime dependency where practical.
- The Realtek componentized APO deployment route is plausible from Microsoft's documented mechanism but has not been proven on this exact device.
- First executable experiment must use an isolated SYSVAD test device, not the user's Realtek endpoint.

## Last completed user action
User ran a read-only development-tool inspection on 2026-12-23:
- `vswhere.exe`: not found at standard path.
- `msbuild.exe`, `cl.exe`, `signtool.exe`, `inf2cat.exe`: not found in PATH.
- Git exists at `D:\\Git\\cmd\\git.exe`.
- Standard Windows Kits 10 Include/Lib/bin/build directories were not found.
Conclusion: Visual Studio/MSVC/SDK/WDK are not currently detected at those standard locations.

## Immediate next actions
1. Choose a compatible Visual Studio 2022 + Windows SDK + WDK combination for the Windows 10 19045 target.
2. Install only the development toolchain; do not install a driver package yet.
3. Re-run environment checks and record exact versions.
4. Obtain the matching Microsoft SYSVAD sample revision and build x64.
5. Implement a minimal APO that applies a fixed, measurable gain change (e.g. -6 dB) solely for test validation.
6. Verify both module loading and actual signal modification on an isolated test endpoint.
7. Record latency, CPU, format negotiation, lifecycle, and recovery observations.

## Safety constraints for next session
- No changes to Realtek `oem85.inf`, endpoint FxProperties, COM registration, or registry.
- Do not disable or remove Equalizer APO.
- Do not enable Test Signing or disable Secure Boot.
- Do not install SYSVAD or any test driver until a separate installation/rollback plan is reviewed.
- Do not change architecture or product scope without recording evidence and obtaining approval where required.

## Instructions for the next ChatGPT session
Start by reading:
1. `README.md`
2. `docs/PROJECT_BASELINE.md`
3. `docs/TECHNICAL_DECISIONS.md`
4. `docs/TEST_RESULTS.md`
5. This file.

Then continue from the immediate next action. Do not re-ask for information already recorded here. Distinguish measured facts from documented mechanisms and hypotheses.
