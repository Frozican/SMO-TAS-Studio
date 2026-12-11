# Peanuts Native build

The native mod is based on the GPL-2.0-licensed `fruityloops1/smo-practice-2` project, pinned as a Git submodule at `55370dc50b20aa4302a70d002e877df16d86448b`.

The input viewer is drawn through the upstream NVN/ImGui presentation callback. It does not create a Practice Mod menu and does not install hooks into the game's `HakoniwaSequence` lifecycle. The controller layout is a native ImGui recreation of the Flat-Sticks reference; the original browser CSS/SVG assets are not loaded by the game.

## Build

Clone this repository with submodules:

    git clone --recursive https://github.com/Frozican/SMO-TAS-Studio.git
    python3 mod/apply_overlay.py
    cd vendor/smo-practice-2
    make -j2 GAME_VERSION=130

The GitHub Actions workflow performs the same build and publishes a ZIP artifact. The package places the compiled module at `exefs/subsdk9`, which Peanuts Native imports as a code mod. Add the ZIP through the game's Mods & Cheats page and allow Peanuts Native to build its modded variant.

## Compatibility boundary

The source offsets and controller helpers come from the upstream Practice Mod 1.3.0 symbol set. The viewer uses the upstream NVN presentation hook and has not yet been verified on Peanuts Native 0.2.0 or on-device. CI success proves compilation and packaging only, not runtime compatibility.

## Licenses

The code module is derived from `smo-practice-2`, which is GPL-2.0. Its source is pinned in the submodule and its license is copied into the generated package.

The Flat-Sticks visual arrangement is adapted from the BSD-licensed `gamepadviewer-procon` project. The required notice and acknowledgment are included in the repository and generated package.
