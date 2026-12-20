#include "paint.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace paint {

void unpack(const uint8_t* stored, int w, int h, uint8_t* points) {
    for (int y = 0; y < h; y += 4)
        for (int x = 0; x < w; x += 4, stored += 8) {
            uint16_t c[2];
            uint32_t which;
            memcpy(c, stored, 4), memcpy(&which, stored + 4, 4);
            int mix[4][3];
            for (int i = 0; i < 2; i++) {
                const int r = c[i] >> 11, g = c[i] >> 5 & 63, b = c[i] & 31;
                mix[i][0] = r << 3 | r >> 2, mix[i][1] = g << 2 | g >> 4, mix[i][2] = b << 3 | b >> 2;
            }
            for (int k = 0; k < 3; k++) {
                const bool four = c[0] > c[1];
                mix[2][k] = four ? (2 * mix[0][k] + mix[1][k]) / 3 : (mix[0][k] + mix[1][k]) / 2;
                mix[3][k] = four ? (mix[0][k] + 2 * mix[1][k]) / 3 : 0;
            }
            for (int i = 0; i < 16; i++, which >>= 2) {
                uint8_t* p = points + (size_t{1} * (y + i / 4) * w + x + i % 4) * 4;
                for (int k = 0; k < 3; k++) p[k] = static_cast<uint8_t>(mix[which & 3][k]);
                p[3] = 255;
            }
        }
}

namespace {
// How far x, y is inside a star around 0, 0 whose points are 1 away, one of them up. Negative: outside.
float inStar(float x, float y) {
    constexpr float kTurn = 3.14159265f / 5;
    const float from = std::hypot(x, y);
    float a = std::fmod(std::atan2(std::abs(x), -y), 2 * kTurn);  // all ten half points are alike: seen from the nearest one
    if (a > kTurn) a = 2 * kTurn - a;
    const float px = from * std::cos(a), py = from * std::sin(a);
    constexpr float kIn = 0.46f;  // how far in it goes between two points
    const float ex = kIn * std::cos(kTurn) - 1, ey = kIn * std::sin(kTurn);
    return (ey * (1 - px) + ex * py) / std::hypot(ex, ey);
}
void lay(uint8_t* p, const uint8_t (&colour)[3], float how) {
    how = std::clamp(how, 0.0f, 1.0f);
    for (int k = 0; k < 3; k++) p[k] = static_cast<uint8_t>(p[k] + (colour[k] - p[k]) * how + 0.5f);
}
}  // namespace

void star(uint8_t* points, int size) {
    constexpr uint8_t kPink[3] = {226, 52, 120}, kWhite[3] = {255, 255, 255};  // the app's own colours
    const float middle = std::round(size * 0.14f), radius = size * 0.1f, ring = size * 0.012f, tip = radius * 0.72f;
    const int end = std::min(size, static_cast<int>(middle + radius + ring) + 2);
    for (int y = 0; y < end; y++)
        for (int x = 0; x < end; x++) {
            const float dx = x + 0.5f - middle, dy = y + 0.5f - middle, from = std::hypot(dx, dy);
            uint8_t* p = points + (size_t{1} * y * size + x) * 4;
            lay(p, kWhite, radius + ring - from + 0.5f);
            lay(p, kPink, radius - from + 0.5f);
            lay(p, kWhite, inStar(dx / tip, (dy - radius * 0.04f) / tip) * tip + 0.5f);
        }
}

}  // namespace paint
