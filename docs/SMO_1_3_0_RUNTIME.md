# SMO 1.3.0 runtime integration status

## Confirmed

- The portable runtime bridge now gates recording and playback to one operation per supplied simulation-frame ID. It is covered by host-side unit tests.

- Peanuts Native accepts local code mods that build a module of their own.
- Its documentation describes ExLaunch-style hook modules as a supported mod type.
- The older public SMO TAS mod documents that it only works on SMO 1.0.0.

## Not yet verified

- Exact SMO 1.3.0 instruction addresses for controller sampling, controller-state application, and an in-game draw callback.
- Exact controller and motion-addon layouts in the 1.3.0 executable.
- Whether Peanuts Native exposes Android touch events to the guest game process in a form a code mod can read.
- The precise module packaging metadata required by the currently installed Peanuts Native build.

The runtime bridge is not itself a game hook. The future ExLaunch adapter must supply a verified simulation-frame ID and translate the game's controller structure into InputFrame. A wrong hook address or object layout can crash the game or corrupt controller state. The adapter will be implemented only after the 1.3.0 call sites and ABI are checked against the matching game build. The portable TAS core, overlay, and frame-boundary bridge are tested independently in the meantime.

## References

- The old SMO TAS reference is useful for understanding the game's general controller model, but it explicitly targets 1.0.0.
- Peanuts Native's current mod documentation confirms that code modules and ExLaunch-style hooks can run, subject to the target code surviving the app's rewrite.
