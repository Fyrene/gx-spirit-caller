#include <stdlib.h>
#include "menu.h"
#include <nitro/g2.h>

typedef unsigned short u16;
typedef int s32;

extern void Ov002_GetDialogButtonSize(PcMenuButton *obj, s32 *a, s32 *b);
/* The current EUR table pairs the name with its palette directly. */
typedef struct { const char *name; int palette; } Ov002ButtonKind;
extern const Ov002ButtonKind gOv002_DialogButtonStyles[];

static inline int IsActive(PcMenuButton *obj) {
    if (obj->f0 != 0 && obj->state != 0)
        return 1;
    else
        return 0;
}
void Ov002_DrawDialogButton(PcMenuButton *obj) {
    int width, height;
    int frame, tile;
    char *base;
    int y, x;
    if (obj->f0 == 0 || obj->kind == 15)
        return;
    if ((unsigned)obj->kind > 17)
        abort();
    Ov002_GetDialogButtonSize(obj, &width, &height);
    if (IsActive(obj))
        frame = !(obj->state & 4);
    else
        frame = obj->f4;
    tile = (frame * ((width / 8 * height) / 8) + obj->offset / 64) |
           (gOv002_DialogButtonStyles[obj->kind].palette
            << 12);
    if (obj->kind >= 16)
        base = (char *)G2S_GetBG2ScrPtr();
    else
        base = (char *)G2S_GetBG3ScrPtr();
    for (y = 0; y < height / 8; y++) {
        for (x = 0; x < width / 8; x++) {
            int row = obj->y + y;
            int col = obj->x + x;
            ((u16 *)(base + (row << 6)))[col] = tile;
            tile++;
        }
    }
}

#include "game/scene2d.h"
#include <stdio.h>
extern char gOv002_DialogButtonPathFormat[];
/* The filename column starts one word before the palette column on
 * EUR. Use the typed table rather than subtracting from a host address. */
void Ov002_InitDialogButton(PcMenuButton *button, int x, int y, int kind, int tiles, int value) {
    if ((unsigned)kind > 17)
        abort();
    *button = (PcMenuButton){.f0 = 1, .kind = kind, .x = x, .y = y, .offset = tiles, .value = value};
    if (kind == 15)
        return;
    const char *suffix = gOv002_DialogButtonStyles[kind].name;
    char path[64];
    int n = snprintf(path, sizeof path, gOv002_DialogButtonPathFormat, suffix);
    if (n < 0 || (size_t)n >= sizeof path)
        abort();
    GraphicsLoadRequest b;
    GraphicsLoad_Init(&b);
    b.file = File_Load(path, 4, 0);
    b.layer = kind >= 16 ? 7 : 8;
    b.map = -1;
    b.tileOffset = tiles;
    b.paletteOffset = -1;
    GraphicsLoad_Run(&b);
    Memory_Free(b.file);
}
