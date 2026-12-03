# Olympus

Olympus is a Zeus Poseidon open source remake project: a fork of eZeus, an
open-source implementation of Zeus: Master of Olympus and the Poseidon
expansion. We thank the eZeus developers for their excellent work on the engine,
which forms the foundation of this project.

Keywords: Zeus Poseidon open source remake, Zeus: Master of Olympus open source,
Poseidon expansion remake, city builder.

Based on their work I have been using AI tools to code many personal UI improvements I wanted to see happen.

Hotkeys, smooth map scroll, 240FPS mode etc.

The goal of this project is to get vanilla systems in place as much as possible.

Many functions and features still need to be added to get it to parity with the vanilla game.

Its entirely playable though, but some systems are still missing or not reproduced 100% faithfully.

## Changes

The full list of changes is on the project site: https://gitterebi.github.io/Olympus/

## How To Play

1. Install Zeus: Master of Olympus with the Poseidon expansion. Olympus works with the English and Polish versions.
2. Download the latest zip from the [Releases](../../releases) page.
3. Extract the zip into your game folder. The Olympus folder must sit inside the game folder, for example `Zeus and Poseidon/Olympus-0.1.0-rc.1`. Do not copy its files over the game's own `Bin` folder.
4. Run `Bin/Olympus.exe` from the Olympus folder.

If Olympus.exe does not start, install the `VC_redist.x64.exe` that comes in the zip.

## How To Build on Windows

Use the provided `build.bat` script for the default build:

```
.\build.bat
```

Alternatively, if calling CMake directly, use Ninja build directory with 8 jobs:

```
cmake --build build-ninja --config Release -j 8
```

## Attribution

Olympus is based on eZeus by Maurycy Liebner. We acknowledge and thank the original developers for their foundational work.

https://github.com/MaurycyLiebner/eZeus
