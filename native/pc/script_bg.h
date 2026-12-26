#pragma once
#include "script_motion.h"
#include "script_request.h"

typedef struct {
    const char *name;
    unsigned char colors, size;
    unsigned offset;
    int palette;
    PcMotionVector position;
    unsigned flags;
} PcBgInput;

typedef struct {
    PcScriptState state;
    PcBgInput input;
    const unsigned *record;
    PcRequestTarget target;
    unsigned x, y, slot;
    PcMotionVector position;
    PcMotionState motion;
    unsigned short *palette;
    short layer, priority, value, duration, counter;
    unsigned short active : 1, visible : 1, loaded : 1, animate : 1, busy : 1;
} PcScriptBg;
int func_02027ddc(PcScriptBg *);
int func_02027ee4(PcScriptBg *);
int func_02028024(PcScriptBg *);
void func_02027ed4(void *);
#include "script_lifecycle.h"
int func_0202813c(PcScriptBg *, const void *, unsigned, unsigned);
int func_0202838c(PcScriptBg *);
int func_02028238(PcScriptBg *, int, int);
int func_020278dc(PcScriptBg *, const PcBgInput *);
int func_02027e44(PcScriptBg *);
int pc_update_bg(PcScriptBg *, const PcScriptPools *);
unsigned short *pc_fade_colors(const unsigned short *, unsigned, int, int, int);
void pc_read_palette(unsigned short *, unsigned, const unsigned char *);
