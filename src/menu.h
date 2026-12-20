// ViceGarage's section in the family's menu (family.h): the lots, each with its price, and free for the asking.
#pragma once

namespace menu {
enum class State { unknown, notYet, forSale, owned };
void join(const char* version);
// From the script: how each lot is now, and whether the player asked for it. A lot asked for is handed out by the caller.
void set(int lot, State);
bool wanted(int lot);      // asked for and not yet handed out
void done(int lot);        // handed out, or given up
void forget();             // another save is loaded
}  // namespace menu
