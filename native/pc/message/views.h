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
extern BoardView data_020c9694[615];
extern BoardPopup data_020c8e84[57];
extern BoardTerrain data_020c7ac4[31];
const BoardTerrain *func_ov002_022bdf30(int);
const BoardView *func_ov002_022bddf0(int);
const BoardPopup *func_ov002_022bde90(int);
const BoardView *func_ov002_022b9420(BoardMessage *, int, int, int, int);
const BoardPopup *func_ov002_022b94b8(BoardMessage *, int, int, int, int);
typedef struct {
    int16_t id;
    uint8_t a, b, c, d;
    uint16_t flags;
} BoardAnimation;
_Static_assert(sizeof(BoardAnimation) == 8, "card animation descriptor");
extern BoardAnimation data_020c7b44[615];
const BoardAnimation *func_ov002_022bdd54(int);
const BoardAnimation *func_ov002_022b9388(int, int, int, int);
int func_ov002_022b88c4(BoardMessage *, int, int, int, char *, int, int);
