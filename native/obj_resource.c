#include "host2d.h"
#include "card.h"
#include <stdlib.h>
#define _u32_div_f resource_div
#include "../src/main/func_0201e4cc.c"
#undef _u32_div_f
extern unsigned long long _u32_div_f(unsigned,unsigned);

unsigned short resource_div(int n,int divisor) {
    if (divisor<=0 || n<0 || n/divisor>65535) abort();
    return (unsigned short)_u32_div_f(n,divisor);
}
int host_load_obj(GraphicsLoadRequest *request) {
    const u8 *file=request->file;
    size_t n=card_length(file);
    if (n<28 || memcmp(file+16,"PALT",4)) return 0;
    u32 size,count;
    memcpy(&size,file+20,4);
    memcpy(&count,file+24,4);
    if (size<12 || size>n-28 || count>(size-12)/2) return 0;
    size_t at=16u+size;
    if (n-at<sizeof(Rec) || memcmp(file+at,"OBJD",4)) return 0;
    Rec *record=(Rec *)(file+at);
    if (record->f0c<0 || record->f1c<0 ||
        32u+(((size_t)record->f0c+3)&~(size_t)3)+record->f1c>n-at) return 0;
    int sub=request->layer==9;
    if (request->paletteOffset>=0) {
        size_t offset=request->paletteOffset;
        size_t limit=request->useExtendedPalette?8192:512;
        if (offset>limit || count*2>limit-offset) return 0;
        u8 *dest=request->useExtendedPalette?extended_obj[sub]:host_palette+sub*1024+512;
        memcpy(dest+offset,file+28,count*2);
    }
    Desc desc={.f0c=request->tileOffset,.f14=request->layer};
    func_0201e4cc(&desc,record);
    return 1;
}
