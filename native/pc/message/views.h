#pragma once
#include <stdint.h>
#include "board_message.h"
typedef struct {
    int16_t id, frame, palette, x, y, z, rotX, rotY, rotZ, scale, pad;
    uint8_t kind, sub;
} BoardView;
typedef struct {
    int16_t id, kind, scale, angle, x, y, z, rx, ry, rz, camera[6];
    int32_t frame;
} BoardPopup;
typedef struct {
    uint16_t key, idx;
} BoardTerrain;
_Static_assert(sizeof(BoardView) == 24 && sizeof(BoardPopup) == 36 && sizeof(BoardTerrain) == 4,
               "EUR view record widths");
extern BoardView gCardModels[615];
extern BoardPopup gSummonViews[57];
extern BoardTerrain gFieldSpellKinds[31];
const BoardTerrain *Ov002_FindFieldSpellEntry(int);
const BoardView *Ov002_FindCardViewInfo(int);
const BoardPopup *Ov002_FindSummonView(int);
const BoardView *Ov002_GetCardViewInfo(BoardMessage *, int, int, int, int);
const BoardPopup *Ov002_GetSummonView(BoardMessage *, int, int, int, int);
typedef struct {
    int16_t id;
    uint8_t a, b, c, d;
    uint16_t flags;
} BoardAnimation;
_Static_assert(sizeof(BoardAnimation) == 8, "card animation descriptor");
extern BoardAnimation gMiniMonsterInfos[615];
const BoardAnimation *Ov002_FindMiniMonsterInfo(int);
const BoardAnimation *Ov002_GetMiniMonsterInfo(int, int, int, int);
int Ov002_MakeMiniMonsterPath(BoardMessage *, int, int, int, char *, int, int);
