/* EUR 02003400/020035e8 select one-bit LC sheets, not the 4bpp fonts.
 * The two blitters spread bits MSB first, then widen outline rows by two.
 * Keep the shifts within a 64-bit row, including at tile boundaries. */
#include "font.h"
#include "resources.h"
#include <stdlib.h>

extern const u16 gTextNibblePixels[16];
static void mono(TextState *t, int code, char *tiles, int x, int y, int size, unsigned ink, int outline) {
    int group = size == 8 ? 0 : size == 10 ? 1 : size == 12 ? 2 : size == 16 ? 3 : -1;
    if (group < 0 || x < 0 || y < 0 || y + size > (int)t->height * 8)
        abort();
    int full = !gTextSettings.language && code >= 128;
    int index = full ? pc_glyph_index(code) : code;
    int step = 1 + (full && size != 8);
    const u8 *sheet = gTextSettings.mono[group][full];
    if (!sheet || index < 0 || ((size_t)index + 1) * step * size > pc_font_bytes(sheet))
        abort();
    const u8 *src = sheet + index * step * size;
    /* EUR 02002c80/02003038 write two tile words unless the glyph
     * crosses the boundary (or reaches it with the wider outline). */
    int width = size + (x & 7);
    unsigned limit = (x & ~7u) + ((outline ? width >= 16 : width > 16) ? 24 : 16);
    for (int row = 0; row < size; ++row) {
        uint64_t pixels = 0;
        for (int j = 0; j < step; ++j) {
            unsigned v = *src++;
            u32 expanded = gTextNibblePixels[v >> 4] | ((u32)gTextNibblePixels[v & 15] << 16);
            pixels |= (uint64_t)(expanded * ink) << (32 * j);
        }
        if (outline)
            pixels |= (pixels << 4) | (pixels << 8);
        unsigned py = y + row;
        for (unsigned px = x; pixels && px < limit; ++px, pixels >>= 4) {
            if (!(pixels & 15))
                continue;
            if (px >= 8u * t->width)
                abort();
            u8 *dst = (u8 *)tiles + 32 * ((py / 8) * t->width + px / 8) + py % 8 * 4 + px % 8 / 2;
            unsigned shift = 4 * (px & 1);
            *dst = (*dst & ~(15u << shift)) | ((pixels & 15) << shift);
        }
    }
}
static void border(TextState *t, int c, char *out, int x, int y, int size) {
    mono(t, c, out, x, y, size, gTextSettings.shadow, 1);
}
static void letter(TextState *t, int c, char *out, int x, int y, int size) {
    mono(t, c, out, x, y, size, gTextSettings.colour, 0);
}
void Text_DrawOwn(TextState *t, char *s, char *tiles, int x, int y, int size) {
    t->fixed = 1;
    gTextSettings.colour = t->colour;
    Text_Layout(t, s, tiles, x, y, size, letter);
}
/* Layout may update t->colour while parsing @0 through @9. Both
 * multi-pass routines snapshot the foreground before the first pass. */
void Text_DrawOwnWithOutline(TextState *t, char *s, char *tiles, int x, int y, int size) {
    const unsigned ink = t->colour;
    t->fixed = 1;
    gTextSettings.shadow = t->shadow;
    Text_SetPadding(t, 1, 2);
    Text_Layout(t, s, tiles, x - 1, y - 1, size, border);
    Text_SetPadding(t, 1, 1);
    Text_Layout(t, s, tiles, x - 1, y, size, border);
    Text_SetPadding(t, 2, 1);
    Text_Layout(t, s, tiles, x - 1, y + 1, size, border);
    gTextSettings.colour = ink;
    Text_SetPadding(t, 2, 2);
    Text_Layout(t, s, tiles, x, y, size, letter);
}

/* The EUR shadow flag selects the shadow even after an inline colour
 * command. Use the same LC glyph shape as the foreground. */
static void shadow_letter(TextState *t, int c, char *out, int x, int y, int size) {
    mono(t, c, out, x, y, size, gTextSettings.shadow, 0);
}
void Text_DrawOwnWithDropShadow(TextState *t, char *s, char *tiles, int x, int y, int size) {
    const unsigned ink = t->colour;
    t->fixed = 1;
    gTextSettings.shadow = t->shadow;
    Text_SetPadding(t, 0, 0);
    Text_Layout(t, s, tiles, x + 1, y + 1, size, shadow_letter);
    gTextSettings.colour = ink;
    Text_SetPadding(t, 1, 1);
    Text_Layout(t, s, tiles, x, y, size, letter);
}
