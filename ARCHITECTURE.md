# Architecture

The project contains a portable input-viewer renderer model and a separate, not-yet-implemented game adapter.

## Input viewer

- Receives a read-only `InputFrame` snapshot.
- Draws a compact panel anchored to the bottom-right of the viewport.
- Highlights face, shoulder, system, and D-pad buttons.
- Shows both stick directions and numeric axis values.
- Does not change, record, or replay controller input.

`OverlayCanvas` is the small rendering interface. A Peanuts Native / SMO adapter must implement it using a verified in-game drawing callback.

## Runtime adapter — not implemented yet

The adapter must obtain the live controller state for SMO 1.3.0, translate the verified controller structure into `InputFrame`, and draw through a verified renderer ABI. These integration points must be based on the exact game build and Peanuts Native interface. No placeholder hook is presented as working game integration.

The portable C++ model can be built and tested independently. It is not itself an installable game mod.
