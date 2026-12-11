# Architecture

The project is split into a portable TAS core and a game/runtime adapter.

## Portable core
- InputFrame: one frame of controller state.
- Timeline: ordered frame storage and frame-level editing.
- Recorder: appends sampled input frames.
- Playback: cursor and frame stepping over a timeline.
- Project: versioned save/load format.

The core has no dependency on game memory, undocumented addresses, or a particular mod loader. It can be built and tested on desktop before connection to the Switch runtime.

## Runtime adapter — not implemented yet

The adapter will translate verified Peanuts Native / Exlaunch input callbacks into InputFrame, provide an in-game touch UI, and apply playback input at the correct game input boundary. These integration points must be based on verified interfaces for Peanuts Native and SMO 1.3.0. No placeholder hook is presented as working game integration.

## Planned in-game UI
1. Compact overlay with Record, Play, Pause, Stop, and frame counter.
2. Touch-friendly timeline with horizontal frame navigation.
3. Piano-roll rows for buttons and separate stick lanes.
4. Frame inspector for precise values.
5. Project browser and import/export.

A TAS is only deterministic if the game receives the same input at the same simulation-frame boundary and the game state is repeatable. This core stores inputs; it does not solve game-state resets, lag-frame handling, RNG control, or emulator determinism.
