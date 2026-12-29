#pragma once
#include "field_menu.h"
#include "field_draw.h"
#include "menu/menu.h"
void Ov002_InitDialogGraphics(PcMenu *);
void Ov002_InitBoardView(PcFieldMenu *);
void Ov002_InitDuelBanners(PcFieldSequence *);
void Ov002_InitPhaseBar(int *);
void Ov002_InitActionMenu(int *);
void Ov002_InitCardInfoGraphics(void *);
void Ov002_InitDuelStatus(char *);
int Ov002_LoadSmallCardBack(void *, void *, int, int);
