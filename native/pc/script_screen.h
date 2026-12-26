#pragma once
#include "script_motion.h"
#include "script_lifecycle.h"
typedef struct {
    PcScriptState state;
    PcMotionVector v0, v1, v2, v3;
    PcMotionState s0, s1, s2, s3;
    int mode;
    short window, inside, outside, engine, top, bottom, blend;
    unsigned short active : 1, visible : 1;
} PcScreenScript;
int pc_update_screen(PcScreenScript *, const PcScriptPools *);
