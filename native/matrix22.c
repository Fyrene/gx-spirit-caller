// Native equivalents of the two four-store Thumb routines in src/main.
#include "nitro/fx_mtx.h"
void MTX_SetScale22_(struct Mtx22 *out,int x,int y) {
    *out=(struct Mtx22){{x,0,0,y}};
}
void MTX_Rot22_(struct Mtx22 *out,int sine,int cosine) {
    *out=(struct Mtx22){{cosine,sine,(s32)(0u-(u32)sine),cosine}};
}
