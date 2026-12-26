#pragma once
#include "script_bg.h"
typedef struct {
    const char *name;
    unsigned char mode, size;
    unsigned tile, palette;
    PcMotionVector position;
    unsigned flags;
} PcObjInput;
typedef struct {
    const char *picture, *colors, *cells, *animations;
    unsigned char mode;
    unsigned tile, palette;
    PcMotionVector position;
    unsigned flags;
} PcObjSet;
typedef struct {
    PcScriptState state;
    PcObjInput image;
    PcObjSet set;
    const unsigned *record;
    short frame;
    PcRequestTarget target;
    void *cells;
    int count;
    void *animations[24], *files[2];
    unsigned mask;
    PcMotionVector position;
    PcMotionState motion;
    unsigned short *palette;
    short screen, priority, slot, value, duration, counter;
    unsigned short active : 1, visible : 1, single : 1, blend : 1, animate : 1, wait : 1, busy : 1;
} PcScriptSprite;
int func_02029458(PcScriptSprite *);
int func_020298f8(PcScriptSprite *);
int func_02028754(void);
int func_0202928c(PcScriptSprite *,const PcObjInput *);
int func_020294c0(PcScriptSprite *);
int func_02029624(PcScriptSprite *);
void func_020296b8(void *);
int func_02029c80(PcScriptSprite *,const void *,unsigned,unsigned);
int func_02029d40(PcScriptSprite *,int,int);
int func_02029f74(PcScriptSprite *);
typedef struct {
    void *file;
    const unsigned char *data;
    unsigned bytes;
} PcSpriteData;
PcSpriteData pc_sprite_colors(const char *name);
