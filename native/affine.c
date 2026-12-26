#include "nitro/fx_mtx.h"
#ifdef GX_DIRECT
#include "pc/resources.h"
#endif
#include <stdlib.h>
#include <string.h>
extern u8 host_io[0x2000];
// A bg transform can target shadow storage or an actual BG2/BG3 register block.
static void store_affine(uintptr_t address,const u32 reg[4]) {
    if (address>=0x04000000 && address<0x08000000) {
#ifdef GX_DIRECT
        if (duel_owns_transfer((void *)address,16)) {
            memcpy((void *)address, reg, 16);
            return;
        }
#endif
        if (address!=0x04000020 && address!=0x04000030 &&
            address!=0x04001020 && address!=0x04001030) abort();
        memcpy(host_io+(address-0x04000000),reg,16);
    } else {
        memcpy((void *)address,reg,16);
    }
}
/* Two matrix elements as the hardware wants them: 8 bits of fraction in place of 12. */
#define PACK_PAIR(low, high) ((u16)(s16)((low) >> 4) | ((u32)(u16)(s16)((high) >> 4) << 16))

/* Writes the four matrix registers and the two start points of a rotated and scaled background,
 * so that it turns around (centerX, centerY) and is scrolled by (scrollX, scrollY), in pixels. */
void G2x_SetBGyAffine_(uintptr_t regAddress, const struct Mtx22 *mtx, s32 centerX, s32 centerY,
                       s32 scrollX, s32 scrollY) {
    u32 reg[4];
    u32 dx;
    u32 dy;
    fx32 startX;
    fx32 startY;

    reg[0] = PACK_PAIR(mtx->m[0], mtx->m[1]);
    reg[1] = PACK_PAIR(mtx->m[2], mtx->m[3]);

    dx = (u32)scrollX - centerX;
    dy = (u32)scrollY - centerY;
    startX = mtx->m[0] * dx + mtx->m[1] * dy + ((u32)centerX << 12);
    startY = mtx->m[2] * dx + mtx->m[3] * dy + ((u32)centerY << 12);
    reg[2] = startX >> 4;
    reg[3] = startY >> 4;
    store_affine(regAddress,reg);
}

/* Overlay 11 explicitly passes a register number and four fixed-point
 * words. The SDK backend also accepts full native RAM destinations. */
void island_affine(u32 reg,const int *matrix,int cx,int cy,int x,int y) {
    struct Mtx22 m;
    _Static_assert(sizeof(m)==16,"Q12 matrix");
    memcpy(&m,matrix,sizeof m);
    G2x_SetBGyAffine_(reg,&m,cx,cy,x,y);
}
