// Our own garage property, in the game's own system: the game counts its spots, parks the cars, saves them and
// offers them in its car delivery app. Nothing here spawns a car or draws a menu.
#pragma once
#include <windows.h>

namespace property {
bool supported();  // the game build is the one the mod was made for
bool start();      // when the loader starts the mod: the records must be there before a save loads
void stop();       // when VISE stops it
void script();     // gives the garage to the player once per save that doesn't have it
}  // namespace property
