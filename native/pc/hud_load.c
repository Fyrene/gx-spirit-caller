#include "life_hud.h"
#include "game/scene2d.h"
#include "resources.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern u8 host_io[8192];
extern int func_0208cf58(void), func_0208cf44(void);
extern int Link_GetKind(void);
extern void Layer_SetSpriteMapping(int, int);
extern void *GraphicsFile_GetSpriteTiles(void *);
extern char data_ov002_022cca7c[], data_ov002_022ccb38[], data_ov002_022ccb3c[];
extern char data_ov002_022ccb44[], data_ov002_022ccb64[], data_ov002_022ccb6c[];
typedef struct {
    const char *path;
    int offset;
} DuelPicture;
extern const DuelPicture data_ov002_022ca790[11];
int data_02191e30[2];

static const u8 *sprite_tiles(void *file, size_t bytes) {
    const u8 *tiles = GraphicsFile_GetSpriteTiles(file);
    size_t offset = (size_t)(tiles - (const u8 *)file), length = duel_block_length(file);
    if (offset > length || bytes > length - offset)
        abort();
    return tiles;
}
void func_ov002_022b31a4(PcLifeHud *self) {
    (void)self;
    int count = Link_GetKind() == 2 ? 11 : 10;
    for (int i = 0; i < count; i++) {
        const DuelPicture *picture = &data_ov002_022ca790[i];
        BackgroundLoad cfg;
        GraphicsLoad_Init(&cfg);
        cfg.file = File_Load(picture->path, 4, 0);
        cfg.layer = 4;
        cfg.tileOffset = picture->offset;
        cfg.paletteOffset = -(i > 0);
        GraphicsLoad_Run(&cfg);
        Task_Invoke(cfg.file);
    }
    if (gSharedState.duelType == 1 || gSharedState.duelType == 2) {
        void *file = File_Load(data_ov002_022cca7c, 4, 0);
        unsigned index = 3;
        if (gSharedState.duelType != 2)
            memcpy(&index, gSharedState.padb90, sizeof index);
        size_t at = (size_t)index * 256;
        GX_LoadOBJ(sprite_tiles(file, at + 256) + at, 0x3380, 256);
        Task_Invoke(file);
    }
}
void func_ov002_022b35d8(PcLifeHud *self, int kind, int unused) {
    (void)self;
    (void)unused;
    if (kind < 1 || kind > 3)
        abort();
    int puzzle = gSharedState.duelType == 3;
    const char *part = kind == 1               ? data_ov002_022ccb38
                       : (kind == 2 || puzzle) ? data_ov002_022ccb3c
                                               : data_ov002_022ccb64;
    char name[96];
    int n = snprintf(name, sizeof name, puzzle ? data_ov002_022ccb44 : data_ov002_022ccb6c, part);
    if (n < 0 || (size_t)n >= sizeof name)
        abort();
    void *file = File_Load(name, 4, 0);
    const u8 *src = sprite_tiles(file, 84 * 128);
    for (int y = 0; y < 12; y++)
        for (int x = 0; x < 7; x++)
            GX_LoadOBJ(src + (x * 12 + y) * 128, 0x4780 + (y * 7 + x) * 128, 128);
    Task_Invoke(file);
}

void func_ov002_022b303c(PcLifeHud *hud, int enabled) {
    volatile u32 *display = (volatile u32 *)host_io;
    hud->visible = enabled;
    hud->held = !gKeys.pressed;
    if (!hud->enabled)
        return;
    if (enabled) {
        *display &= ~0x1e00u;
        func_0208cf58();
        func_0208cf44();
        GX_SetBankForOBJ(0x60);
        *display = (*display & 0xffcfffef) | 0x10;
        Layer_SetSpriteMapping(4, 0);
        func_ov002_022b31a4(hud);
        func_ov002_022b32c8(hud, 0, hud->portrait[0]);
        func_ov002_022b32c8(hud, 1, hud->portrait[1]);
        func_ov002_022b3434(hud, hud->first);
        func_ov002_022b3448(hud, hud->second);
        if (hud->countdown)
            func_ov002_022b35d8(hud, gSharedState.duelResult, 1);
        *display |= 0x1000;
    } else {
        func_0208cf58();
        func_0208cf44();
        *display &= ~0xfe00u;
        *(volatile u16 *)(host_io + 0x50) = 0;
    }
}
void func_ov002_022b3020(PcLifeHud *hud, int enabled) {
    hud->enabled = enabled;
    if (enabled == 0) return;
    func_ov002_022b303c(hud, hud->visible);
}
