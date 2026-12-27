#include <stdio.h>
#include <stdint.h>
#include <nitro/fx_div.h>
#include "game/ov000_core.h"

extern long long FX_GetDivResultFx64c(void);
extern void FX_InvAsync(unsigned);
extern int FX_Sqrt(int);
extern int VEC_Distance(Vec3 *, Vec3 *);
extern int VEC_Mag(Vec3 *);
extern void VEC_Normalize(const Vec3 *, Vec3 *);
extern void VEC_Fx16Normalize(short *, short *);

int main(void)
{
    int a,b,c;
    while (scanf("%d%d%d",&a,&b,&c)==3) {
        FX_DivAsync(a,b);
        long long div=FX_GetDivResultFx64c();
        int rounded=FX_GetDivResult();
        FX_InvAsync((unsigned)b);
        long long inv=FX_GetDivResultFx64c();
        Vec3 v={a,b,c}, q={c,a,b}, n=v;
        short m[3]={(short)a,(short)b,(short)c};
        VEC_Normalize(&n,&n);
        VEC_Fx16Normalize(m,m);
        printf("%lld %d %lld %d %d %d %d %d %d %d %d %d\n",
            div,rounded,inv,FX_Sqrt(a),VEC_Mag(&v),VEC_Distance(&v,&q),
            n.x,n.y,n.z,m[0],m[1],m[2]);
    }
    return ferror(stdin)!=0;
}
