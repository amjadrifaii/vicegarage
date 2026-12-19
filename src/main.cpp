// ViceGarage: a garage of your own in the game's own garage system. A VISE plugin (entry.h).
#include "entry.h"
#include "game.h"
#include "host.h"
#include "property.h"

namespace {

constexpr char kVersion[] = "0.3.0-dev";

const char* start() {
    if (!property::supported()) return "this game build isn't supported (1.0.2.1 is needed)";
    return property::start() ? nullptr : "its thread could not be started";
}

void script() {
    game::logf("%s loaded on game build %u", kVersion, host::gameBuild());
    property::script();
}

}  // namespace

const entry::Mod entry::mod{"ViceGarage", kVersion, start, property::stop, script};
