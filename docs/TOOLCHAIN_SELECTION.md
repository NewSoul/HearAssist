# Toolchain Selection — Deferred SYSVAD / APO P0

**Decision status:** documented recommendation; installation deferred by user  
**Recorded:** 2026-12-24  
**Target OS:** Windows 10 Pro 22H2, build 19045, x64

This document preserves the toolchain research for a future Windows APO/SYSVAD phase. It is not an active installation task.

## Recommended toolchain if P0 driver work resumes

- Visual Studio 2022 Community (x64 host)
- Desktop development with C++
- Windows SDK 10.0.26100.x
- Windows Driver Kit 10.0.26100.6584
- Matching SDK/WDK build number: 26100
- MSVC v142 (VS 2019) x64/x86 build tools as required by current SYSVAD sample
- ATL v142 x64/x86
- Corresponding Spectre-mitigated v142 libraries/components where offered by the Visual Studio Installer
- Git (already present on the user's machine)

The WDK Microsoft lists for Visual Studio 2022 is 10.0.26100.6584. The SDK and WDK build numbers must match. The current Microsoft SYSVAD sample lists MSVC v142 and ATL v142 components; these can be added side-by-side to Visual Studio 2022.

## Official references
- Supported WDK versions: https://learn.microsoft.com/windows-hardware/drivers/other-wdk-downloads
- WDK download and SDK/WDK kit versioning: https://learn.microsoft.com/windows-hardware/drivers/download-the-wdk
- SYSVAD sample and build requirements: https://github.com/microsoft/Windows-driver-samples/tree/main/audio/sysvad
- Windows SDK archive: https://learn.microsoft.com/windows/apps/windows-sdk/downloads-archive

## Safety and scope
- Do not install this toolchain for current P1 DSP work.
- If driver work resumes, re-evaluate current Microsoft requirements before installing; versions may change.
- Do not enable TESTSIGNING or disable Secure Boot as part of toolchain setup.
- Do not install SYSVAD or any driver package without a separately reviewed installation and rollback plan.
- Do not modify Realtek INF, endpoint FxProperties, COM registrations, or Equalizer APO configuration.
- Do not deploy to the user's Realtek endpoint until compatibility and recovery are demonstrated.
