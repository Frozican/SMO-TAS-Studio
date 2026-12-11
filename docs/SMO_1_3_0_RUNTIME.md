# SMO 1.3.0 runtime integration

## Controller data and draw path

The project now has a native code-mod build path based on the public `smo-practice-2` source, pinned at commit `55370dc50b20aa4302a70d002e877df16d86448b`. Its 1.3.0 symbol set includes the left-stick helper and its source uses the game's controller helpers for button states and both sticks.

The reference implementation supplies these SMO 1.3.0 hook locations:

- `HakoniwaSequenceInit`: `0x004b4230`
- `HakoniwaSequenceUpdate`: `0x004b4e90`

The viewer's module uses those hooks to create a small heap, keep the display component alive, and draw it through the NVN ImGui present hook. The viewer-only patch removes the practice menu and unrelated practice hooks from the module entry point.

Peanuts Native documents code mods with ExLaunch-style hooks and separate modded builds. The expected installation layout is an Atmosphère-style code mod containing `exefs/subsdk9`.

## Still to verify

- The generated module builds correctly in GitHub Actions.
- Peanuts Native 0.2.0 accepts the generated module and completes its modded build.
- The display appears in the bottom-right corner on the user's device.
- Every button and both stick axes match live game input.

No on-device success is claimed before these checks pass. The viewer model and host-side tests do not substitute for testing the native module in the game.
