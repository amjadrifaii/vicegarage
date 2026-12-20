#include "menu.h"

#include <atomic>
#include <cstdio>
#include <cstring>

#include "family.h"
#include "lots.h"
#include "settings.h"

namespace menu {
namespace {

std::atomic<State> g_state[lots::kLots];
std::atomic<bool> g_want[lots::kLots];
constexpr int kCars = lots::kLots, kDefaults = kCars + 1;  // the rows below the lots

void dollars(char (&to)[32], uint32_t n) {  // $1,000,000
    if (n >= 1000000) snprintf(to, sizeof(to), "$%u,%03u,%03u", n / 1000000, n / 1000 % 1000, n % 1000);
    else if (n >= 1000) snprintf(to, sizeof(to), "$%u,%03u", n / 1000, n % 1000);
    else snprintf(to, sizeof(to), "$%u", n);
}

int32_t rows(family::Row* out, int32_t room) {
    if (room <= kDefaults) return 0;
    const lots::Settings s = settings::now();
    for (int g = 0; g < lots::kLots; g++) {
        family::Row& r = out[g] = {sizeof(family::Row), family::kCanChange};
        const State is = g_state[g];
        const bool coming = g_want[g] && is != State::owned;
        snprintf(r.label, sizeof(r.label), "%s", lots::kAll[g].name);
        snprintf(r.state, sizeof(r.state), "%s", coming ? "Yours in a moment" : is == State::owned ? "Owned" : is == State::forSale ? "For sale" : is == State::notYet ? "Not on sale yet" : "");
        dollars(r.value, s.dollars[g]);
        if (coming) snprintf(r.note, sizeof(r.note), "You get this lot as soon as you are back in the game.");
        else if (is == State::owned) snprintf(r.note, sizeof(r.note), "%d parking spaces. You own this lot. Its price counts for your other saves.", lots::kAll[g].count);
        else if (is == State::notYet) snprintf(r.note, sizeof(r.note), "%d parking spaces. On sale in the realty app on your phone once you have reached home %d. The price is the same for all saves.", lots::kAll[g].count, lots::kAll[g].home);
        else snprintf(r.note, sizeof(r.note), "%d parking spaces. On sale in the realty app on your phone. The price is the same for all saves.", lots::kAll[g].count);
        if (coming || is == State::owned || is == State::unknown) continue;
        r.does |= family::kCanSelect;
        snprintf(r.select, sizeof(r.select), "get it for free");
        snprintf(r.ask, sizeof(r.ask), "Get %s for free? It will be yours in this save, as if you had bought it.", lots::kAll[g].name);
    }
    family::Row& c = out[kCars] = {sizeof(family::Row), family::kCanChange};
    snprintf(c.label, sizeof(c.label), "Cars are parked");
    snprintf(c.value, sizeof(c.value), "%s", s.noseIn ? "Nose in" : "Nose out");
    snprintf(c.note, sizeof(c.note), "Which way your cars stand in all four lots. Cars that are parked already turn round the next time you arrive.");
    family::Row& r = out[kDefaults] = {sizeof(family::Row), family::kCanSelect};
    snprintf(r.label, sizeof(r.label), "Restore default prices");
    snprintf(r.note, sizeof(r.note), "Puts the prices of all four lots back to what they were.");
    snprintf(r.select, sizeof(r.select), "restore");
    snprintf(r.ask, sizeof(r.ask), "Put all four prices back to the defaults?");
    return kDefaults + 1;
}

void press(int32_t row, int32_t key) {
    if (row < 0 || row > kDefaults) return;
    lots::Settings s = settings::now();
    if (row == kDefaults) {
        memcpy(s.dollars, lots::defaults().dollars, sizeof(s.dollars));
    } else if (row == kCars) {
        if (key == family::kSelect) return;
        s.noseIn = !s.noseIn;
    } else if (key == family::kSelect) {
        g_want[row] = true;
        return;
    } else {
        s.dollars[row] = lots::otherPrice(s.dollars[row], key == family::kRight ? 1 : -1);
    }
    settings::set(s);
}

family::Section g_section{sizeof(family::Section), 0, "ViceGarage", "", rows, press};

}  // namespace

void join(const char* version) {
    snprintf(g_section.version, sizeof(g_section.version), "%s", version);
    family::join(&g_section);
}
void set(int lot, State s) { g_state[lot] = s; }
bool wanted(int lot) { return g_want[lot]; }
void done(int lot) { g_want[lot] = false; }
void forget() {
    for (int g = 0; g < lots::kLots; g++) g_want[g] = false, g_state[g] = State::unknown;
}

}  // namespace menu
