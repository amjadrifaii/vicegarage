#include "lot_rules.h"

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
