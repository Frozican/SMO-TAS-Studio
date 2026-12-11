# SMO Input Viewer

A compact Practice-Mod-style controller display for Super Mario Odyssey 1.3.0, targeting Peanuts Native on Android.

The viewer is positioned in the **bottom-right corner**. It shows face buttons, D-pad, shoulder buttons, plus/minus, and both analog sticks. Pressed buttons are highlighted. It is passive: no input recording, editing, or playback.

## Build status

- [x] Portable C++ viewer model and host-side tests
- [x] Native SMO 1.3.0 code-mod build path based on the public Practice Mod 1.3.0 source
- [x] Viewer-only startup and render path (other Practice Mod features are not installed as hooks)
- [ ] Successful Peanuts Native 0.2.0 mod build on the target device
- [ ] On-device visual and controller-input verification

## Build the portable core

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

## Build the Peanuts Native module

See [mod/README.md](mod/README.md). GitHub Actions builds the module and publishes a ZIP artifact.

The native module uses the SMO 1.3.0 hook locations and controller helpers from the pinned upstream Practice Mod source. The build artifact is not claimed to be device-tested until it has been installed and checked in Peanuts Native.

## Legal notice

This is an independent fan-made tool. Super Mario Odyssey and related trademarks belong to their respective rights holders. No game assets, keys, firmware, or copyrighted game code are included.
