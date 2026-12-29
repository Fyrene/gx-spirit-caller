#pragma once
#include "game/scene2d.h"
#include <stddef.h>
size_t pc_font_bytes(const u8 *sheet);
/* TextState already contains the three native pointers. Keep the settings
 * before it and the font array after it as independent storage. */
typedef struct {
    int language;
    u32 shadow, colour;
    u8 *widths[5], *lc;
    u8 *full[5], *mono[4][2];
} PcFont;
extern PcFont gTextSettings;
int pc_glyph_index(int code);
typedef void (*PcDrawGlyph)(TextState *, int, char *, int, int, int);
void Text_SetPadding(TextState *, unsigned, unsigned);
void Text_Layout(TextState *, const char *, char *, int, int, int, PcDrawGlyph);
void Text_LayoutSingleByte(TextState *, char *, char *, int, int, int, PcDrawGlyph);
void Text_LayoutMixedWidth(TextState *, signed char *, char *, int, int, int, PcDrawGlyph);
#define PC_TEXT_CUSTOM_SPACE (1u << 24)
void Text_DrawGlyph(TextState *, int, char *, int, int, int);
void Text_DrawOutlineGlyph(TextState *, int, char *, int, int, int);
const u8 *Text_GetFullWidthGlyph(int code, int size);
void Text_Draw8bppWithPalette(TextState *,char *,char *,int,int,int);
void Text_DrawMixed8bppWithPalette(TextState *,char *,char *,int,int,int);
char *Text_GetRest(TextState *);
void Text_Measure(TextState *, char *, int, int, int);
void Text_DrawWithDropShadow(TextState *, char *, void *, int, int, int);
void Text_Draw8bpp(TextState *, char *, char *, int, int, int);
