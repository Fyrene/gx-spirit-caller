/* Host counterparts of Nitro's divider and integer square root. Same
 * fixed-point rounding as FX_GetDivResult and VEC_Normalize. */
#include <stdint.h>
#include <limits.h>
#include <nitro/fx_div.h>
#include "game/ov000_core.h"
static _Thread_local int64_t quotient;

static int64_t divide(int64_t n, int d) {
    if (d==0) return n<0 ? 1 : -1;
    if (d==-1 && n==INT64_MIN) return n;
    return n/d;
}
void FX_DivAsync(int a, int b) { quotient=divide((int64_t)a*4294967296LL,b); }
void FX_InvAsync(unsigned x) { quotient=divide(1LL<<44,(int)x); }
long long FX_GetDivResultFx64c(void) { return quotient; }
int FX_GetDivResult(void) { return (int)(((uint64_t)quotient+0x80000)>>20); }

static uint32_t root64(uint64_t n) {
    uint64_t result=0;
    for (uint64_t bit=1ULL<<62;bit;bit>>=2) {
        if (n>=result+bit) {
            n-=result+bit;
            result=(result>>1)+bit;
        } else result>>=1;
    }
    return (uint32_t)result;
}
int FX_Sqrt(int x) {
    return x>0 ? (int)((root64((uint64_t)x<<32)+512)>>10) : 0;
}
static uint64_t norm2(const Vec3 *v) {
    return (uint64_t)((int64_t)v->x*v->x)+(int64_t)v->y*v->y+(int64_t)v->z*v->z;
}
int VEC_Mag(Vec3 *v) {
    /* EUR adds modulo 2^32, then shifts the signed register (ASR #1). */
    return (int32_t)(root64(norm2(v)<<2)+1u) >> 1;
}
static int scaled(uint64_t scale,int x) {
    return (int)((int64_t)(scale*x+(1ULL<<44))>>45);
}
void VEC_Normalize(const Vec3 *v, Vec3 *out) {
    uint64_t s=norm2(v);
    int64_t inv=s ? (1LL<<56)/(int64_t)s : -1;
    uint64_t scale=(uint64_t)inv*(int32_t)root64(s<<2);
    *out=(Vec3){scaled(scale,v->x),scaled(scale,v->y),scaled(scale,v->z)};
}
void VEC_Fx16Normalize(short *v, short *out) {
    Vec3 p={v[0],v[1],v[2]};
    VEC_Normalize(&p,&p);
    out[0]=(short)p.x;
    out[1]=(short)p.y;
    out[2]=(short)p.z;
}

/* Same rounded square root register operation as VEC_Mag. */
int VEC_Distance(Vec3 *a, Vec3 *b) {
    Vec3 d={(int)((uint32_t)a->x-b->x),(int)((uint32_t)a->y-b->y),(int)((uint32_t)a->z-b->z)};
    return VEC_Mag(&d);
}
