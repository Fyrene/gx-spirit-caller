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
    PcMotionVector position;
    PcMotionState motion;
    unsigned short *palette;
    short layer, priority, value, duration, counter;
    unsigned short active : 1, visible : 1, loaded : 1, animate : 1, busy : 1;
} PcScriptBg;
int Script_UnloadBackground(PcScriptBg *);
int Script_UpdateBackgroundPlanes(PcScriptBg *);
int Script_SetBackgroundPriority(PcScriptBg *);
void Script_FinishBackgroundLoad(void *);
#include "script_lifecycle.h"
int Script_UploadBackgroundPalette(PcScriptBg *, const void *, unsigned, unsigned);
int Script_StepBackgroundPalette(PcScriptBg *);
int Script_SetBackgroundPaletteTransition(PcScriptBg *, int, int);
int Script_ResetBackground(PcScriptBg *, const PcBgInput *);
int Script_QueueBackgroundLoad(PcScriptBg *);
int pc_update_bg(PcScriptBg *, const PcScriptPools *);
unsigned short *pc_fade_colors(const unsigned short *, unsigned, int, int, int);
void pc_read_palette(unsigned short *, unsigned, const unsigned char *);
