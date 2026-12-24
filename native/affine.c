#include "nitro/fx_mtx.h"
#include <stdlib.h>
#include <string.h>
extern u8 host_io[0x2000];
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

/* Overlay 11 explicitly passes a register number and four fixed-point
 * words. The SDK backend also accepts full native RAM destinations. */
void island_affine(u32 reg,const int *matrix,int cx,int cy,int x,int y) {
    struct Mtx22 m;
    _Static_assert(sizeof(m)==16,"Q12 matrix");
    memcpy(&m,matrix,sizeof m);
    G2x_SetBGyAffine_(reg,&m,cx,cy,x,y);
}
