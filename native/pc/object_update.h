#pragma once
#include "card_pool.h"
void Object3d_ProcessRemoval(Context *);
int Object3d_SetNodeAnimationMode(Context *, int, unsigned, int);
int Object3d_SetMatrixAnimationMode(Context *, unsigned, unsigned, int);
int Object3d_SetColourAnimationMode(Context *, unsigned, int, int);
int Object3d_SetTextureFrameMode(Context *, unsigned, int, int);
int Object3d_SetVisibilityFrameMode(Context *, unsigned, int, int);
void Object3d_Update(void);
