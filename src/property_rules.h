// The parts of property.cpp that need no game: rows in sorted tables, and when to hand out the garage.
#pragma once
#include <cstddef>
#include <cstdint>

namespace rules {

// Where a row belongs in a table sorted by its first u32.
struct Place { int src = -1, at = 0; bool present = false, sorted = true; };
Place find(const uint8_t* rows, int n, uint32_t stride, uint32_t src, uint32_t dst);
// rows must have room for n + 1.
void insert(uint8_t* rows, int n, uint32_t stride, int at, const uint8_t* row);

struct Swap { uint32_t from, to; };
int swapKeys(uint8_t* p, size_t bytes, const Swap* s, int count);

uint32_t spotName(int i);  // the game's name hash of "slotid_vehicle_<i>"; its own data goes from 0 to 19
constexpr int kSpots = 118;  // per garage. The game puts cars out for one garage at a time, so the car park is one
constexpr int kGameSlots = 20;  // the slots for cars the game has
// A sorted list of the slots something fits in: all the game's car slots among them? Then this adds ours, up to kSpots. out
// needs room for n + kSpots; the new length comes back, or 0 when ours are in already.
bool fitsCars(const uint32_t* list, int n);
int addSlots(const uint32_t* list, int n, uint32_t* out);
constexpr int garagesFor(int bays) { return (bays + kSpots - 1) / kSpots; }
constexpr int spotsIn(int garage, int bays) { return bays - garage * kSpots < kSpots ? bays - garage * kSpots : kSpots; }

// The game copies a garage's spots into lists with room for 15 and never checks, so ours go through it in parts.
// f(first, count) per part; it returns false to stop, and so does this.
constexpr int kRoom = 15;
template <class F> bool inParts(int points, int most, F f) {
    for (int i = 0; i < points; i += most)
        if (!f(i, points - i < most ? points - i : most)) return false;
    return true;
}
template <class F> bool inParts(int points, F f) { return inParts(points, kRoom, f); }

// To put a car away the game goes over all the garages and keeps the nearest free spot: one that beats the nearest so far.
// With show() in here our spot is the one it keeps, whatever it has seen already and whatever comes after.
constexpr float kNoSpotYet = 3.402823466e+38f;  // what the game starts with
template <class F> void winNearest(float* nearest, F show) {
    *nearest = kNoSpotYet;
    show();
    *nearest = -1;
}
// Only for our garages, and only when the game looks for the nearest spot: the others keep the game's own rule.
constexpr bool oursFirst(uint32_t id, uint32_t first, uint32_t count, bool nearest) { return nearest && id - first < count; }
bool holds(const uint32_t* list, uint32_t n, uint32_t first, uint32_t count);  // one of first, first + 1 ... in the list?

uint64_t checksum(const uint8_t* p, size_t n);  // FNV-1a

// May our rows go into a table of the game's now? At its known length at once. Longer means that another mod added rows: then
// only once it has stopped changing, as it could still be loading. After a refusal such a table is left alone for a while.
class Settled {
public:
    static constexpr uint64_t kCalm = 200, kPause = 1000;  // ms
    bool ask(uint64_t nowMs, uint64_t rows, int count, int known);
    void refused(uint64_t nowMs) { next_ = nowMs + kPause; }
private:
    uint64_t rows_ = 0, next_ = 0;
    int count_ = -1;
};

// Says yes once per loaded save, after the garage has been known and not owned for a while without a break:
// right after a load the game may not have read what the player owns yet.
class GrantGate {
public:
    void saveLoaded() { since_ = 0; done_ = false; }
    bool ask(uint64_t nowMs, bool playing, bool known, bool owned);
private:
    uint64_t since_ = 0;
    bool done_ = false;
};

}  // namespace rules
