// What the player chose, the same for all saves: the order in which the lots get cars, and their prices. Kept in ViceGarage.ini beside the plugin.
#pragma once
#include <cstdint>
#include <string>

#include "lot_rules.h"

namespace lots {

constexpr uint32_t kMostDollars = 10000000;
struct Settings {
    Order order;
    uint32_t dollars[kLots];
};
Settings defaults();
Settings read(const std::string& text);  // a line that makes no sense counts as not there
std::string write(const Settings&);

}  // namespace lots

namespace settings {
void load(void* module);  // once, at the start
lots::Settings now();     // from any thread
void set(const lots::Settings&);
void save();              // when something changed. Touches the disk: from the mod's own thread only
}  // namespace settings
