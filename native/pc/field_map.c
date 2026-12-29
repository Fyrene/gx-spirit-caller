/* EUR 022aab4c. The map output used to overlap an int in the ARM
 * request. Keep its capacity with the host pointer instead. */
#include "graphics.h"
#include "field_draw.h"
#include <nitro/g2.h>
#include <stdio.h>
#include <stdlib.h>

extern void *gOv002_FieldFileNames[49];
extern char gOv002_DefaultFieldPathFormat[], gOv002_FieldSpellPathFormat[];

void Ov002_LoadFieldSpellBackground(char *self, int value) {
    (void)self;
    u16 buf[24 * 32];
    GraphicsLoadRequest d;
    char name[32];
    u16 *pixels = G2S_GetBG0ScrPtr();
    GraphicsLoad_Init(&d);
    int len;
    if (!value) {
        value = gSharedState.unkb84 % 49;
        len =
            snprintf(name, sizeof name, gOv002_DefaultFieldPathFormat, (const char *)gOv002_FieldFileNames[value]);
    } else
        len = snprintf(name, sizeof name, gOv002_FieldSpellPathFormat, value);
    if ((unsigned)len >= sizeof name)
        abort();
    d.file = File_Load(name, 4, 0);
    d.layer = 5;
    d.tileOffset = 0x9fc0;
    d.useExtendedPalette = 1;
    d.extendedSlot = 0;
    d.paletteOffset = 0xe00;
    if (!upload_text_map(&d, buf, 24 * 32)) {
        fprintf(stderr, "Unsupported field map %s\n", name);
        abort();
    }
    Memory_Free(d.file);
    int page = -(int)pc_field_layout();
    int dx = page % 2 * 3, dy = page / 2 * 2;
    for (int row = 6; row < 20; ++row)
        for (int col = 9; col < 26; ++col)
            pixels[dx + col + (row + dy) * 32] = buf[row * 32 + col];
}

/* EUR 022aa7b8. The two 32x24 maps rotate by two rows. Only the
 * foreground shifts horizontally, reading three zero cells at the end. */
#include <string.h>
extern u8 host_io[8192];
extern char gOv002_FieldBg1PathFormat[], gOv002_FieldLayerBPathFormat[], gOv002_TimeBasePathFormat[];
extern unsigned char data_ov002_022d016c[];
void Ov002_LoadDuelField(void *board) {
    unsigned page = pc_field_layout();
    const char *field = gOv002_FieldFileNames[gSharedState.unkb84 % 49];
    char name[32];
    GraphicsLoadRequest load;
    u16 cells[32 * 24 + 3] = {0};
    for (int layer = 1; layer >= 0; --layer) {
        u16 ctrl;
        memcpy(&ctrl, host_io + 0x1008 + layer * 2, 2);
        ctrl = (ctrl & 0x40) | 3 | (layer ? 0x1d80 : 0x1c80);
        memset(host_io + 0x1010 + layer * 4, 0, 4);
        memcpy(host_io + 0x1008 + layer * 2, &ctrl, 2);
        if ((unsigned)snprintf(name, sizeof name, layer ? gOv002_FieldBg1PathFormat : gOv002_FieldLayerBPathFormat,
                               field) >= sizeof name)
            abort();
        GraphicsLoad_Init(&load);
        load.file = File_Load(name, 4, 0);
        load.layer = 5 + layer;
        load.useExtendedPalette = 1;
        load.extendedSlot = layer;
        load.tileOffset = layer ? 0x27c0 : 0x77c0;
        load.paletteOffset = layer ? 0xa00 : 0xc00;
        if (!upload_text_map(&load, cells, 32 * 24)) {
            fprintf(stderr, "Invalid field layout %s\n", name);
            abort();
        }
        Memory_Free(load.file);
        u16 *target = layer ? G2S_GetBG1ScrPtr() : G2S_GetBG0ScrPtr();
        unsigned x = layer ? 0 : 3 * (page & 1);
        unsigned y = (page & 2) * 32;
        memcpy(target, cells + x + y, (768 - y) * 2);
        if (y)
            memcpy(target + 768 - y, cells + x, y * 2);
    }
    int spell;
    memcpy(&spell, data_ov002_022d016c + 0xdc, sizeof spell);
    Ov002_LoadFieldSpellBackground(board, spell);
    host_io[0x1001] |= 3;
    if ((unsigned)snprintf(name, sizeof name, gOv002_TimeBasePathFormat, (int)(page & 1)) >= sizeof name)
        abort();
    GraphicsLoad_Init(&load);
    load.file = File_Load(name, 4, 0);
    load.layer = 9;
    load.tileOffset = 0x8780;
    load.paletteOffset = 0x180;
    GraphicsLoad_Run(&load);
    Memory_Free(load.file);
}
