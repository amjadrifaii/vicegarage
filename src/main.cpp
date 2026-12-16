// ViceGarage: a garage of your own in the game's own garage system. A ViceHook plugin (.asi).
#include <windows.h>
#include "game.h"
#include "property.h"

HMODULE g_module = nullptr;

namespace {

void scriptMain() {
    game::logf("loaded on game build %u, ViceHook 0x%06X", getGameVersion(), getHookVersion());
    if (getGameVersion() != 1794606036u) {
        showNotification("ViceGarage: this game build isn't supported (needs 1.0.2.1), so the garage is off");
        for (;;) WAIT(1000);
    }
    property::script();
}

}  // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    switch (reason) {
        case DLL_PROCESS_ATTACH:
            g_module = module;
            property::start(module);
            scriptRegister(module, scriptMain);
            break;
        case DLL_PROCESS_DETACH:
            scriptUnregister(module);
            break;
    }
    return TRUE;
}
