// The lots' icons on the minimap and the map.
#pragma once
#include "lot_rules.h"

namespace icons {
// Makes the lot's icon what it should be. For the script, now and then: the game drops icons when a save is loaded.
void keep(int lot, lots::Icon icon);
}  // namespace icons
