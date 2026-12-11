# Peanuts Native runtime adapter

Target runtime: **Peanuts Native 0.2.0** (the `dev` tree).

This directory defines the integration boundary for the game-specific module. It is not an installable code mod yet.

## 0.2.0 compatibility findings

- The Peanuts Native 0.2.0 version change was merged into the upstream `dev` branch on 10 December 2026.
- That versioning change updates the version, game catalog, release credits and generated documentation. Its own change notes say it does not otherwise change app behavior.
- Code mods remain the relevant integration path: Peanuts Native builds a modded game variant with the module and applies ExLaunch-style hooks where the rewritten target code still matches.
- The public Releases page may lag the `dev` branch; this project targets the 0.2.0 source tree rather than assuming every development build has identical packaging.

This means the 0.2.0 version bump does not remove the need to verify SMO-specific hooks. It also does not provide SMO 1.3.0 function addresses.

## Implemented frame-boundary bridge

`include/smo_tas/RuntimeBridge.hpp` and `src/runtime/RuntimeBridge.cpp` now provide the portable logic between a future game hook and the TAS core:

- accepts one live `InputFrame` per simulation frame;
- records at most once for a given frame ID, even if the hook is reached more than once;
- substitutes the next playback frame at that same boundary;
- gives playback priority over recording;
- returns live input after playback is exhausted;
- can be reset when the game timeline is restarted.

This is deliberately independent of SMO memory layouts. The real hook must still supply a verified frame counter and convert the game's controller structure into `InputFrame`.

## Adapter work still required

1. Build an ExLaunch module for the SMO title ID.
2. Resolve and verify the SMO 1.3.0 controller sampling and input-application call sites.
3. Sample controller state exactly once per simulation frame.
4. Feed live input into the recorder and substitute playback input before the game consumes controller state.
5. Connect `OverlayCanvas` to a verified in-game renderer.
6. Forward touch events only if a verified guest-side touch source exists.
7. Package the module using the exact code-mod layout accepted by the 0.2.0 build.
8. Test recording and playback on-device.

## Compatibility rule

Do not copy function offsets, hook declarations, or controller object layouts from SMO 1.0.0. The public SMO TAS reference explicitly identifies itself as 1.0-only. This project targets 1.3.0 and keeps unresolved hook sites behind the adapter until they are verified.

## Implemented UI layer

- The portable overlay API lives in `include/smo_tas/Overlay.hpp`.
- `src/ui/Overlay.cpp` implements a responsive touch-first menu model.
- The menu exposes Record, Stop, Play, Pause, frame stepping, and four editable button lanes.
- A game renderer implements `OverlayCanvas`; a runtime bridge supplies touch events.
- No game-specific hook is enabled yet.

## Upstream references

- [Peanuts Native 0.2.0 version change](https://github.com/igawa6/peanuts-native/pull/2522)
- [Peanuts Native source documentation](https://github.com/igawa6/peanuts-native/blob/dev/PEANUTS.md)
- [Peanuts Native mod documentation](https://peanutsnative.org/mods-and-amiibo)
