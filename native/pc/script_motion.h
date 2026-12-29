#pragma once
#include "script_player.h"
typedef union {
    struct {
        int x, y, z;
    };
    int components[3];
} PcMotionVector;
typedef struct {
    PcMotionVector vector;
    short id;
    signed char mode;
    unsigned char active : 1, rest : 7;
} PcMotionState;
void pc_end_motion(PcMotionState *);
int Script_RunMotionCommand(PcScriptState *, PcMotionState *, PcMotionVector *);
int Script_UpdateMotion(PcScriptState *, PcMotionState *, PcMotionVector *);
