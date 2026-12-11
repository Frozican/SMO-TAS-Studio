# Peanuts Native runtime adapter

This directory defines the integration boundary for the game-specific module. It is not an installable code mod yet.

Peanuts Native documents support for code mods that build a module of their own and use ExLaunch-style hooks. That establishes the packaging direction, but it does not provide Super Mario Odyssey function addresses or prove that a hook from an older game update is valid for 1.3.0.

## Adapter work still required

1. Build an ExLaunch module for the SMO title ID.
2. Resolve and verify the SMO 1.3.0 controller sampling, input-application, and scene/UI draw call sites.
3. Sample controller state exactly once per simulation frame.
4. Feed live input into the recorder and substitute playback input before the game consumes controller state.
5. Connect OverlayCanvas to a verified in-game renderer.
6. Forward touch events only if the runtime exposes a verified touch source.
7. Package the module in the exact code-mod layout accepted by the installed Peanuts Native version.
8. Test recording and playback on-device.

## Compatibility rule

Do not copy function offsets, hook declarations, or controller object layouts from SMO 1.0.0. The public SMO TAS reference explicitly identifies itself as 1.0-only. This project targets 1.3.0 and keeps unresolved hook sites behind the adapter until they are verified.

## Implemented UI layer

- The portable overlay API lives in include/smo_tas/Overlay.hpp.
- src/ui/Overlay.cpp implements a responsive touch-first menu model.
- The menu exposes Record, Stop, Play, Pause, frame stepping, and four editable button lanes.
- A game renderer implements OverlayCanvas; a runtime bridge supplies touch events.
- No game-specific hook is enabled yet.
