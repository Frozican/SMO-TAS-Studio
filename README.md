# SMO TAS Studio

An in-game TAS editor concept for Super Mario Odyssey 1.3.0 on Peanuts Native.

The first development milestone is a platform-independent TAS core: frame input data, timeline editing, deterministic project serialization, and automated tests. Game-specific hooks and the Peanuts Native integration will be added only against verified SDK and runtime interfaces; this repository does not claim that those hooks already work.

## Target

- Game: Super Mario Odyssey 1.3.0
- Runtime: Peanuts Native
- Interface: touch-friendly, in-game

## Current status

Early development. The portable core is being built before the game/runtime adapter so that recording, editing, and project files can be tested independently.

## Build the core

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

See [ARCHITECTURE.md](ARCHITECTURE.md) for the module boundaries and [docs/ROADMAP.md](docs/ROADMAP.md) for milestones.

## Project format

Projects use a versioned JSON format. See [docs/PROJECT_FORMAT.md](docs/PROJECT_FORMAT.md).

## Legal notice

This project is an independent fan-made tool. Super Mario Odyssey and related trademarks are owned by their respective rights holders. No game assets or copyrighted game code are included.
