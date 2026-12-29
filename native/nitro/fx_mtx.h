#pragma once
#include "types.h"
typedef s32 fx32;
struct Mtx22 { fx32 m[4]; };
void MTX_SetScale22_(struct Mtx22 *,int,int);
void MTX_Rot22_(struct Mtx22 *,int,int);
void G2x_SetBGyAffine_(uintptr_t,const struct Mtx22 *,s32,s32,s32,s32);
/* Official SDK uses signed long, which is 8 bytes on the Linux host. */
typedef struct MtxFx43 { fx32 m[12]; } MtxFx43;
_Static_assert(sizeof(MtxFx43)==48,"FX12 matrix layout");
