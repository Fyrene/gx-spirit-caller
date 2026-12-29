#pragma once
#include <stddef.h>

typedef struct {
    int enabled, visible, progress, first, second, unused, frames;
    int slide[2], life[2], character[2], portrait[2], timer[2];
    int delta[2], change[2], scale, mode, delay, showLoss, held, countdown;
} PcLifeHud;

_Static_assert(offsetof(PcLifeHud,life) == 0x24 && offsetof(PcLifeHud,scale) == 0x54 &&
               offsetof(PcLifeHud,countdown) == 0x68, "shared duel HUD");
_Static_assert(offsetof(PcLifeHud,character)==0x2c && offsetof(PcLifeHud,portrait)==0x34 &&
               offsetof(PcLifeHud,timer)==0x3c, "portrait state");
void Ov002_LoadDuelistPortrait(PcLifeHud *, int, int);
void Ov002_LoadStatusPhase(PcLifeHud *, int);
void Ov002_UpdateDuelStatus(PcLifeHud *);
extern PcLifeHud gOv002_DuelStatus;
void Ov002_SetDuelistExpression(PcLifeHud *,int,int);
void Ov002_StartLifePointChange(PcLifeHud *, int, int, int);
void Ov002_UpdateTurnPlayerStub(PcLifeHud *, int);
void Ov002_EnableDuelStatus(PcLifeHud *, int);
void Ov002_SetDuelStatusVisible(PcLifeHud *, int);
void Ov002_LoadDuelStatusSprites(PcLifeHud *);
void Ov002_LoadResultBanner(PcLifeHud *, int, int);
_Static_assert(offsetof(PcLifeHud,change)==0x4c && offsetof(PcLifeHud,slide)==0x1c,"life animation slots");
void Ov002_DrawLifePointChange(PcLifeHud *,int);
void Ov002_DrawPortraitsAndTurn(PcLifeHud *);
void Ov002_DrawResultBanner(PcLifeHud *);
void Ov002_DrawDuelStatus(PcLifeHud *);
