# SMO TAS Studio

An in-game TAS editor for Super Mario Odyssey 1.3.0, targeting Peanuts Native on Android.

The portable C++ core includes frame input data, timeline editing, recording/playback state, project serialization, a touch-first overlay model, and a frame-boundary runtime bridge. The game-specific adapter remains separate: Peanuts Native supports code modules with ExLaunch-style hooks, but SMO 1.3.0 hook addresses, controller layouts, and the guest touch-input path still need verification before an installable mod can be claimed.

## Target
- Game: Super Mario Odyssey 1.3.0
- Runtime: Peanuts Native
- UI: touch-friendly in-game overlay

## Current status
- [x] Portable TAS core
- [x] Touch overlay layout and interaction logic
- [x] Timeline button lanes (A/B/X/Y)
- [x] Record, stop, playback, pause, and frame-step controls
- [x] Automated core, UI, and runtime-bridge tests
- [x] Portable once-per-frame recording/playback bridge
- [ ] Verified SMO 1.3.0 input hooks
- [ ] Verified in-game draw hook
- [ ] Peanuts Native code-mod package
- [ ] On-device recording/playback test

## Build and test the portable part
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

See ARCHITECTURE.md, docs/ROADMAP.md, and docs/SMO_1_3_0_RUNTIME.md.

## Legal notice
This is an independent fan-made tool. Super Mario Odyssey and related trademarks belong to their respective rights holders. No game assets, keys, firmware, or copyrighted game code are included.
