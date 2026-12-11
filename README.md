# SMO Input Viewer

A compact, Practice-Mod-style controller display for Super Mario Odyssey 1.3.0, intended for Peanuts Native on Android.

The passive overlay is positioned in the **bottom-right corner**. It displays the face buttons, D-pad, shoulder buttons, plus/minus, and both analog sticks. Pressed buttons are highlighted and stick positions are visualized. It does not record, edit, or replay inputs.

## Current status

- [x] Portable passive input-viewer renderer model
- [x] Bottom-right anchored layout
- [x] Button highlighting and analog-stick visualization
- [x] Host-side layout tests
- [ ] Verified SMO 1.3.0 controller-state source
- [ ] Verified in-game draw callback and renderer adapter
- [ ] Peanuts Native 0.2.0 package and on-device test

The portable viewer is implemented, but the game-specific adapter is not yet verified. The repository does **not** claim to contain an installable, working game mod until the input source and drawing integration are confirmed against SMO 1.3.0 and your Peanuts Native build.

## Build and test the portable part

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

See [ARCHITECTURE.md](ARCHITECTURE.md) and [docs/SMO_1_3_0_RUNTIME.md](docs/SMO_1_3_0_RUNTIME.md).

## Legal notice

This is an independent fan-made tool. Super Mario Odyssey and related trademarks belong to their respective rights holders. No game assets, keys, firmware, or copyrighted game code are included.
