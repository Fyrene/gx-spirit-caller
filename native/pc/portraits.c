#include "life_hud.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <stdlib.h>

extern int story_file_exists(const char *);
extern int gOv002_DuelInfo[];
/* 022cc92c is three scalar %c arguments, not a pointer table. */
extern const int gOv002_PortraitExpressionLetters[3];
extern char gOv002_LooksPortraitPathFormat[], gOv002_DuelistPortraitPathFormat[], gOv002_FallbackPortraitPath[];

void Ov002_LoadDuelistPortrait(PcLifeHud *hud, int side, int kind) {
    if ((unsigned)side > 1 || (unsigned)kind >= 3)
        abort();
    hud->portrait[side] = kind;
    if (!hud->visible)
        return;
    int id = hud->character[side];
    const char *pattern = gOv002_DuelistPortraitPathFormat;
    if (!id) {
        u32 looks = side == (gOv002_DuelInfo[1] ^ 1) ? gSharedState.opponentLooks : gSave.looks;
        id = (((int)(looks >> 5) & 31) - 1) * 10 + (int)(looks & 31);
        pattern = gOv002_LooksPortraitPathFormat;
    }
    char name[96];
    int n = snprintf(name, sizeof name, pattern, id, gOv002_PortraitExpressionLetters[kind]);
    if (n < 0 || (size_t)n >= sizeof name)
        abort();
    void *file = File_Load(story_file_exists(name) ? name : gOv002_FallbackPortraitPath, 4, 0);
    GraphicsLoadRequest load;
    GraphicsLoad_Init(&load);
    load.file = file;
    load.layer = 4;
    load.tileOffset = side == gOv002_DuelInfo[1] ? 0x400 : 0x1400;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    Memory_Free(file);
}

/* EUR 022b36f0. Refresh the timer even for an unchanged expression. */
void Ov002_SetDuelistExpression(PcLifeHud *hud, int side, int kind) {
    if ((unsigned)side > 1)
        abort();
    if (kind != hud->portrait[side])
        Ov002_LoadDuelistPortrait(hud, side, kind);
    hud->timer[side] = 60;
}
