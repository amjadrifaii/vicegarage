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
struct Point { float x, y; };
// Each number as one line that is drawn without lifting the pen, one unit high, around the middle.
constexpr Point kOne[] = {{-0.2f, -0.28f}, {0.06f, -0.5f}, {0.06f, 0.5f}};
constexpr Point kTwo[] = {{-0.29f, -0.22f}, {-0.23f, -0.4f}, {-0.08f, -0.5f}, {0.1f, -0.5f}, {0.25f, -0.4f}, {0.29f, -0.22f}, {0.2f, -0.02f}, {-0.29f, 0.5f}, {0.31f, 0.5f}};
constexpr Point kThree[] = {{-0.28f, -0.36f}, {-0.1f, -0.5f}, {0.1f, -0.5f}, {0.26f, -0.38f}, {0.26f, -0.18f}, {0.1f, -0.04f}, {-0.06f, -0.04f}, {0.1f, -0.04f}, {0.29f, 0.12f}, {0.29f, 0.34f}, {0.1f, 0.5f}, {-0.1f, 0.5f}, {-0.3f, 0.36f}};
constexpr Point kFour[] = {{0.14f, 0.5f}, {0.14f, -0.5f}, {-0.34f, 0.2f}, {0.34f, 0.2f}};

float away(float x, float y, Point a, Point b) {  // from the line between a and b
    const float dx = b.x - a.x, dy = b.y - a.y, t = std::clamp(((x - a.x) * dx + (y - a.y) * dy) / (dx * dx + dy * dy), 0.0f, 1.0f);
    return std::hypot(x - a.x - t * dx, y - a.y - t * dy);
}
void lay(uint8_t* p, const uint8_t (&colour)[3], float how) {
    how = std::clamp(how, 0.0f, 1.0f);
    for (int k = 0; k < 3; k++) p[k] = static_cast<uint8_t>(p[k] + (colour[k] - p[k]) * how + 0.5f);
}
}  // namespace

void number(uint8_t* points, int size, int n) {
    if (n < 1 || n > 4) return;
    const Point* const lines[] = {kOne, kTwo, kThree, kFour};
    constexpr int counts[] = {sizeof(kOne) / sizeof(Point), sizeof(kTwo) / sizeof(Point), sizeof(kThree) / sizeof(Point), sizeof(kFour) / sizeof(Point)};
    constexpr uint8_t kPink[3] = {226, 52, 120}, kWhite[3] = {255, 255, 255};  // the app's own colours
    const float middle = size * 0.14f, radius = size * 0.1f, ring = size * 0.012f, high = radius * 1.05f, pen = radius * 0.13f;
    const int end = std::min(size, static_cast<int>(middle + radius + ring) + 2);
    for (int y = 0; y < end; y++)
        for (int x = 0; x < end; x++) {
            const float dx = x + 0.5f - middle, dy = y + 0.5f - middle, from = std::hypot(dx, dy);
            uint8_t* p = points + (size_t{1} * y * size + x) * 4;
            lay(p, kWhite, radius + ring - from + 0.5f);
            lay(p, kPink, radius - from + 0.5f);
            float near_ = 1e9f;
            for (int i = 0; i + 1 < counts[n - 1]; i++) near_ = std::min(near_, away(dx / high, dy / high, lines[n - 1][i], lines[n - 1][i + 1]) * high);
            if (from < radius) lay(p, kWhite, pen - near_ + 0.5f);
        }
}

}  // namespace paint
