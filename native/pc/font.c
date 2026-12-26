#include "font.h"
#include "resources.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
TextState gTextState;
PcFont gTextSettings;
void Text_FreeFonts(void) {
    duel_release_group(2);
    memset(gTextSettings.widths, 0, sizeof gTextSettings.widths);
    gTextSettings.lc = NULL;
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
    gTextSettings.lc = Task_PostLocked(4096, 4, 2);
    void *tmp = File_Load("/LCFont/LC08.LZbin", 4, 2);
    if (duel_block_length(tmp) < 4096)
        abort();
    memcpy(gTextSettings.lc, tmp, 4096);
    Task_InvokeLocked(tmp);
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
int Text_IsFinished(TextState *t) { return !t->rest || !*t->rest; }
u32 Text_IsFull(TextState *t) { return t->full; }
void Text_SetDelay(TextState *t, u32 delay) { t->delay = delay; }
void Text_Layout(TextState *t, char *text, char *tiles, int x, int y, int size, PcDrawGlyph draw) {
    if (gTextSettings.language)
        func_02003f70(t, text, tiles, x, y, size, draw);
    else
        func_020048c0(t, (signed char *)text, tiles, x, y, size, draw);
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

int Text_GetWidth(char *text, int size) {
    TextState state;
    Text_InitArea(&state, 128, 2);
    Text_Layout(&state, text, NULL, 0, 0, size, Text_SkipGlyph);
    return state.x;
}
