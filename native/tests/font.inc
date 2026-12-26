#include "font.h"
#include "glyph.inc"
#include "indexed.inc"
typedef struct {
    int count, code[16], x[16], y[16], size[16];
} Letters;
static void letter(TextState *state, int code, char *buffer, int x, int y, int size) {
    Letters *out = (Letters *)buffer;
    int i = out->count++;
    if (i >= 16 || state != &gTextState)
        abort();
    out->code[i] = code;
    out->x[i] = x;
    out->y[i] = y;
    out->size[i] = size;
}
static int check_font(void) {
    CHECK(!duel_live_bytes(2));
    CHECK(!duel_try_load("/font/fw_r1616l.bin", 4, 2));
    Text_LoadHalfWidthFonts(15);
    CHECK(duel_block_length(gTextSettings.lc) == 4096);
    TextState *t = &gTextState;
    memset(t, 0xff, sizeof *t);
    Text_InitArea(t, 3, 2);
    CHECK(!t->draw && !t->tiles && !t->rest && t->delay == 255 && t->colour == 15);
    Text_SetColours(9, 3);
    CHECK(t->colour == 9 && t->shadow == 3 && gTextSettings.colour == 9 && gTextSettings.shadow == 3);
    u16 map[64] = {0};
    Text_WriteMap(t, map, 17, 5);
    CHECK(map[0] == 0x5011 && !map[3] && map[32] == 0x5014 && map[34] == 0x5016 && !map[35]);
    for (int lang = 0; lang < 2; lang++) {
        Text_SetLanguage(lang ? 3 : 0);
        CHECK(gTextSettings.language == lang);
        for (int i = 0; i < 4; ++i) {
            int size = 8 + 2 * i;
            CHECK(duel_block_length(gTextSettings.widths[i]) >= 128);
            Text_InitArea(t, 16, 8);
            Letters out = {0};
            char name[] = "AB\nC";
            Text_Layout(t, name, (char *)&out, 1, 2, size, letter);
            CHECK(out.count == 3 && out.code[0] == 'A' && out.code[1] == 'B' && out.code[2] == 'C');
            int width = gTextSettings.widths[i]['A' / 2] >> 4;
            CHECK(out.x[0] == 1 && out.x[1] == 1 + width && out.y[2] == 2 + size &&
                  out.size[1] == size);
            CHECK(Text_IsFinished(t) && !Text_IsFull(t));
            Text_InitArea(t, 16, 8);
            Text_SetDelay(t, 1);
            Text_SetSpacing(t, 0x105, 0x112);
            CHECK(t->advance == 5 && t->lineHeight == 18);
            out.count = 0;
            Text_Layout(t, name, (char *)&out, 1, 2, size, letter);
            CHECK(out.count == 1 && t->rest == name + 1 && !Text_IsFinished(t));
            Text_Layout(t, t->rest, (char *)&out, 1, 2, size, letter);
            CHECK(out.count == 2 && out.code[1] == 'B' && t->rest == name + 2);
            Text_InitArea(t, 16, 1);
            Text_SetPadding(t, 2, 2);
            out.count = 0;
            Text_Layout(t, name, (char *)&out, 1, 2, size, letter);
            CHECK(!out.count && Text_IsFull(t));
        }
    }
    CHECK(!check_glyph());
    CHECK(!check_indexed());
    Text_LoadHalfWidthFonts(0x26);
    CHECK(gTextSettings.widths[1] && gTextSettings.widths[2] && !gTextSettings.widths[4]);
    Text_LoadHalfWidthFonts(0x24);
    CHECK(!gTextSettings.widths[0] && !gTextSettings.widths[1] && gTextSettings.widths[2] &&
          !gTextSettings.widths[3]);
    Text_FreeFonts();
    CHECK(!duel_live_bytes(2) && !gTextSettings.lc);
    Text_InitArea(t, 0, 0);
    puts("EUR 4 font sizes, absent 16px, both layouts, glyph callbacks, wrapping and reset OK");
    return 0;
}
