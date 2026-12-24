#pragma once
#include "types.h"
typedef s32 fx32;
struct Mtx22 { fx32 m[4]; };
void func_0208b0f0(struct Mtx22 *,int,int);
void MTX_Rot22_(struct Mtx22 *,int,int);
void G2x_SetBGyAffine_(uintptr_t,const struct Mtx22 *,s32,s32,s32,s32);
