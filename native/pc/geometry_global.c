#include <string.h>
#include "object_draw.h"
extern void MTX_Identity33_(int *), MTX_Identity43_(int *), MTX_Identity44_(int *);
extern int MTX_Inverse43(struct M43 *, struct M43 *);
/* Single command block shared by SDK readers. Word indices are part
 * of the packed geometry stream. No overlapping external symbols. */
_Alignas(16) unsigned gG3dGlobal[0x264 / 4];
void NNS_G3dGlbInit(void) {
    gG3dGlobal[0] = 0x17101610;
    gG3dGlobal[1] = 0;
    gG3dGlobal[0x48 / 4] = 2;
    gG3dGlobal[0x7c / 4] = 0x32323232;
    gG3dGlobal[0x90 / 4] = 0x60293130;
    gG3dGlobal[0xa4 / 4] = 0x33333333;
    gG3dGlobal[0xb8 / 4] = 0x002a1b19;
    MTX_Identity43_((int *)(gG3dGlobal + 19));
    MTX_Identity44_((int *)(gG3dGlobal + 2));
    gG3dGlobal[0x80 / 4] = 0x2d8b62d8;
    gG3dGlobal[0x84 / 4] = 0x40000200;
    gG3dGlobal[0x88 / 4] = 0x800001ff;
    gG3dGlobal[0x8c / 4] = 0xc0080000;
    gG3dGlobal[0x94 / 4] = 0x4210c210;
    gG3dGlobal[0x98 / 4] = 0x4210c210;
    gG3dGlobal[0x9c / 4] = 0x001f008f;
    gG3dGlobal[0xa0 / 4] = 0xbfff0000;
    gG3dGlobal[0xa8 / 4] = 0x00007fff;
    gG3dGlobal[0xac / 4] = 0x4000001f;
    gG3dGlobal[0xb0 / 4] = 0x800003e0;
    gG3dGlobal[0xb4 / 4] = 0xc0007c00;
    gG3dGlobal[0xe0 / 4] = 0;
    gG3dGlobal[0xe4 / 4] = 0;
    gG3dGlobal[0xe8 / 4] = 0;
    MTX_Identity33_((int *)(gG3dGlobal + 47));
    gG3dGlobal[0xec / 4] = 0x1000;
    gG3dGlobal[0xf0 / 4] = 0x1000;
    gG3dGlobal[0xf4 / 4] = 0x1000;
    gG3dGlobal[0xf8 / 4] = 0;
    gG3dGlobal[0xfc / 4] = 0;
    gG3dGlobal[0x248 / 4] = 0;
    gG3dGlobal[0x244 / 4] = 0;
    gG3dGlobal[0x240 / 4] = 0;
    gG3dGlobal[0x254 / 4] = 0;
    gG3dGlobal[0x24c / 4] = 0;
    gG3dGlobal[0x250 / 4] = 0x1000;
    gG3dGlobal[0x25c / 4] = 0;
    gG3dGlobal[0x258 / 4] = 0;
    gG3dGlobal[0x260 / 4] = -0x1000;
}
int *NNS_G3dGlbGetInvV(void) {
    if (!(gG3dGlobal[63] & 8)) {
        struct M43 view, inverse;
        memcpy(&view, gG3dGlobal + 19, sizeof view);
        if (!MTX_Inverse43(&view, &inverse))
            memcpy(gG3dGlobal + 64, &inverse, sizeof inverse);
        gG3dGlobal[63] |= 8;
    }
    return (int *)(gG3dGlobal + 64);
}
void NNS_G3dGlbLightVector(unsigned int a, int x, int y, int z) {
    gG3dGlobal[32 + a] =
        ((x >> 3) & 0x3ff) | (((y >> 3) & 0x3ff) << 10) | (((z >> 3) & 0x3ff) << 20) | (a << 30);
}
void NNS_G3dGlbLightColor(unsigned int a, unsigned int b) { gG3dGlobal[42 + a] = b | (a << 30); }
void NNS_G3dGlbMaterialColorDiffAmb(int a0, int a1, int a2) {
    gG3dGlobal[37] = a0 | ((unsigned)a1 << 16) | ((a2 != 0) << 15);
}
void NNS_G3dGlbMaterialColorSpecEmi(int a0, int a1, int a2) {
    gG3dGlobal[38] = a0 | ((unsigned)a1 << 16) | ((a2 != 0) << 15);
}
