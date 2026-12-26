#include "life_hud.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <stdlib.h>

extern int story_file_exists(const char *);
extern int data_ov002_022cd73c[];
/* 022cc92c is three scalar %c arguments, not a pointer table. */
extern const int data_ov002_022cc92c[3];
extern char data_ov002_022cca9c[], data_ov002_022ccabc[], data_ov002_022ccadc[];

void func_ov002_022b32c8(PcLifeHud *hud, int side, int kind) {
    if ((unsigned)side > 1 || (unsigned)kind >= 3)
        abort();
    hud->portrait[side] = kind;
    if (!hud->visible)
        return;
    int id = hud->character[side];
    const char *pattern = data_ov002_022ccabc;
    if (!id) {
        u32 looks = side == (data_ov002_022cd73c[1] ^ 1) ? gSharedState.opponentLooks : gSave.looks;
        id = (((int)(looks >> 5) & 31) - 1) * 10 + (int)(looks & 31);
        pattern = data_ov002_022cca9c;
    }
    char name[96];
    int n = snprintf(name, sizeof name, pattern, id, data_ov002_022cc92c[kind]);
    if (n < 0 || (size_t)n >= sizeof name)
        abort();
    void *file = File_Load(story_file_exists(name) ? name : data_ov002_022ccadc, 4, 0);
    BackgroundLoad load;
    GraphicsLoad_Init(&load);
    load.file = file;
    load.layer = 4;
    load.tileOffset = side == data_ov002_022cd73c[1] ? 0x400 : 0x1400;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
}

/* EUR 022b36f0. Refresh the timer even for an unchanged expression. */
void func_ov002_022b36f0(PcLifeHud *hud, int side, int kind) {
    if ((unsigned)side > 1)
        abort();
    if (kind != hud->portrait[side])
        func_ov002_022b32c8(hud, side, kind);
    hud->timer[side] = 60;
}
