# Roadmap

## Milestone 1 — Portable TAS core
- [x] Frame input data model
- [x] Timeline insert, erase, replace, and range operations
- [x] Recorder and frame-step playback cursor
- [x] Versioned project save/load
- [x] Automated core tests and CI

## Milestone 2 — Peanuts Native integration
- [ ] Confirm supported mod entry points and build toolchain
- [ ] Add a runtime adapter for SMO 1.3.0
- [ ] Capture live controller state
- [ ] Apply recorded input at the correct simulation boundary
- [ ] Verify on device

## Milestone 3 — In-game editor
- [ ] Touch-friendly overlay
- [ ] Timeline navigation and frame selection
- [ ] Piano-roll button lanes
- [ ] Stick and motion input editor

## Milestone 4 — Workflow
- [ ] Save/load projects on device
- [ ] Import/export project files
- [ ] Playback controls and frame advance
- [ ] Rewind/state support only if the runtime exposes a safe, reliable mechanism
