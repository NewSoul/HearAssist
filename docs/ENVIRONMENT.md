# User Test Environment

**Last confirmed:** 2026-12-23

## OS
- Microsoft Windows 10 Pro
- Version: 10.0.19045
- Build: 19045 (22H2)

## Target audio device
- Friendly name: Realtek High Definition Audio
- Codec: Realtek ALC897
- Hardware ID: `HDAUDIO\\FUNC_01&VEN_10EC&DEV_0897&SUBSYS_10EC0897&REV_1004`
- Device instance: `HDAUDIO\\FUNC_01&VEN_10EC&DEV_0897&SUBSYS_10EC0897&REV_1004\\5&2043DD9&0&0001`
- Parent: `PCI\\VEN_1022&DEV_15E3&SUBSYS_15E31022&REV_00\\4&16012499&0&0641`
- Service: `IntcAzAudAddService`
- Active INF: `oem85.inf`
- Original INF: `hdxrt.inf`
- Provider: Realtek Semiconductor Corp.
- Version: `6.0.9239.1`
- Driver binary: `RTKVHD64.sys`
- Headphones: front-panel 3.5 mm analog output.

## Endpoint
- Friendly name: Speakers (Realtek High Definition Audio)
- Endpoint GUID: `{EC675CF8-EAFB-4332-813C-8C882DB53595}`

## Endpoint FxProperties observed
- PID 5 (SFX): Equalizer APO Pre-Mix CLSID `{EACD2258-FCAC-4FF4-B36D-419E924A6D79}`
- PID 6 (MFX): Realtek RtkAPOMFX CLSID `{A296D363-EE83-4AF9-9BE7-729C1296150A}`
- PID 7 (EFX): Equalizer APO Post-Mix CLSID `{EC1CC9CE-FAED-4822-828A-82A81A6F018F}`
- PID 3: Realtek property-page class `{6861CFDC-0461-49d5-A8DF-BE5ACD02692F}`; not a DSP APO.

## COM registrations observed
- Equalizer APO Pre-Mix and Post-Mix: `C:\\Program Files\\EqualizerAPO\\EqualizerAPO.dll`
- Realtek RtkAPOMFX: `C:\\WINDOWS\\system32\\RltkAPO64.dll` (64-bit)
- Realtek property page: `C:\\WINDOWS\\system32\\RtPgEx64.dll` (not a DSP APO)

## Base driver INF inspection
- `[Version]` reports `Class=MEDIA`, `DriverVer=09/16/2021, 6.0.9239.1`.
- Inspected portions include APO DLL copy lists and standard audio registration sections.
- No `AddComponent` / componentized APO installation section was found in the inspected portions.
- This finding does not prove an independent Extension INF cannot extend the device.

## Extension device check (read-only PowerShell, 2026-12-23)
- Windows version confirmed as 10.0.19045.
- Realtek properties returned DriverVersion, DriverInfPath, DriverProvider; no Extension-related properties appeared in the filtered output.
- `Get-PnpDevice -Class Extension` returned no entries.
- Interpretation: no Extension-class devices were enumerated by that query; this does not prove OS support is absent or that no APO component could be installed.

## Development tools check (2026-12-23)
- `vswhere.exe`: not found at standard VS Installer path.
- `msbuild.exe`, `cl.exe`, `signtool.exe`, `inf2cat.exe`: not found in PATH.
- Git: `D:\\Git\\cmd\\git.exe`.
- `C:\\Program Files (x86)\\Windows Kits\\10\\Include`, `Lib`, `bin`, `build`: not found.
- Conclusion: Visual Studio/MSVC/Windows SDK/WDK are not currently detected at the checked standard paths. Installation has not started.

## Safety boundary
No driver, INF, registry, endpoint property, Equalizer APO, Test Signing, or Secure Boot changes have been authorized or performed as part of this project baseline.