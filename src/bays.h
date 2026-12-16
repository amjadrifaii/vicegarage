// Which of the game's car parks it must leave empty. No game calls here.
#pragma once
#include <vector>

namespace bays {

struct Vec { float x, y, z; };
struct Area { Vec lo, hi; };
// One box around each group of parking spots that lie together.
std::vector<Area> areas(const std::vector<Vec>& spots);

bool inside(const std::vector<Area>&, const Vec&);

}  // namespace bays
