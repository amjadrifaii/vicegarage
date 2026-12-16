#include "bays.h"

#include <algorithm>
#include <cmath>

namespace bays {
namespace {
constexpr float kJoin = 25;                         // spots this close belong to one car park
constexpr float kSide = 3, kBelow = 1, kAbove = 2;  // below: not down to the street or the floor beneath
}  // namespace

std::vector<Area> areas(const std::vector<Vec>& spots) {
    std::vector<Area> out;
    std::vector<bool> done(spots.size());
    for (size_t first = 0; first < spots.size(); first++) {
        if (done[first]) continue;
        done[first] = true;
        std::vector<size_t> group{first};
        Area a{spots[first], spots[first]};
        for (size_t g = 0; g < group.size(); g++) {
            const Vec at = spots[group[g]];
            a.lo = {std::min(a.lo.x, at.x), std::min(a.lo.y, at.y), std::min(a.lo.z, at.z)};
            a.hi = {std::max(a.hi.x, at.x), std::max(a.hi.y, at.y), std::max(a.hi.z, at.z)};
            for (size_t i = 0; i < spots.size(); i++)
                if (!done[i] && std::hypot(spots[i].x - at.x, spots[i].y - at.y) <= kJoin) done[i] = true, group.push_back(i);
        }
        out.push_back({{a.lo.x - kSide, a.lo.y - kSide, a.lo.z - kBelow}, {a.hi.x + kSide, a.hi.y + kSide, a.hi.z + kAbove}});
    }
    return out;
}

bool inside(const std::vector<Area>& areas, const Vec& p) {
    return std::any_of(areas.begin(), areas.end(), [&](const Area& a) {
        return p.x > a.lo.x && p.x < a.hi.x && p.y > a.lo.y && p.y < a.hi.y && p.z > a.lo.z && p.z < a.hi.z;
    });
}

}  // namespace bays
