# Toolchain Selection — Windows 10 19045 / SYSVAD P0

**Decision status:** Recommended, pending installation and local verification  
**Recorded:** 2026-12-24  
**Target OS:** Windows 10 Pro 22H2, build 19045, x64

## Recommended toolchain

- Visual Studio 2022 Community (x64 host)
- Desktop development with C++
- Windows SDK 10.0.26100.x
- Windows Driver Kit 10.0.26100.6584
- Matching SDK/WDK build number: 26100
- MSVC v142 (VS 2019) x64/x86 build tools as required by current SYSVAD sample
- ATL v142 x64/x86
- Corresponding Spectre-mitigated v142 libraries/components where offered by the Visual Studio Installer
- Git (already present on the user's machine)

The WDK Microsoft currently lists for Visual Studio 2022 is 10.0.26100.6584. Microsoft says the latest WDK can build drivers for Windows 10 and later supported client/server versions. The SDK and WDK build numbers must match; QFE values do not generally need to match.

The current Microsoft Windows-driver-samples/audio/sysvad README specifically lists MSVC v142 and ATL v142 components. These are optional side-by-side toolsets that can be added to Visual Studio 2022; this requirement does not by itself require installing Visual Studio 2019.

## Official references

- Supported WDK versions: https://learn.microsoft.com/windows-hardware/drivers/other-wdk-downloads
- WDK download and SDK/WDK kit versioning: https://learn.microsoft.com/windows-hardware/drivers/download-the-wdk
- SYSVAD sample and build requirements: https://github.com/microsoft/Windows-driver-samples/tree/main/audio/sysvad
- Windows SDK archive: https://learn.microsoft.com/windows/apps/windows-sdk/downloads-archive

## Install scope

In Visual Studio Installer:
1. Install Visual Studio 2022 Community.
2. Select workload: Desktop development with C++.
3. In Individual components, select MSVC v142 x64/x86 build tools and ATL v142 x64/x86. Select matching Spectre-mitigated components if available/required by the sample.
4. Install the Windows SDK 10.0.26100.x.
5. Install WDK 10.0.26100.6584 and its compatible Visual Studio integration (WDK VSIX / Windows Driver Kit component).

Use Microsoft's matching 26100 SDK/WDK pair. Do not install the Windows 10 SDK 19041 with WDK 26100 as a mixed kit pair.

## Important scope distinction

This toolchain selection is for compiling and validating the SYSVAD/APO prototype. It does not yet prove that a resulting APO/driver package will install or run on the user's Windows 10 19045 machine. That must be validated separately. Keep target OS settings explicit in the project and verify the sample's actual project configurations after cloning.

## Do not do yet

- Do not enable TESTSIGNING.
- Do not disable Secure Boot.
- Do not install SYSVAD or any driver package.
- Do not modify Realtek INF, endpoint FxProperties, COM registrations, or Equalizer APO configuration.
- Do not install the generated test certificate.
- Do not deploy to the user's Realtek endpoint.

## After installation

Run read-only checks and record:
- Visual Studio version and installation path
- MSVC v143 and v142 availability
- ATL v142 availability
- SDK Include/Lib version directories
- WDK Include/Lib/Build/Tools version directories
- `msbuild.exe`, `cl.exe`, `signtool.exe`, `inf2cat.exe` paths and versions

Then clone the Microsoft Windows-driver-samples repository with submodules:
`git clone --recurse-submodules https://github.com/microsoft/Windows-driver-samples.git`

Build SYSVAD only; do not deploy/install it at this stage.
