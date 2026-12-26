/* 022b3448. EUR phase_stand and phase_battle paths need more than the
 * original 32 bytes including the terminator. Both sprite sources use
 * the same graphics loader as the other scenes. */
#include "game/scene2d.h"
#include <stdio.h>
#include <stdlib.h>

#include "phase_names.h"
#include "life_hud.h"
extern int data_ov002_022cd73c[];
extern char data_ov002_022ccaf8[], data_ov002_022ccb18[];
extern void *duel_file_load(const char *, int, int);
extern void duel_free(void *);
extern void *GraphicsFile_GetSpriteTiles(void *);

void func_ov002_022b3448(PcLifeHud *hud, int kind)
{
    if (!hud->visible || hud->first < 0 || kind == 7) return;
    if ((unsigned)kind >= 6) abort();

    BackgroundLoad cfg;
    GraphicsLoad_Init(&cfg);
    char path[96];
    int n = snprintf(path, sizeof path, data_ov002_022ccaf8, data_ov002_022ca778.v[kind],
                     hud->first == (data_ov002_022cd73c[1] ^ 1));
    if (n < 0 || (size_t)n >= sizeof path) abort();
    cfg.file = duel_file_load(path, 4, 0);
    cfg.layer = 4;
    cfg.tileOffset = 0x2e80;
    cfg.paletteOffset = -1;
    GraphicsLoad_Run(&cfg);
    duel_free(cfg.file);

    n = snprintf(path, sizeof path, data_ov002_022ccb18, data_ov002_022ca760.v[kind]);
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
