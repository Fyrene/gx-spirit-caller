#pragma once
#include "object_draw.h"
#include <stddef.h>
PoseData *open_pose(void *, size_t);
AnimData *open_texture(void *, size_t);
TileData *open_material(void *, size_t);
TrackDataA *open_color(void *, size_t);
TileEntry *Object3d_AllocColourStates(unsigned);
AnimEntry *Object3d_AllocMatrixStates(unsigned);
TrackEntry *Object3d_AllocTextureStates(unsigned);
TrackEntry *Object3d_AllocVisibilityStates(unsigned);
int Object3d_FreeNodeAnimation(void *);
int Object3d_FreeColourTracks(TileData *);
int Object3d_FreeMatrixTracks(AnimData *);
int Object3d_FreeTextureTracks(TrackDataA *);
int Object3d_FreeVisibilityTracks(TrackDataB *);
int Object3d_FreeColourStates(void *);
int Object3d_FreeMatrixStates(void *);
int Object3d_FreeTextureStates(void *);
int Object3d_FreeVisibilityStates(void *);
TrackDataB *open_visibility(void *, size_t);
