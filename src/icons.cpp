#include "icons.h"

#include <atomic>
#include <cstdint>
#include <cstring>

#include "game.h"
#include "host.h"
#include "lots.h"
#include "property_rules.h"
#include "rows.h"

namespace icons {
namespace {

// The game's styles for a garage on sale and for the player's own, and the picture both have.
constexpr uint32_t kForSale = 0xE87FC040, kOwned = 0x493FE1FE, kGarage = 0x79B23F08;

struct Made { std::atomic<int32_t> id; lots::Icon icon; };  // the id is read by the game's scripts too
Made g_made[lots::kLots];

uint64_t two(float x, float y) {
    uint32_t a, b;
    memcpy(&a, &x, 4), memcpy(&b, &y, 4);
    return a | uint64_t(b) << 32;
}
bool exists(int32_t id) { return id && (host::native(0xBF7F4C4E327D05E8ull, {static_cast<uint32_t>(id)}) & 0xFF); }  // DOES_BLIP_EXIST

// What the realty app asks for "Set destination" and "View on map": a place's icon, its position, and which place an icon is of.
// The game looks these up among its own places only.
struct Hook { uint32_t at, len; uint64_t sum; };
constexpr Hook kIconOf{0x3CE31F0, 14, 0x5A8443D29068FD4Eull}, kPositionOf{0x2F6A0D0, 15, 0x5CB4BEEB2A6B5657ull}, kPlaceOf{0x2F6A7C0, 16, 0xFBCC2E99239AE43Full};
int32_t (*o_iconOf)(uint32_t place, int32_t which);
float* (*o_positionOf)(float* out, uint32_t place, uint64_t, uint64_t);
void* (*o_placeOf)(uint32_t* out, int32_t icon, uint32_t* which, uint64_t);

int32_t hkIconOf(uint32_t place, int32_t which) {
    const int lot = lots::byPlace(place);
    return lot < 0 ? o_iconOf(place, which) : which ? 0 : g_made[lot].id.load();
}
float* hkPositionOf(float* out, uint32_t place, uint64_t a, uint64_t b) {
    float* r = o_positionOf(out, place, a, b);
    const int lot = lots::byPlace(place);
    if (lot < 0) return r;
    const auto& at = lots::kAll[lot].at;
    out[0] = at.x, out[1] = at.y, out[2] = at.z, out[3] = at.x;  // the game has x there once more
    return r;
}
void* hkPlaceOf(uint32_t* out, int32_t icon, uint32_t* which, uint64_t inner) {
    void* r = o_placeOf(out, icon, which, inner);
    if (icon > 0 && !*out)
        for (int i = 0; i < lots::kLots; i++)
            if (g_made[i].id == icon) *out = lots::kAll[i].place, *which = 0;
    return r;
}

}  // namespace

const char* answer(uint8_t* gameBase) {
    for (const Hook& h : {kIconOf, kPositionOf, kPlaceOf}) {
        uint8_t code[16];
        if (!rows::copy(code, gameBase + h.at, h.len) || rules::checksum(code, h.len) != h.sum) return "another mod uses the same game code";
    }
    const char* why = host::hook(kIconOf.at, reinterpret_cast<void*>(&hkIconOf), reinterpret_cast<void**>(&o_iconOf));
    if (!why) why = host::hook(kPositionOf.at, reinterpret_cast<void*>(&hkPositionOf), reinterpret_cast<void**>(&o_positionOf));
    return why ? why : host::hook(kPlaceOf.at, reinterpret_cast<void*>(&hkPlaceOf), reinterpret_cast<void**>(&o_placeOf));
}

void keep(int lot, lots::Icon icon) {
    Made& m = g_made[lot];
    const int32_t old = m.id;
    const bool there = exists(old);
    if (there && m.icon == icon) return;
    if (there) {
        m.id = 0;
        alignas(16) int32_t id[4] = {old};
        host::native(0xB8555AB50D3C3625ull, {reinterpret_cast<uint64_t>(id)});  // REMOVE_BLIP
    }
    m.id = 0, m.icon = icon;
    if (icon == lots::Icon::none) return;
    const lots::Lot& l = lots::kAll[lot];
    const int32_t made = static_cast<int32_t>(host::native(0x09692FFDAAB262ACull, {icon == lots::Icon::owned ? kOwned : kForSale, two(l.at.x, l.at.y), two(l.at.z, 0)}));  // BLIP_ADD_FOR_COORDS
    if (!made) return;
    const uint32_t id = static_cast<uint32_t>(made);
    host::native(0xF812ADA38B08B2CDull, {id, kGarage, 0});  // SET_BLIP_SPRITE
    host::native(0xDDBB343E2839E45Eull, {id, l.place});     // _BLIP_SET_TEXT_BY_HASH: the lot's name
    m.id = made;
}

}  // namespace icons
