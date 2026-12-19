#include "lots.h"

#include <algorithm>
#include <cmath>

namespace lots {

int homeReached(const bool (&ownsHome)[6]) {
    for (int home = 5; home >= 2; home--)
        if (ownsHome[home]) return home;
    return 0;
}

int HomeGate::ask(uint64_t nowMs, bool playing, int home) {
    if (!playing) since_ = 0;
    else if (!since_ || home != home_) since_ = nowMs, home_ = home;
    return since_ && nowMs - since_ >= 3000 ? home_ : 0;
}

static float toSpaces(int lot, float x, float y) {
    float least = 1e9f;
    for (int i = 0; i < kAll[lot].count; i++) least = std::min(least, std::hypot(kAll[lot].bays[i].x - x, kAll[lot].bays[i].y - y));
    return least;
}

int nearLot(float x, float y, int before) {
    if (before >= 0 && toSpaces(before, x, y) < 100) return before;
    for (int lot = 0; lot < kTower; lot++)
        if (toSpaces(lot, x, y) < 80) return lot;
    return -1;
}

bool atSpaces(int lot, float x, float y, bool before) { return toSpaces(lot, x, y) < (before ? 25 : 15); }

bool onSale(int lot, int home) { return home >= lot + 2; }

int chooseLot(const Order& order, const bool (&owned)[kLots], const int (&freeSpaces)[kLots]) {
    for (int lot : order.lot)
        if (owned[lot] && freeSpaces[lot] > 0) return lot;
    return -1;
}

int putAway(const Order& order, const bool (&owned)[kLots], const int (&freeSpaces)[kLots], int orderedFrom) {
    for (int lot : order.lot)
        if (lot == orderedFrom || (owned[lot] && freeSpaces[lot] > 0)) return lot;
    return orderedFrom;
}

}  // namespace lots
