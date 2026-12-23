# Windows Componentized APO Research

**Status:** mechanism supported by Microsoft documentation; target Realtek device installation remains unverified.

## Windows baseline
The target is Windows 10 build 19045. Componentized audio driver/APO deployment mechanisms exist in Windows 10 releases; exact API and INF requirements must be checked against the selected WDK/SDK and SYSVAD sample revision.

## Conceptual deployment

1. Extension INF (`Class=Extension`, correct class GUID and unique ExtensionId) matches the Realtek function device.
2. Its DDInstall.Components section uses `AddComponent` to create an APO software component.
3. A separate INF for the software component uses `Class=AudioProcessingObject` and the corresponding class GUID.
4. The APO INF registers the COM class and Audio Engine/APO properties.
5. Endpoint effect properties associate the APO CLSID with the intended EFX processing position.

## Findings already established in prior research
- The inspected Realtek base INF has no visible componentized APO `AddComponent` section.
- A separate Extension INF is the documented extension mechanism; absence of `AddComponent` in the base INF alone does not rule it out.
- `AddComponent` is an Extension INF directive, not a directive to add arbitrarily to the vendor base INF.
- Componentized APO registration is associated with a specific audio device/component; do not assume a single global APO registration works for unrelated drivers.
- `PKEY_CompositeFX_EndpointEffectClsid` supports multiple CLSIDs at an effect location on supported Windows versions, but does not solve software-component creation or APO INF binding.
- EFX is the preferred endpoint-level location for this product's shared-mode endpoint processing goal.
- Exclusive-mode streams that bypass the shared audio engine are outside the initial guarantee.

## Unknowns that must be experimentally resolved
- Whether a third-party Extension INF with the target Realtek hardware ID is selected and installed as intended.
- Whether the software component is created as the correct PnP child and the APO device becomes the appropriate endpoint sibling.
- Whether APO INF installation and registration succeed on this exact machine.
- Whether Endpoint Builder activates the APO in the target endpoint's EFX chain.
- Signing, catalog generation, package trust, and rollback behavior for the exact chosen toolchain.

## Validation strategy
- First build and validate the APO on an isolated SYSVAD test device.
- Do not use the Realtek endpoint for the first installation experiment.
- Inspect SetupAPI/Device Manager/PnP state and audiodg module loading, then use a deterministic measurable audio test to prove actual processing.
- Only after isolated validation, design a Realtek-specific package with backup and rollback.
- Do not enable Test Signing, disable Secure Boot, or install any driver without a separate explicit review and user approval.