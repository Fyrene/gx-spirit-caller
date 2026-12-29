#include "font.h"
#include "resources.h"
#include "card.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
TextState gTextState;
PcFont gTextSettings;
/* Text_LoadFontsTo borrows caller memory. Check each sheet against its
 * own length, including when several share one backing buffer. */
static struct { const u8 *start; size_t length; } borrowed[9][2];
size_t pc_font_bytes(const u8 *sheet) {
    for (unsigned i = 0; i < 9; ++i)
        for (unsigned j = 0; j < 2; ++j)
            if (borrowed[i][j].start == sheet)
                return borrowed[i][j].length;
    return duel_block_length(sheet);
}
void Text_FreeFonts(void) {
    duel_release_group(2);
    memset(borrowed, 0, sizeof borrowed);
    memset(gTextSettings.widths, 0, sizeof gTextSettings.widths);
    gTextSettings.lc = NULL;
    memset(gTextSettings.full, 0, sizeof gTextSettings.full);
    memset(gTextSettings.mono, 0, sizeof gTextSettings.mono);
}
/* EUR gFontFileNames. Each bit requests a pair of native pointers. */
static void load_fonts(int mask, int columns, unsigned char *memory, size_t capacity) {
    static const int sizes[] = {8,10,12,14,16,8,10,12,16};
    size_t used = 0;
    for (int i = 0; i < 9; ++i) {
        if (!(mask & (1 << i)))
            continue;
        int size = sizes[i];
        for (int full = 0; full < columns; ++full) {
            char path[32];
            u8 **slot;
            if (i < 5) {
                snprintf(path, sizeof path, "/font/fw_r%02d%02d%c.bin", size, size, full ? 'a' : 'l');
                slot = &(full ? gTextSettings.full : gTextSettings.widths)[i];
            } else {
                snprintf(path, sizeof path, "/LCFont/%s%02d.LZbin", full ? "LC" : "lc_latin", size);
                slot = &gTextSettings.mono[i - 5][full];
            }
            if (*slot)
                continue;
            if (!memory) {
                *slot = File_Load(path, 4, 2);
                continue;
            }
            const void *data = func_02006c0c(path, 4, 0);
            size_t bytes = data ? card_length(data) : 0;
            if (!bytes || used > capacity || bytes > capacity - used)
                abort();
            *slot = memcpy(memory + used, data, bytes);
            borrowed[i][full].start = *slot;
            borrowed[i][full].length = bytes;
            used = (used + bytes + 3u) & ~(size_t)3;
        }
    }
}
void Text_LoadFonts(int mask) {
    Text_FreeFonts();
    load_fonts(mask, 2, NULL, 0);
}
void Text_LoadFontsTo(int mask, char *memory, int size) {
    if (!memory || size <= 0 || ((uintptr_t)memory & 3))
        abort();
    load_fonts(mask, 2, (unsigned char *)memory, (size_t)size);
}
void Text_LoadSingleByteFonts(int mask) {
    Text_FreeFonts();
    load_fonts(mask, 1, NULL, 0);
}
void Text_LoadHalfWidthFonts(int mask) {
    Text_FreeFonts();
    for (int i = 0; i < 5; i++)
        if ((mask >> i) & 1) {
            int size = 8 + 2 * i;
            char path[32];
            snprintf(path, sizeof path, "/font/fw_r%02d%02dl.bin", size, size);
            gTextSettings.widths[i] = File_Load(path, 4, 2);
        }
    gTextSettings.lc = Memory_AllocForGroup(4096, 4, 2);
    void *tmp = File_Load("/LCFont/LC08.LZbin", 4, 2);
    if (duel_block_length(tmp) < 4096)
        abort();
    memcpy(gTextSettings.lc, tmp, 4096);
    Memory_FreeBlock(tmp);
}
void Text_InitArea(TextState *t, int width, int height) {
    *t = (TextState){.width = (u16)width, .height = (u16)height, .delay = 255, .colour = 15};
}
void Text_SetLanguage(int language) { gTextSettings.language = language > 0; }
void Text_SetOwnColours(TextState *t, u32 ink, u32 shadow) {
    t->colour = ink;
    t->shadow = shadow;
    gTextSettings.colour = ink;
    gTextSettings.shadow = shadow;
}
void Text_SetColours(u32 ink, u32 shadow) { Text_SetOwnColours(&gTextState, ink, shadow); }
void Text_SetPadding(TextState *t, unsigned x, unsigned y) {
    t->marginRight = x;
    t->marginBottom = y;
}
void Text_SetSpacing(TextState *t, int x, int y) {
    t->advance = x & 255;
    t->lineHeight = y & 255;
}
void Text_GetEndPoint(TextState *t, int *x, int *y) {
    *x = t->x;
    *y = t->y;
}
int Text_IsFinished(TextState *t) {
    char *s = t->rest;
    int active = 0;
    if (s != NULL) {
        active = *s != 0;
    }
    return active == 0;
}
u32 Text_IsFull(TextState *t) { return t->full; }
void Text_SetDelay(TextState *t, u32 delay) { t->delay = delay; }
void Text_Layout(TextState *t, const char *text, char *tiles, int x, int y, int size, PcDrawGlyph draw) {
    if (gTextSettings.language)
        Text_LayoutSingleByte(t, (char *)text, tiles, x, y, size, draw);
    else
        Text_LayoutMixedWidth(t, (signed char *)text, tiles, x, y, size, draw);
}
void Text_WriteMap(TextState *p, unsigned short *dst, int val, int shift) {
    unsigned int outer;
    unsigned int j;

    for (outer = 0; outer < p->height; outer++) {
        for (j = 0; j < p->width; j++) {
            *dst++ = (unsigned short)(val | ((u32)shift << 12));
            val++;
        }
        dst += 0x20 - p->width;
    }
}

/* Text_GetWidth.sp1p2 measures the normal layout with Text_SkipGlyph.
 * Advance and control codes are handled by the layout before this callback. */
static void Text_SkipGlyph(TextState *state, int code, char *tiles, int x, int y, int size) {
    (void)state;
    (void)code;
    (void)tiles;
    (void)x;
    (void)y;
    (void)size;
}

char *Text_GetRest(TextState *t) { return t->rest; }
void Text_Measure(TextState *t, char *text, int x, int y, int size) {
    Text_Layout(t, text, NULL, x, y, size, Text_SkipGlyph);
}

void Text_SetSpaceWidth(TextState *state, int width) {
    if (width < 0) {
        state->flags &= ~PC_TEXT_CUSTOM_SPACE;
        return;
    }
    state->space = width & 255;
    state->flags |= PC_TEXT_CUSTOM_SPACE;
}

int Text_GetWidthWithAdvance(char *text, int size, int step) {
    TextState state;
    Text_InitArea(&state, 32, 2);
    Text_SetSpacing(&state, step, 0);
    Text_Measure(&state, text, 0, 0, size);
    return state.x;
}

int Text_GetWidthWithSpaces(char *text, int size, int step) {
    TextState state;
    Text_InitArea(&state, 32, 2);
    Text_SetSpaceWidth(&state, step);
    Text_Measure(&state, text, 0, 0, size);
    return state.x;
}

int Text_GetWidth(const char *text, int size) {
    TextState state;
    Text_InitArea(&state, 128, 2);
    Text_Layout(&state, text, NULL, 0, 0, size, Text_SkipGlyph);
    return state.x;
}
