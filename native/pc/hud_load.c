#include "life_hud.h"
#include "game/scene2d.h"
#include "resources.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern u8 host_io[8192];
extern int Vram_ResetBgBanks(void), Vram_ResetObjBanks(void);
extern int Link_GetKind(void);
extern void Layer_SetSpriteMapping(int, int);
extern void *GraphicsFile_GetSpriteTiles(void *);
extern char gOv002_DuelStatusSpriteSheetPath[], gOv002_ResultBannerSuffix1[], gOv002_ResultBannerSuffix2[];
extern char gOv002_PuzzleResultPathFormat[], gOv002_ResultDrawSuffix[], gOv002_MatchResultPathFormat[];
typedef struct {
    const char *path;
    int offset;
} DuelPicture;
extern const DuelPicture gOv002_DuelStatusPictures[11];
int gLayerSpriteMappings[2];

static const u8 *sprite_tiles(void *file, size_t bytes) {
    const u8 *tiles = GraphicsFile_GetSpriteTiles(file);
    size_t offset = (size_t)(tiles - (const u8 *)file), length = duel_block_length(file);
    if (offset > length || bytes > length - offset)
        abort();
    return tiles;
}
void Ov002_LoadDuelStatusSprites(PcLifeHud *self) {
    (void)self;
    int count = Link_GetKind() == 2 ? 11 : 10;
    for (int i = 0; i < count; i++) {
        const DuelPicture *picture = &gOv002_DuelStatusPictures[i];
        GraphicsLoadRequest cfg;
        GraphicsLoad_Init(&cfg);
        cfg.file = File_Load(picture->path, 4, 0);
        cfg.layer = 4;
        cfg.tileOffset = picture->offset;
        cfg.paletteOffset = -(i > 0);
        GraphicsLoad_Run(&cfg);
        Memory_Free(cfg.file);
    }
    if (gSharedState.duelType == 1 || gSharedState.duelType == 2) {
        void *file = File_Load(gOv002_DuelStatusSpriteSheetPath, 4, 0);
        unsigned index = 3;
        if (gSharedState.duelType != 2)
            memcpy(&index, &gSharedState.gameNumber, sizeof index);
        size_t at = (size_t)index * 256;
        GX_LoadOBJ(sprite_tiles(file, at + 256) + at, 0x3380, 256);
        Memory_Free(file);
    }
}
void Ov002_LoadResultBanner(PcLifeHud *self, int kind, int unused) {
    (void)self;
    (void)unused;
    if (kind < 1 || kind > 3)
        abort();
    int puzzle = gSharedState.duelType == 3;
    const char *part = kind == 1               ? gOv002_ResultBannerSuffix1
                       : (kind == 2 || puzzle) ? gOv002_ResultBannerSuffix2
                                               : gOv002_ResultDrawSuffix;
    char name[96];
    int n = snprintf(name, sizeof name, puzzle ? gOv002_PuzzleResultPathFormat : gOv002_MatchResultPathFormat, part);
    if (n < 0 || (size_t)n >= sizeof name)
        abort();
    void *file = File_Load(name, 4, 0);
    const u8 *src = sprite_tiles(file, 84 * 128);
    for (int y = 0; y < 12; y++)
        for (int x = 0; x < 7; x++)
            GX_LoadOBJ(src + (x * 12 + y) * 128, 0x4780 + (y * 7 + x) * 128, 128);
    Memory_Free(file);
}

void Ov002_SetDuelStatusVisible(PcLifeHud *hud, int enabled) {
    volatile u32 *display = (volatile u32 *)host_io;
    hud->visible = enabled;
    hud->held = !gKeys.held;
    if (!hud->enabled)
        return;
    if (enabled) {
        *display &= ~0x1e00u;
        Vram_ResetBgBanks();
        Vram_ResetObjBanks();
        GX_SetBankForOBJ(0x60);
        *display = (*display & 0xffcfffef) | 0x10;
        Layer_SetSpriteMapping(4, 0);
        Ov002_LoadDuelStatusSprites(hud);
        Ov002_LoadDuelistPortrait(hud, 0, hud->portrait[0]);
        Ov002_LoadDuelistPortrait(hud, 1, hud->portrait[1]);
        Ov002_UpdateTurnPlayerStub(hud, hud->first);
        Ov002_LoadStatusPhase(hud, hud->second);
        if (hud->countdown)
            Ov002_LoadResultBanner(hud, gSharedState.duelResult, 1);
        *display |= 0x1000;
    } else {
        Vram_ResetBgBanks();
        Vram_ResetObjBanks();
        *display &= ~0xfe00u;
        *(volatile u16 *)(host_io + 0x50) = 0;
    }
}
void Ov002_EnableDuelStatus(PcLifeHud *hud, int enabled) {
    hud->enabled = enabled;
    if (enabled == 0) return;
    Ov002_SetDuelStatusVisible(hud, hud->visible);
}
