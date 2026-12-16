# ViceGarage

<p align="center"><img src="images/banner.jpg" width="640" alt="Vice Garage: classic sports cars lined up in the car park of Pegassi Tower"></p>

A GTA VI **story mode** mod that turns the car park of Pegassi Tower into your own garage, inside the game's own
garage system:

- **118 parking spots** over five floors, in a real place you can visit. It's free, and both characters share it.
- Its spots count when you register a car, just like any other garage.
- Cars you keep there are saved by the game and can be ordered from the game's own car delivery app.

There are no menus, hotkeys or settings. You use the game as you normally would.

<p align="center"><img src="images/stored-vehicles.jpg" width="480" alt="The game's register screen: 3/121 stored vehicles"><br>The count when you register a car, with the 118 new spots in it.</p>

## Where it is

Pegassi Tower, at the pin. The way in is marked PARKING at the foot of the tower.

<p align="center"><img src="images/map.jpg" width="480" alt="The game's map with a pin at Pegassi Tower"></p>

## Requires ViceHook

**This mod does not run without [ViceHook](https://github.com/0x000NULL/vicehook).** ViceHook is a separate, free project that
loads the mod into the game. Download it from the [ViceHook releases page](https://github.com/0x000NULL/vicehook/releases)
and install it first.

Offline story mode only. This repo contains no game files.

The garage, your cars and their bays are all kept in the game's own save. The mod writes no files, so a backup of your saves
is all you need.

## Before you install

> **Early work in progress. Back up your saves first.**

- **The garage becomes part of your save** the next time the game saves. Loading that save later *without* the mod has not
  been tested, so keep a backup from before you installed it.
- The game's own garages hold 20 cars at most. This one has 118 slots, which the mod adds to the game's data while it runs.
- This garage fills before your others, even when another one is closer. When you register a car, or order one that's kept in
  another garage, the car you had goes to the first free bay here, from the bottom floor up. When you order a car that's kept
  here, the one you had takes its bay. The game's delivery app doesn't say where each car is parked.
- The game's own random parked cars stay out of this car park. The streets around it keep theirs.
- It only works with game build 1.0.2.1. On any other build it stays off.

## Install

1. **Required:** install [ViceHook](https://github.com/0x000NULL/vicehook/releases) in your mods folder.
2. Download the zip from this repo's [Releases](https://github.com/vicegarage/vicegarage/releases) page and copy
   `ViceGarage.asi` into that same folder, next to `ViceHook.dll`. You can also build it yourself (below).
3. Start the game and load your story save. After about 10 seconds a message says you have a new garage.

## Build

You need Visual Studio 2022 or later (Desktop development with C++), CMake 3.21+ and git.

```
git clone --recurse-submodules https://github.com/vicegarage/vicegarage.git
cd vicegarage
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target ViceGarage
```

The result is `build\Release\ViceGarage.asi`. The first configure downloads MinHook, which this mod and ViceHook use.

## Credits

[ViceHook](https://github.com/0x000NULL/vicehook) (MIT) and its NativeDB (CC BY 4.0); see `external/vicehook/NOTICE.md`.
Not affiliated with Rockstar Games or Take-Two Interactive.
