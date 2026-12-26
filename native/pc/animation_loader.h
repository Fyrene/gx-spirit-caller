#pragma once
#include "object_draw.h"
#include <stddef.h>
PoseData *open_pose(void *, size_t);
AnimData *open_texture(void *, size_t);
TileData *open_material(void *, size_t);
TrackDataA *open_color(void *, size_t);
TileEntry *func_0200bca8(unsigned);
AnimEntry *func_0200bce4(unsigned);
TrackEntry *func_0200bd20(unsigned);
TrackEntry *func_0200bd58(unsigned);
int func_0200af08(void *);
int func_0200af24(TileData *);
int func_0200afc8(AnimData *);
int func_0200b06c(TrackDataA *);
int func_0200b0c8(TrackDataB *);
int func_0200b124(void *);
int func_0200b140(void *);
int func_0200b15c(void *);
int func_0200b178(void *);
TrackDataB *open_visibility(void *, size_t);
