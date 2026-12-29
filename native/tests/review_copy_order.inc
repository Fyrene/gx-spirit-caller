#undef NDEBUG
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "commands/screen.h"

static unsigned half(const unsigned char *p) {
    return p[0] | (p[1]<<8);
}
static void put(unsigned char *p,unsigned v) {
    p[0]=v; p[1]=v>>8;
}
/* Model the aligned halfword loads and merged stores of 02094688.
 * Both source and destination have one guard halfword on either side. */
static void reference(unsigned char *d,const unsigned char *s,int n) {
    if (!n) return;
    if ((uintptr_t)d&1) {
        unsigned v=((uintptr_t)s&1)?half(s-1)>>8:half(s);
        put(d-1,(half(d-1)&255)|(v<<8));
        ++s; ++d;
        if (!--n) return;
    }
    if ((uintptr_t)s&1) {
        unsigned v=half(s-1)>>8;
        s++;
        while(n>=2) {
            v|=half(s)<<8;
            put(d,v);
            v>>=16;
            s+=2;d+=2;n-=2;
        }
        if(n) put(d,(half(d)&0xff00)|v);
        return;
    }
    if (!(((uintptr_t)s^(uintptr_t)d)&2)) {
        if (n>=2 && ((uintptr_t)d&2)) {
            put(d,half(s));s+=2;d+=2;n-=2;
        }
        while(n>=4) {
            unsigned lo=half(s),hi=half(s+2);
            put(d,lo);put(d+2,hi);
            s+=4;d+=4;n-=4;
        }
    }
    while(n>=2) {
        put(d,half(s));s+=2;d+=2;n-=2;
    }
    if(n) put(d,(half(d)&0xff00)|(half(s)&255));
}
int main(void) {
    _Alignas(4) unsigned char a[12544],b[12544],seed[12544];
    unsigned v=42,count=0;
    const int sizes[]={1,2,3,4,5,6,7,8,9,23,24,25,127,128,129,255,256,257,1152,4095,4096};
    for(size_t j=0;j<sizeof seed;j++) {
        v=v*1664525u+1013904223u; seed[j]=v>>24;
    }
    Ov002_CopyDuelBytes(NULL,NULL,0);
    for(size_t j=0;j<sizeof sizes/sizeof *sizes;j++) {
        int n=sizes[j];
        for(int i=4128;i<4132;i++) for(int gap=-n-1;gap<=n+1;gap++) {
            memcpy(a,seed,sizeof a);memcpy(b,seed,sizeof b);
            reference(a+i+gap,a+i,n);
            Ov002_CopyDuelBytes(b+i+gap,b+i,n);
            assert(!memcmp(a,b,sizeof a));count++;
        }
    }
    printf("%u aligned access comparisons\n",count);
}
