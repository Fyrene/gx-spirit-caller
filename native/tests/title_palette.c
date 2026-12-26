#include "game/ov018_core.h"
#include <stdio.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "title palette line %d\n", __LINE__); return 1; } } while (0)

int main(void) {
    u16 src[32], dark[32], bright[32], copy[32];
    unsigned hash = 2166136261u;
    for (int base = 0; base < 32768; base += 32) {
        for (int i = 0; i < 32; ++i) {
            int h, s, v;
            src[i] = base + i;
            Ov018_Rgb555ToHsv(src[i], &h, &s, &v);
            CHECK(h >= 0 && h < 360 && s >= 0 && s <= 255 && v >= 0 && v <= 248);
            if ((src[i] & 31) == ((src[i] >> 5) & 31) && (src[i] >> 10) == (src[i] & 31))
                CHECK(h == 0 && s == 0 && v == (i << 3));
            hash = (hash ^ (unsigned)(h | s << 9 | v << 17)) * 16777619u;
        }
        for (unsigned amount = 0; amount <= 255; amount += 51) {
            unsigned arg = amount << 16 | 32;
            Ov018_DarkenColours(src, dark, arg);
            Ov018_BrightenColours(src, bright, arg);
            memcpy(copy, src, sizeof copy);
            Ov018_DarkenColours(copy, copy, arg);
            CHECK(!memcmp(copy, dark, sizeof copy));
            memcpy(copy, src, sizeof copy);
            Ov018_BrightenColours(copy, copy, arg);
            CHECK(!memcmp(copy, bright, sizeof copy));
            for (int i = 0; i < 32; ++i) {
                CHECK(dark[i] < 32768 && bright[i] < 32768);
                CHECK(amount || dark[i] == bright[i]);
                hash = (hash ^ (dark[i] | (unsigned)bright[i] << 16)) * 16777619u;
            }
        }
    }
    for (int i = 0; i < LANGUAGES; ++i) {
        CHECK(gOv018_ContinueWidths[i] < gOv018_SelectedContinueWidths[i]);
        CHECK(gOv018_NewGameWidths[i] < gOv018_SelectedNewGameWidths[i]);
        CHECK(gOv018_SelectedContinueWidths[i] <= 256 && gOv018_SelectedNewGameWidths[i] <= 256);
    }
    /* Computed separately from the eight unmodified EUR units with
     * GCC and Zig CC. This is a C regression, not a DS frame oracle. */
    CHECK(hash == 0x897f192au);
    printf("title RGB555 and menu widths %08x\n", hash);
    return 0;
}
