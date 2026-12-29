/* 022b3448. EUR phase_stand and phase_battle paths need more than the
 * original 32 bytes including the terminator. Both sprite sources use
 * the same graphics loader as the other scenes. */
#include "game/scene2d.h"
#include <stdio.h>
#include <stdlib.h>

#include "phase_names.h"
#include "life_hud.h"
extern int gOv002_DuelInfo[];
extern char gOv002_StatusPhasePathFormat[], gOv002_SmallPhasePathFormat[];
extern void *duel_file_load(const char *, int, int);
extern void duel_free(void *);
extern void *GraphicsFile_GetSpriteTiles(void *);

void Ov002_LoadStatusPhase(PcLifeHud *hud, int kind)
{
    if (!hud->visible || hud->first < 0 || kind == 7) return;
    if ((unsigned)kind >= 6) abort();

    GraphicsLoadRequest cfg;
    GraphicsLoad_Init(&cfg);
    char path[96];
    int n = snprintf(path, sizeof path, gOv002_StatusPhasePathFormat, gOv002_StatusPhaseNames.v[kind],
                     hud->first == (gOv002_DuelInfo[1] ^ 1));
    if (n < 0 || (size_t)n >= sizeof path) abort();
    cfg.file = duel_file_load(path, 4, 0);
    cfg.layer = 4;
    cfg.tileOffset = 0x2e80;
    cfg.paletteOffset = -1;
    GraphicsLoad_Run(&cfg);
    duel_free(cfg.file);

    n = snprintf(path, sizeof path, gOv002_SmallPhasePathFormat, gOv002_PhaseLabelNames.v[kind]);
    if (n < 0 || (size_t)n >= sizeof path) abort();
    cfg.file = duel_file_load(path, 4, 0);
    const unsigned char *src = GraphicsFile_GetSpriteTiles(cfg.file);
    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 2; ++x) {
            GX_LoadOBJ(src + (x * 5 + y) * 128, 0x2980 + (y * 2 + x) * 128, 128);
        }
    }
    duel_free(cfg.file);
}
