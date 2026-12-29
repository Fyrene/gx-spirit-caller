#include "font.h"
#include "card_text.h"
extern char *Card_GetName(int id);
#include <stdlib.h>
#include <string.h>
extern void *func_0201d530(int), *func_0201d4b4(int);
extern const u16 gTextNibblePixels[16];
static inline int glyphOffset(int code, int firstLead, int offset) {
    int lead = (u8)((u16)code >> 8);
    int trail = (u8)code;

    return (lead - firstLead) * 188 + (trail + offset) - (trail >> 7);
}

int pc_glyph_index(int code) {
    if (code < 0x8840) {
        return glyphOffset(code, 0x81, -0x40);
    } else if (code < 0x989f) {
        return glyphOffset(code, 0x88, 0x252);
    } else if (code < 0xe040) {
        return glyphOffset(code, 0x98, 0xde7);
    } else {
        return glyphOffset(code, 0xe0, 0x13c7);
    }
}

/* The half-width font loader also retains the first 4096 bytes of LC08
 * for ruby. Other monochrome sheets require the full font loader. */
static void ruby_glyph(TextState *t, int code, char *tiles, int x, int y, int size) {
    int index = pc_glyph_index(code);
    if (size != 8 || gTextSettings.language || code < 0x80 || !gTextSettings.lc ||
        (unsigned)index >= 512 || x < 0 || y < 0 || x + 8 > (int)t->width * 8 ||
        y + 8 > (int)t->height * 8)
        abort();
    const u8 *src = gTextSettings.lc + index * 8;
    for (int row = 0; row < 8; row++) {
        unsigned v = src[row];
        u32 ink = (gTextNibblePixels[v >> 4] | ((u32)gTextNibblePixels[v & 15] << 16)) * gTextSettings.colour;
        for (int col = 0; col < 8; col++, ink >>= 4) {
            if (!(ink & 15))
                continue;
            unsigned px = x + col, py = y + row;
            u8 *dst = (u8 *)tiles + 32 * ((py / 8) * t->width + px / 8) + (py % 8) * 4 + (px % 8) / 2;
            unsigned shift = 4 * (px % 2);
            *dst = (*dst & ~(15u << shift)) | ((ink & 15) << shift);
        }
    }
}
static void draw_ruby(TextState *t, char *text, char *tiles, int x, int y, int size) {
    gTextSettings.colour = t->colour;
    t->fixed = 1;
    Text_Layout(t, text, tiles, x, y, size, ruby_glyph);
}
void Text_DrawWithRuby(signed char *p, char *a, int x, int y, int spacing) {
    while (*p) {
        if (*p == '$' && p[1] == 'R') {
            int m = 0;
            int n = 0;
            signed char *base;
            signed char *ruby;
            int rw;
            int width;
            int bw;
            p += 2;
            base = p;
            while (*p != '(') {
                if (!p[0] || !p[1])
                    abort();
                p += 2;
                ++n;
            }
            *p++ = 0;
            ruby = p;
            while (*p != ')') {
                if (!p[0] || !p[1])
                    abort();
                p += 2;
                ++m;
            }
            *p++ = 0;
            bw = spacing * n;
            width = bw < m * 8 ? m * 8 : bw;
            rw = m * 8;
            Text_DrawWithOutline(&gTextState, (char *)base, a, x + (width - bw) / 2, y + 8, spacing);
            Text_SetColours(15, 0);
            draw_ruby(&gTextState, (char *)ruby, a, x + (width - rw) / 2, y, 8);
            x += width;
        } else {
            signed char *base = p;
            if (*p == 36)
                abort();
            int ch;
            while ((ch = *p) != 0 && ch != '$') {
                p += (ch < 0 ? 1 : 0) + 1;
            }
            *p = 0;
            Text_DrawWithOutline(&gTextState, (char *)base, a, x, y + 8, spacing);
            x = gTextState.x;
            *p = ch;
        }
    }
}
void CardText_DrawName(void) {
    unsigned short tiles[3][32];
    char *base;
    int n;
    int y;
    int x;
    base = func_0201d530(gCardText.background);
    memset(func_0201d4b4(gCardText.background), 0, 0xc0);
    memset((base + 0x220), 0, 0x1800);
    Text_InitArea(&gTextState, 0x40, 3);
    if (gSave.language == 0) {
        Text_DrawWithRuby((signed char *)Card_GetRubyName(gCardText.id), base + 0x220, 1, 1, 12);
    } else {
        Text_DrawWithOutline(&gTextState, (char *)Card_GetName(gCardText.id), base + 0x220, 1, 6, 12);
    }
    gCardText.width = (gTextState.x + 6) & ~7;
    n = 0;
    if (gCardText.width <= gCardText.start) {
        n = ((gCardText.start - gCardText.width) / 8) / 2;
    }
    for (y = 0; y < 3; y++) {
        for (x = 0; x < 32; x++) {
            unsigned short tile;
            if (x < n)
                tile = 0;
            else
                tile = 17 + y * 64 + (x - n);
            tiles[y][x] = tile;
        }
    }
    memcpy(func_0201d4b4(gCardText.background), tiles, sizeof tiles);
    gCardText.end = 0;
}
