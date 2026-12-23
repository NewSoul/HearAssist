# Target Architecture

**Status:** proposed architecture; component installation on the user's Realtek device is not yet proven.

## 1. High-level flow

```text
Game / Browser / Video / Music / System audio
                  |
        Windows shared audio engine
                  |
       HearAssist Endpoint APO (EFX)
                  |
        Realtek playback endpoint
                  |
        ALC897 DAC / analog output
                  |
                Headphones
```

The target processing position is the endpoint effect (EFX), because it is intended to process the mixed endpoint stream rather than an individual application stream. This does not cover applications that bypass the shared engine through exclusive mode.

## 2. Components

### APO (real-time audio path)
- Native x64 C++ componentized Audio Processing Object.
- Performs DSP only.
- No file, registry, network, UI, or blocking IPC operations in the real-time processing callback.
- No locks that can block the audio thread; no dynamic allocation in the real-time callback.
- Receives precomputed immutable parameter snapshots from a non-real-time control path.
- Handles supported format/channel changes and reset/lock/unlock lifecycle correctly.

### Background service / controller
- Owns configuration persistence and endpoint/device monitoring.
- Computes DSP coefficients and immutable parameter snapshots away from the real-time thread.
- Coordinates safe parameter updates and recovery.
- Does not require the control panel to remain open.

### Control panel
- On-demand UI.
- Edits audiogram, model, model-specific controls, and output trim.
- Displays active endpoint and processing status.
- Never directly mutates data being consumed by the real-time callback.

### DSP core
- Pure standard C++ where possible; avoid a JUCE runtime dependency.
- Initially reproduces selected EarFix behavior for test parity.
- Later introduces explicitly versioned improvements after reference tests pass.

## 3. Deployment model under investigation

Potential Windows 10 componentized APO deployment:

1. A device Extension INF matches the target Realtek function device.
2. The Extension INF uses `AddComponent` to create an APO software component.
3. A separate AudioProcessingObject INF binds to that software component and registers the APO.
4. Endpoint effect properties associate the APO with the target endpoint's EFX position.

This is a research target, not a proven deployment on this user's Realtek device. Do not install a package until INF matching, PnP relationship, signing, endpoint registration, rollback, and recovery are reviewed.

## 4. Fallback

If third-party componentized APO association proves incompatible with the target Realtek package/device, reassess a virtual audio endpoint architecture. Do not silently switch architecture; record evidence and obtain a decision.