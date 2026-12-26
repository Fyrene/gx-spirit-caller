#include <stdlib.h>
#include "menu.h"
#include <nitro/g2.h>

typedef unsigned short u16;
typedef int s32;

extern void func_ov002_0229f2f8(PcMenuButton *obj, s32 *a, s32 *b);
typedef struct {
    int palette;
    const char *name;
} ButtonKind;
typedef struct {
    ButtonKind kinds[17];
    int last;
} ButtonKinds;
extern const ButtonKinds data_ov002_022ca3dc;

static inline int IsActive(PcMenuButton *obj) {
    if (obj->f0 != 0 && obj->state != 0)
        return 1;
    else
        return 0;
}
void func_ov002_0229f41c(PcMenuButton *obj) {
    int width, height;
    int frame, tile;
    char *base;
    int y, x;
    if (obj->f0 == 0 || obj->kind == 15)
        return;
    if ((unsigned)obj->kind > 17)
        abort();
    func_ov002_0229f2f8(obj, &width, &height);
    if (IsActive(obj))
        frame = !(obj->state & 4);
    else
        frame = obj->f4;
    tile = (frame * ((width / 8 * height) / 8) + obj->offset / 64) |
           ((obj->kind == 17 ? data_ov002_022ca3dc.last : data_ov002_022ca3dc.kinds[obj->kind].palette)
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
extern char data_ov002_022cba58[], data_ov002_022cbb58[];
/* The filename column starts one word before the palette column on
 * EUR. Use the typed table rather than subtracting from a host address. */
void func_ov002_0229f088(PcMenuButton *button, int x, int y, int kind, int tiles, int value) {
    if ((unsigned)kind > 17)
        abort();
    *button = (PcMenuButton){.f0 = 1, .kind = kind, .x = x, .y = y, .offset = tiles, .value = value};
    if (kind == 15)
        return;
    const char *suffix = kind ? data_ov002_022ca3dc.kinds[kind - 1].name : data_ov002_022cba58;
    char path[64];
    int n = snprintf(path, sizeof path, data_ov002_022cbb58, suffix);
    if (n < 0 || (size_t)n >= sizeof path)
        abort();
    BackgroundLoad b;
    GraphicsLoad_Init(&b);
    b.file = File_Load(path, 4, 0);
    b.layer = kind >= 16 ? 7 : 8;
    b.map = -1;
    b.tileOffset = tiles;
    b.paletteOffset = -1;
    GraphicsLoad_Run(&b);
    Task_Invoke(b.file);
}
