// The lots' own pictures in the game's realty app, with the number of their priority on them.
#pragma once
#include <cstdint>

namespace pictures {
// A lot's place in the game's tables points here for its picture: the two halves of its name. The copied garage's until ours is in.
uint32_t* nameOf(int lot);
// rank: the number to put on it, 0 for none. False: not yet, ask again later. Script fiber only.
bool show(int lot, int rank);
}  // namespace pictures
