# ViceGarage

<p align="center"><img src="images/banner.jpg" width="640" alt="Vice Garage: classic sports cars lined up in the car park of Pegassi Tower"></p>

A GTA VI **story mode** mod that turns the car park of Pegassi Tower into your own garage, inside the game's own
garage system. Part of the [ViceGarage suite](#part-of-the-vicegarage-suite) of plugins.

- **118 parking spots** over five floors, in a real place you can visit. It's free, and both characters share it.
- Its spots count when you register a car, just like any other garage.
- Cars you keep there are saved by the game and can be ordered from the game's own car delivery app.

There are no menus, hotkeys or settings. You use the game as you normally would.

<p align="center"><img src="images/stored-vehicles.jpg" width="480" alt="The game's register screen: 3/121 stored vehicles"><br>The count when you register a car, with the 118 new spots in it.</p>

## Where it is

Pegassi Tower, at the pin. The way in is marked PARKING at the foot of the tower.

<p align="center"><img src="images/map.jpg" width="480" alt="The game's map with a pin at Pegassi Tower"></p>

## Part of the ViceGarage suite

ViceGarage is one of a set of plugins that overhaul how the game keeps your cars. Each one works on its own, and they work
together. More are on the way.

- ViceGarage (this one): turns the car park of Pegassi Tower into a garage of your own, with 118 spots.
- [ViceGaragePics](https://github.com/vicegarage/ViceGaragePics): a picture of each of your cars in the car delivery app.

## Requires VISE

**This mod does not run without [VISE](https://github.com/letilav0/VISE), version 0.5.2 or later.** VISE is a separate, free
project that loads mods into the game. Download it from the [VISE releases page](https://github.com/letilav0/VISE/releases)
and install it first.

Versions of this mod up to 0.1.1 were made for ViceHook. From 0.2.0 on it is a VISE plugin and no longer works with ViceHook.

Offline story mode only. This repo contains no game files.

The garage, your cars and their bays are all kept in the game's own save. The mod writes no files, so a backup of your saves
is all you need.

## Before you install

> **Early work in progress. Back up your saves first.**

- **Removing the mod loses the cars parked in this garage.** The save still loads without it, but the garage and the cars in it
  are missing. Put the mod back before anything is saved and they return. Once the game has saved or autosaved without it, they are
  gone for good. Before you remove it, back up your saves and make sure no car you want to keep is parked here.
- The game's own garages hold 20 cars at most. This one has 118 slots, which the mod adds to the game's data while it runs.
- This garage fills before your others, even when another one is closer. When you register a car, or order one that's kept in
  another garage, the car you had goes to the first free bay here, from the bottom floor up. When you order a car that's kept
  here, the one you had takes its bay. The game's delivery app doesn't say where each car is parked.
- The game's own random parked cars stay out of this car park. The streets around it keep theirs.
- It works together with mods that add items to the game, such as Wardrobe Studio (from 0.2.2 on).
- It only works with game build 1.0.2.1. On any other build it stays off.

## Install

1. **Required:** install [VISE](https://github.com/letilav0/VISE/releases). It goes in the folder of the program that runs
   the game, and makes a `plugins` folder there.
2. Download the zip from this repo's [Releases](https://github.com/vicegarage/vicegarage/releases) page and copy
   `ViceGarage.asi` into that `plugins` folder. You can also build it yourself (below).
3. If you had ViceGarage 0.1.1 in a ViceHook mods folder, delete that copy. Your garage and the cars in it carry over.
4. Start the game and load your story save. After about 10 seconds a message says you have a new garage.

If nothing happens, look for the lines that start with `ViceGarage:` in `vise.log`, next to `vise_core.dll`.

## Build

You need Visual Studio 2022 or later (Desktop development with C++), CMake 3.21+ and git.

```
git clone https://github.com/vicegarage/vicegarage.git
cd vicegarage
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target ViceGarage
```

The result is `build\Release\ViceGarage.asi`. It needs nothing else at build time: VISE's plugin header is in `external/vise`.

## Credits

[VISE](https://github.com/letilav0/VISE) (MIT): its plugin header is in `external/vise`, with its licence.
Not affiliated with Rockstar Games or Take-Two Interactive.
