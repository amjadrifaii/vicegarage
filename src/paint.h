// Pixels: a stored picture made whole, and a star drawn on it. Points are red, green, blue, alpha, rows from the top.
#pragma once
#include <cstdint>

namespace paint {
// The format graphics cards know as BC1: 8 bytes for 4 x 4 points. w and h are multiples of 4.
void unpack(const uint8_t* stored, int w, int h, uint8_t* points);
// A white star on a round sign in the upper left corner of a square picture.
void star(uint8_t* points, int size);
}  // namespace paint
