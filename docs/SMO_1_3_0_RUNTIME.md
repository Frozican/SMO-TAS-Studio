# SMO 1.3.0 runtime integration status

## Implemented independently of the game

The portable input viewer draws a passive controller display from an `InputFrame` snapshot. Its layout is anchored to the bottom-right and includes button states and both analog sticks.

## Not yet verified

- Exact SMO 1.3.0 source and layout of the live controller state.
- Exact in-game draw callback and renderer ABI for the target build.
- Whether the installed Peanuts Native 0.2.0 build exposes a supported route for this overlay.
- Exact module packaging metadata for that installed build.

The viewer model is not a game hook. No guessed address, binary offset, or unverified renderer callback is included. The adapter will be implemented only after the 1.3.0 call sites and ABI are checked against the matching game build.

A previous ExLaunch-style runtime patching approach must not be assumed to work on this host: Peanuts Native's build path can rewrite the game's main executable, so module-side runtime patching of rewritten main code is not equivalent to a verified module branch or build-time patch.
