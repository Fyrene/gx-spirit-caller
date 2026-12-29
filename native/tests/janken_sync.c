#include "game/ov003_core.h"
#include <nitro/os_irq.h>
#include <nitro/os_cache.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>
typedef struct { unsigned head,tail,size; unsigned char *buf; } Ring;
extern int PacketQueue_Add(Ring *,int,const void *,unsigned);
extern void *PacketQueue_Peek(Ring *,unsigned *);
extern void PacketQueue_Drop(Ring *);
extern void DC_StoreAll(void);
_Static_assert(offsetof(SharedState,firstPlayer)==0xc48 && sizeof(SharedState)==0xe70,"EUR scene");
#define CHECK(c) do { if (!(c)) {fprintf(stderr,"sync failure %d\n",__LINE__); return 1;} } while(0)
int main(void) {
    _Alignas(8) unsigned char memory[64]={0};
    Ring ring={0,0,sizeof memory,memory};
    unsigned length=0;
    for(int outer=0;outer<2;outer++) {
        if (outer) CHECK(OS_DisableIrq()==0);
        for(unsigned i=0;i<256;i++) {
            int side=i&1;
            gSharedState.controls[side]=i;
            CHECK(gDuelPlayerControls[side]==(int)i);
            gSharedState_DuelistIds[side]=i+7;
            CHECK(gSharedState.unkbbc[side]==(int)i+7);
            DC_StoreRange(&gSharedState,sizeof gSharedState);
            CHECK(PacketQueue_Add(&ring,1,&gSharedState.controls[side],4)==0);
            DC_FlushRange(memory,sizeof memory);
            unsigned *p=PacketQueue_Peek(&ring,&length);
            DC_InvalidateRange(p,length);
            CHECK(p && length==4 && *p==i);
            PacketQueue_Drop(&ring);
            CHECK(!PacketQueue_Peek(&ring,&length));
            int state=OS_DisableIrq();
            CHECK(state==outer*128 && OS_RestoreIrq(state)==128);
        }
        if (outer) CHECK(OS_RestoreIrq(0)==128);
    }
    DC_StoreAll();
    DC_WaitWriteBufferEmpty();
    puts("512 nested and unmasked queue cycles, both EUR control and duelist views OK");
    return 0;
}
