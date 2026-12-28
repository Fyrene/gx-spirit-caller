/* Compare every EUR overlay 6 glyph against a pixel-space reference, with
 * nonzero neighbours on every tile and all 64 possible sub-tile origins. */
#include "deck/game/ov006_core.h"
#include "card.h"
#include <stdio.h>
#include <limits.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"glyph:%d %s\n", __LINE__, #x); return 1; } } while (0)
_Static_assert(offsetof(TextState, rest) == 40 && offsetof(TextState, tiles) == 48 &&
               offsetof(TextState, draw) == 56 && sizeof(TextState) == 64, "native text pointers");

static unsigned word(const unsigned char *p) {
    unsigned v;
    memcpy(&v, p, 4);
    return v;
}

int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open_eur(argv[1]));
    enum { BASE = 0x021b2280 };
    unsigned code[7];
    char format[4];
    CHECK(card_overlay_data(6, 0x021b9dec-BASE, code, sizeof code));
    /* mov r0,r1 and ldr r1,literal before BL OS_SPrintf leave r2 intact. */
    CHECK(code[0] == 0xe92d4008 && code[1] == 0xe1a00001 && code[2] == 0xe59f1008 &&
          code[3] == 0xebfb5dd5 && code[6] == 0x021cbf24);
    CHECK(card_overlay_data(6, code[6]-BASE, format, 4) && !memcmp(format, "%d", 3));
    for (int i = -32768; i <= 32769; i++) {
        int n = i == 32768 ? INT_MIN : i == 32769 ? INT_MAX : i;
        char expected[24], actual[24];
        memset(actual, 0x5a, sizeof actual);
        memcpy(expected, actual, sizeof actual);
        snprintf(expected, sizeof expected, "%d", n);
        CHECK(Ov006_PrintNumber(NULL, actual, n) && !memcmp(expected, actual, sizeof actual));
    }
    Glyphs *g = &gOv006_Glyphs;
    CHECK(Ov006_LoadGlyphs(g));
    char rest[4], other[4];
    unsigned char actual[4*4*32], expected[sizeof actual];
    TextState text = {.width=4, .height=4, .x=3, .y=7, .advance=11, .lineHeight=13,
                      .space=23, .delay=12, .timer=17, .startX=31, .flags=0x456789,
                      .unk24=0x1234, .rest=rest, .tiles=other, .draw=Text_DrawOwn};
    CHECK(Ov006_SetGlyphTarget(g, &text, (char *)actual));
    CHECK(!memcmp(&g->text, &text, sizeof text) && g->tiles == (char *)actual);
    const int counts[] = {16,16,16,4,9};
    unsigned tests = 0;
    for (int set = 0; set < GLYPH_SETS; set++) {
        const unsigned char *file = g->files[set];
        CHECK(file && card_length(file) >= 88 && !memcmp(file+60, "BGDT", 4));
        unsigned n = word(file+72);
        CHECK(n <= 32 && word(file+84) == 32u*counts[set]);
        unsigned start = 88 + ((n + 3) & ~3u);
        CHECK(start + counts[set]*32u <= card_length(file));
        for (int tile = 0; tile < counts[set]; tile++)
        for (int y = 8; y < 16; y++)
        for (int x = 8; x < 16; x++)
        for (int colour = 0; colour < 16; colour++) {
            CHECK(Ov006_SetGlyphColour(g, colour));
            memset(actual, 0xa5, sizeof actual);
            memcpy(expected, actual, sizeof actual);
            for (int i = 0; i < 64; i++) {
                int value = file[start + 32*tile + i/2] >> (4*(i%2)) & 15;
                if (!value) continue;
                int u = x+i%8, v = y+i/8;
                int pixel = 64*(4*(v/8) + u/8) + 8*(v%8) + u%8;
                int shift = 4*(pixel%2);
                expected[pixel/2] = (expected[pixel/2] & ~(15 << shift)) |
                                    ((value == 15 ? colour : value) << shift);
            }
            CHECK(Ov006_DrawGlyph(g, set, tile, x, y));
            CHECK(!memcmp(expected, actual, sizeof actual));
            tests++;
        }
    }
    CHECK(Ov006_FreeGlyphs(g));
    printf("EUR editor: %u glyph renders, 65538 numbers, three text pointers\n", tests);
    return 0;
}
