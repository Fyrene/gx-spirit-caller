#pragma once
#include "animation_loader.h"
#include "model_loader.h"
Context *Object3d_FindFree(void);
Context *Object3d_Create(Result *);
Context *Object3d_CreateWithAnimation(Result *, TrackDataA *, int);
Context *Object3d_CreateChild(Result *, Context *);
Context *Object3d_CreateAnimatedChild(Result *, Context *, TrackDataA *, int);
int Object3d_FreeResources(Context *);
typedef void (*PcGeometrySink)(unsigned dma, const void *data, unsigned bytes);
void pc_bind_geometry(PcGeometrySink);
void MI_SendGXCommand(unsigned dma, const void *data, unsigned bytes);
int Object3d_SetNodeVisibilityMask(Context *, int, int);
int Object3d_SetMaterialEnableMask(Context *, int, int);
int Object3d_SetAlphaScaleMask(Context *, int, int);
int Object3d_SetZeroAlphaMask(Context *, int, int);
int Object3d_SetMaterialLights(Context *, int, unsigned);
int Object3d_SetTextureMatrixOverride(Context *, int, const unsigned *);
int Object3d_AdjustPaletteBrightness(Context *, int, int);
int Object3d_DiscardPaletteBackup(Context *);
