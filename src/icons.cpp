#include "icons.h"

#include <cstdint>
#include <cstring>

#include "game.h"
#include "host.h"
#include "lots.h"

namespace icons {
namespace {

// The game's styles for a garage on sale and for the player's own, and the picture both have.
constexpr uint32_t kForSale = 0xE87FC040, kOwned = 0x493FE1FE, kGarage = 0x79B23F08;

struct Made { int32_t id; lots::Icon icon; };
Made g_made[lots::kLots];

uint64_t two(float x, float y) {
    uint32_t a, b;
    memcpy(&a, &x, 4), memcpy(&b, &y, 4);
    return a | uint64_t(b) << 32;
}
bool exists(int32_t id) { return id && (host::native(0xBF7F4C4E327D05E8ull, {static_cast<uint32_t>(id)}) & 0xFF); }  // DOES_BLIP_EXIST

}  // namespace

void keep(int lot, lots::Icon icon) {
    Made& m = g_made[lot];
    const bool there = exists(m.id);
    if (there && m.icon == icon) return;
    if (there) {
        alignas(16) int32_t id[4] = {m.id};
        host::native(0xB8555AB50D3C3625ull, {reinterpret_cast<uint64_t>(id)});  // REMOVE_BLIP
    }
    m = {0, icon};
    if (icon == lots::Icon::none) return;
    const lots::Lot& l = lots::kAll[lot];
    m.id = static_cast<int32_t>(host::native(0x09692FFDAAB262ACull, {icon == lots::Icon::owned ? kOwned : kForSale, two(l.at.x, l.at.y), two(l.at.z, 0)}));  // BLIP_ADD_FOR_COORDS
    if (!m.id) return;
    const uint32_t id = static_cast<uint32_t>(m.id);
    host::native(0xF812ADA38B08B2CDull, {id, kGarage, 0});  // SET_BLIP_SPRITE
    host::native(0xDDBB343E2839E45Eull, {id, l.place});     // _BLIP_SET_TEXT_BY_HASH: the lot's name
}

}  // namespace icons
