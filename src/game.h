// Logging, with the mod's name in front.
#pragma once
#include <cstdarg>
#include <cstdio>
#include "natives.h"

namespace game {

inline void logf(const char* fmt, ...) {
    char buf[512] = "ViceGarage: ";
    va_list a;
    va_start(a, fmt);
    vsnprintf(buf + 12, sizeof(buf) - 12, fmt, a);
    va_end(a);
    logLine(buf);
}

}  // namespace game
