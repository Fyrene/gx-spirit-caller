#pragma once
#include "animation_loader.h"
#include "model_loader.h"
Context *Object3d_FindFree(void);
Context *func_0200eea8(Result *);
Context *func_0200eef0(Result *, TrackDataA *, int);
Context *func_0200ef60(Result *, Context *);
Context *func_0200efe0(Result *, Context *, TrackDataA *, int);
int func_0200ade8(Context *);
typedef void (*PcGeometrySink)(unsigned dma, const void *data, unsigned bytes);
void pc_bind_geometry(PcGeometrySink);
void MI_SendGXCommand(unsigned dma, const void *data, unsigned bytes);
