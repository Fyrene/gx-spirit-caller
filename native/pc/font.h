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
void Text_Layout(TextState *, char *, char *, int, int, int, PcDrawGlyph);
void func_02003f70(TextState *, char *, char *, int, int, int, PcDrawGlyph);
void func_020048c0(TextState *, signed char *, char *, int, int, int, PcDrawGlyph);
#define PC_TEXT_CUSTOM_SPACE (1u << 24)
void Text_DrawGlyph(TextState *, int, char *, int, int, int);
void func_02003c68(TextState *, int, char *, int, int, int);
const u8 *func_020038c0(int code, int size);
void func_02005188(TextState *,char *,char *,int,int,int);
void func_020051cc(TextState *,char *,char *,int,int,int);
char *Text_GetRest(TextState *);
void Text_Measure(TextState *, char *, int, int, int);
void Text_DrawWithDropShadow(TextState *, char *, unsigned char *, int, int, int);
void func_02005210(TextState *, char *, char *, int, int, int);
