// The lots' own pictures in the game's realty app, with a star on the one that gets cars first.
#pragma once
#include <cstdint>

namespace pictures {
// A lot's place in the game's tables points here for its picture: the two halves of its name. The copied garage's until ours is in.
uint32_t* nameOf(int lot);
// False: not yet, ask again later. Script fiber only.
bool show(int lot, bool star);
}  // namespace pictures
