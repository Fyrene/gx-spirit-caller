/* SpriteList_MakeMatrix: build a 2x2 scale-rotate matrix (Q12 fixed point) from an
 * angle-table index and two independent magnitudes.
 * Use the shared rotation table and the reciprocal from Fx_GetReciprocal.legacy.c.
 */

#include "rotation.h"
extern int Fx_GetReciprocal(unsigned int x);

void SpriteList_MakeMatrix(int a0, int a1, int a2, int *out) {
    int idx = a2 >> 4;
    int mag0 = Fx_GetReciprocal(a0);
    int mag1 = Fx_GetReciprocal(a1);
    int sinv = pc_sine(idx);
    int cosv = pc_cosine(idx);

    out[0] = (int)(((long long)cosv * mag0 + 0x800) >> 12);
    out[1] = (int)(((long long)sinv * mag0 + 0x800) >> 12);
    out[2] = -(int)(((long long)sinv * mag1 + 0x800) >> 12);
    out[3] = (int)(((long long)cosv * mag1 + 0x800) >> 12);
}
