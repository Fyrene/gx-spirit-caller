// Native equivalents of the two four-store Thumb routines in src/main.
#include "nitro/fx_mtx.h"
#include <stdlib.h>
#include <string.h>
extern u8 host_io[0x2000];
void func_0208b0f0(struct Mtx22 *out,int x,int y) {
    *out=(struct Mtx22){{x,0,0,y}};
}
void MTX_Rot22_(struct Mtx22 *out,int sine,int cosine) {
    *out=(struct Mtx22){{cosine,sine,(s32)(0u-(u32)sine),cosine}};
}
// A bg transform can target shadow storage or an actual BG2/BG3 register block.
static void store_affine(uintptr_t address,const u32 reg[4]) {
    if (address>=0x04000000 && address<0x08000000) {
        if (address!=0x04000020 && address!=0x04000030 &&
            address!=0x04001020 && address!=0x04001030) abort();
        memcpy(host_io+(address-0x04000000),reg,16);
    } else {
        memcpy((void *)address,reg,16);
    }
}
#include "build/affine.inc"
