/* EUR 020038c0, 020037d0, 02003a4c, 02003c68. The 32-entry cache
 * backs full-width glyphs when no full-width sheet is resident. */
#include "font.h"
#include "resources.h"
#include <nitro/fs.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern int File_Read(void *, void *, int);
static struct {
    u16 code, size;
    u8 data[128];
} cache[32];
static unsigned next;
const u8 *func_020038c0(int code, int size) {
    int len = size * size / 2, index;
    if (size < 8 || size > 16 || (size & 1))
        abort();
    if (code >= 0x889f) {
        u8 high = (u16)code >> 8;
        int gap = high >= 0xe0U ? 0x40 : 0;
        index = (high - 0x88 - gap) * 0xbc + ((u8)code + 0x170) - ((u8)code >> 7);
    } else
        index = ((u8)((u16)code >> 8) - 0x81) * 0xbc + ((u8)code - 0x40) - ((u8)code >> 7);
    for (int i = 0; i < 32; i++)
        if (cache[i].code == code && cache[i].size == size)
            return cache[i].data;
    unsigned i = next;
    next = (next + 1) % 32;
    _Alignas(8) u8 file[0x48];
    char path[32];
    snprintf(path, sizeof path, "font/fw_r%02d%02da.bin", size, size);
    FS_InitFile(file);
    if (!FS_OpenFile(file, path) || !FS_SeekFile(file, index * len, 0) ||
        File_Read(file, cache[i].data, len) != len || !FS_CloseFile(file)) {
        fprintf(stderr, "Glyph %04x unavailable in %s\n", code, path);
        abort();
    }
    cache[i].code = code;
    cache[i].size = size;
    return cache[i].data;
}
static const u8 *glyph(int code, int size) {
    if (!gTextSettings.language && code >= 128)
        return func_020038c0(code, size);
    if (size < 8 || size > 16 || (size & 1) || (unsigned)code > 255)
        abort();
    const u8 *base = gTextSettings.widths[size / 2 - 4];
    size_t len = size * size / 2, offset = 128 + len * code;
    if (!base || offset + len > duel_block_length(base))
        abort();
    return base + offset;
}
/* 02001f18 and 02002538 work on two or three neighbouring 4bpp tiles.
 * Copy exactly the row pitch, including at the last row of a glyph.
 * A 64-bit row keeps shifts by 32 well-defined on either host. */
static u32 pixels(u32 x) {
    x |= (x & 0x77777777) + 0x44444444;
    return (x & 0x88888888) >> 3;
}
static void blend(char *dst, u32 ink) {
    if (!ink)
        return;
    u32 old;
    memcpy(&old, dst, 4);
    u32 mask = ink | ((ink & 0x77777777) + 0x77777777);
    mask = ((mask & 0x88888888) >> 3) + 0x77777777;
    u32 result = ink | (old & (mask ^ 0x88888888));
    memcpy(dst, &result, 4);
}
static void draw_rows(TextState *t, const u8 *src, char *tiles, int x, int y, int size, int outline) {
    unsigned step = size / 2, shift = (x & 7) * 4;
    if (x < 0 || y < 0 || y + size > (int)t->height * 8)
        abort();
    for (int row = 0; row < size; ++row, ++y, src += step) {
        uint64_t data = 0;
        memcpy(&data, src, step);
        u32 a = data, b = data >> 32;
        if (outline) {
            a = pixels(a);
            b = pixels(b);
            b |= (a >> 28) | (a >> 24) | (b << 4) | (b << 8);
            a |= (a << 4) | (a << 8);
        }
        size_t index = ((y >> 3) * t->width + (x >> 3)) * 32 + (y & 7) * 4;
        uint64_t left = ((uint64_t)b << 32) | a;
        u32 words[3] = {(u32)(left << shift), (u32)(left >> (32 - shift)),
                        (u32)((uint64_t)b >> (32 - shift))};
        for (unsigned i = 0; i < 3; i++) {
            if (!words[i])
                continue;
            if (index + 32 * i + 4 > 32 * t->width * t->height)
                abort();
            blend(tiles + index + 32 * i, words[i]);
        }
    }
}
void Text_DrawGlyph(TextState *t, int code, char *out, int x, int y, int size) {
    draw_rows(t, glyph(code, size), out, x, y, size, 0);
}
void func_02003c68(TextState *t, int code, char *out, int x, int y, int size) {
    draw_rows(t, glyph(code, size), out, x, y, size, 1);
}
void Text_Draw(TextState *t, char *str, char *tiles, int x, int y, int size) {
    Text_Layout(t, str, tiles, x, y, size, Text_DrawGlyph);
}
void Text_DrawWithOutline(TextState *a0, char *a1, char *a2, int a3, int a4, int a5) {
    Text_SetPadding(a0, 2, 2);
    Text_Layout(a0, a1, a2, a3 - 1, a4 - 1, a5, func_02003c68);
    Text_SetPadding(a0, 2, 1);
    Text_Layout(a0, a1, a2, a3 - 1, a4, a5, func_02003c68);
    Text_SetPadding(a0, 2, 0);
    Text_Layout(a0, a1, a2, a3 - 1, a4 + 1, a5, func_02003c68);
    Text_SetPadding(a0, 1, 1);
    Text_Layout(a0, a1, a2, a3, a4, a5, Text_DrawGlyph);
}
