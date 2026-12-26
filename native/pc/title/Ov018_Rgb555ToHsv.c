#include "game/ov018_core.h"

/* Hue in degrees, 0 to 359; saturation and value 0 to 255. */
void Ov018_Rgb555ToHsv(int rgb555, int *hue, int *saturation, int *value) {
    int r = (rgb555 & 0x1f) << 3;
    int g = (rgb555 & 0x3e0) >> 2;
    int b = (rgb555 & 0x7c00) >> 7;
    int min, range, s, h;

    *value = (((r > g) ? r : g) > b) ? ((r > g) ? r : g) : b;

    min = (((r > g) ? g : r) > b) ? b : ((r > g) ? g : r);

    range = *value - min;
    s = (*value == 0) ? 0 : range * 255 / *value;
    *saturation = s;

    h = 0;
    if (*saturation != 0) {
        /* 0x100 is one sixth of the circle. Differences can be negative,
         * so use multiplication instead of undefined signed left shifts. */
        if (r == *value) {
            h = (g - b) * 256 / range;
        } else if (g == *value) {
            h = (b - r) * 256 / range + 0x200;
        } else if (b == *value) {
            h = (r - g) * 256 / range + 0x400;
        }
        h = (h * 60) >> 8;
        if (h < 0) {
            h += 360;
        }
    }
    *hue = h;
}
