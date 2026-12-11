# SMO Input Viewer

A passive, in-game controller display for Super Mario Odyssey 1.3.0, targeting Peanuts Native.

The display is shown automatically in the bottom-right corner. It follows the **Flat-Sticks** layout: dark controller shell, separate face and D-pad buttons, shoulder controls, plus/minus, and two analog sticks. Buttons change appearance while held; stick caps appear and move with the analog input.

There is no menu, input recording, playback, or Practice Mode interface.

## Build status

- [x] Portable C++ viewer model and host-side tests
- [x] Native SMO 1.3.0 build path based on the public Practice Mod 1.3.0 source
- [x] Standalone viewer render callback
- [x] Flat-Sticks-inspired controller layout in the native overlay
- [ ] Successful Peanuts Native 0.2.0 startup on the target device
- [ ] On-device visual and controller-input verification

## Build the portable core

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --parallel
    ctest --test-dir build --output-on-failure

## Build the Peanuts Native module

See [mod/README.md](mod/README.md). GitHub Actions builds the module and publishes a ZIP artifact.

The native module uses the Practice Mod 1.3.0 NVN/ImGui rendering path and controller helpers. The viewer does not install custom hooks into the game's sequence lifecycle. A successful CI build proves compilation and packaging only; it does not prove runtime compatibility on a phone.

## Visual reference and legal notices

The controller arrangement is adapted from the Flat-Sticks visual reference in [shmove/gamepadviewer-procon](https://github.com/shmove/gamepadviewer-procon). The original CSS and SVG files are not embedded or executed by the native mod; the display is drawn with ImGui primitives. Required attribution and license terms are in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Legal notice

This is an independent fan-made tool. Super Mario Odyssey and related trademarks belong to their respective rights holders. No game assets, keys, firmware, or copyrighted game code are included.
