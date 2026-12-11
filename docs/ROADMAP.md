# Roadmap

## Milestone 1 — Portable TAS core
- [x] Frame input data model
- [x] Timeline insert, erase, replace, and range operations
- [x] Recorder and frame-step playback cursor
- [x] Versioned project save/load
- [x] Automated core tests and CI

## Milestone 2 — Peanuts Native integration
- [x] Confirm that Peanuts Native supports code mods with ExLaunch-style hooks
- [x] Define a separate runtime adapter boundary
- [x] Implement portable once-per-frame input capture and playback substitution
- [ ] Verify SMO 1.3.0 controller sampling and input-application call sites
- [ ] Verify the in-game draw callback and renderer ABI
- [ ] Verify whether guest touch input is exposed to code mods
- [ ] Package and test the code module on-device

## Milestone 3 — In-game editor
- [x] Touch-first overlay state and layout
- [x] Timeline navigation and frame selection
- [x] Piano-roll button lanes for A/B/X/Y
- [x] Record, stop, playback, pause, and frame-step controls
- [ ] Stick and motion input editor
- [ ] Wire the overlay to the verified game renderer and input adapter

## Milestone 4 — Workflow
- [ ] Save/load projects on device
- [ ] Import/export project files
- [x] Add unit tests for duplicate hook calls and frame-boundary playback progression
- [ ] Verify frame-perfect playback and lag-frame handling
- [ ] Rewind/state support only if the runtime exposes a safe, reliable mechanism
