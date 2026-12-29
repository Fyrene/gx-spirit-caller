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
    unsigned char mode, count;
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
    struct PcCell *animations[24];
    void *files[2];
    unsigned short paused[24], repeat[24];
    unsigned mask;
    PcMotionVector position;
    PcMotionState motion;
    unsigned short *palette;
    short screen, priority, slot, value, duration, counter;
    unsigned short active : 1, visible : 1, single : 1, blend : 1, animate : 1, wait : 1, busy : 1;
} PcScriptSprite;
int Script_UnloadSprite(PcScriptSprite *);
int Script_UnloadAnimatedSprite(PcScriptSprite *);
int Script_SendSpriteLists(void);
int Script_ResetSprite(PcScriptSprite *,const PcObjInput *);
int Script_AddSprite(PcScriptSprite *);
int Script_QueueSpriteLoad(PcScriptSprite *);
void Script_FinishSpriteLoad(void *);
int Script_UploadSpritePalette(PcScriptSprite *,const void *,unsigned,unsigned);
int Script_SetSpritePaletteTransition(PcScriptSprite *,int,int);
int Script_StepSpritePalette(PcScriptSprite *);
typedef struct {
    void *file;
    const unsigned char *data;
    unsigned bytes;
} PcSpriteData;
/* Borrowed NCER cell. The six-byte records belong to the loaded file.
 * Drawing order, translation and per-engine limits belong to the caller. */
typedef struct {
    const unsigned char *data;
    unsigned count;
} PcCellParts;
int pc_cell_parts(PcSpriteData cells, unsigned index, PcCellParts *out);
PcSpriteData pc_sprite_colors(const char *name);
PcSpriteData pc_sprite_picture(const char *);
PcSpriteData pc_sprite_cells(const char *);
PcSpriteData pc_sprite_sequences(const char *);
int Script_LoadAnimatedSprite(PcScriptSprite *,const PcObjSet *,int);
int Script_TickCellAnimations(PcScriptSprite *);
int Script_AddAnimatedSprites(PcScriptSprite *);
int Script_SetCellPlayback(PcScriptSprite *,int,int,int,int);
int Script_SetAnimationMask(PcScriptSprite *,int,int);
unsigned pc_sprite_frame(const struct PcCell *);
void pc_load_obj_image(const char *name, int vram, unsigned offset);
