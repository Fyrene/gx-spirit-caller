/* Only local play. Drive actual screen predicates and compare with raw EUR gates. */
#include "game/ov002_duel.h"
#include "duel_setup.h"
#include "command_queue.h"
#include "field_draw.h"
#include "life_hud.h"
#include "menu/menu.h"
#include <stdio.h>
#include <string.h>
extern PcCommandQueue data_ov002_022ce950;
extern u32 data_ov002_022cdc68;
int func_ov002_021ca6f8(int),func_ov002_021b1cf0(void),Ov002_IsScreenCommandBusy(int);
int eur_gate(int),eur_count(void);
_Static_assert(offsetof(PcCommandQueue,active)==0x80c && offsetof(PcCommandQueue,count)==0x808,"queue");
_Static_assert(offsetof(PcDuelSetup,local)==4 && offsetof(PcDuelSetup,controllers)==8,"controllers");
_Static_assert(offsetof(PcMenu,active)==0 && offsetof(PcMenu,mode)==4,"menu");
_Static_assert(offsetof(BoardMessage,mode)==0xc54+2*(sizeof(void*)-4),"two widened script pointers");
_Static_assert(offsetof(PcFieldSequence,state)==0 && sizeof(PcLifeHud)==108,"status owners");
_Static_assert(offsetof(Ov002Duel,idle)==0x1d14 && offsetof(Ov002Duel,turnStep)==0x1d1c &&
               offsetof(Ov002Duel,selectionKind)==0x1d48,"turn state");
#define CHECK(x) do { if(!(x)) {fprintf(stderr,"busy %d n=%u\n",__LINE__,n);return 1;} } while(0)
int main(void)
{
    Ov002Duel *d=&data_ov002_022cf16c;
    PcDuelSetup *s=&data_ov002_022cd73c;
    PcMenu *m=pc_menu_state();
    PcCommandQueue *q=&data_ov002_022ce950;
    for(unsigned n=0;n<262144;n++){
        int idx=n&1;
        s->local=(n>>1)&1;
        s->controllers[idx]=(n>>2)&1;
        s->controllers[1-idx]=!s->controllers[idx];
        d->turnPlayer=(n>>3)&1;
        d->idle=n&16;
        d->turnStep=(n&32)?3:2;
        d->selectionKind=n&64;
        q->count=(n>>7)&1;
        q->active=(n>>8)&1;
        m->active=(n>>9)&1;
        m->mode=(int[]){4,12,32,1}[(n>>10)&3];
        unsigned value=(n>>12)&15;
        data_ov002_022cdc68=(value<<15)|((n>>16)&1)|((n&131072)?0xfff87ffe:0);
        CHECK(func_ov002_021b1cf0()==eur_count());
        CHECK(!!eur_count()==(value>=1 && value<=7));
        CHECK(func_ov002_021ca6f8(idx)==eur_gate(idx));
    }
    for(unsigned n=0;n<256;n++){
        data_ov002_022d1b7c.mode=n&31;
        data_ov002_022d1b7c.flag=27-(int)(n&31);
        data_ov002_022d1400.state=n&32;
        data_ov002_022d1af8.countdown=(n&64)?95:96;
        data_ov002_022d1af8.slide[1]=n&128;
        CHECK(!!Ov002_IsScreenCommandBusy(1)==(!!(n&32)||(n&31)==26));
        CHECK(!!Ov002_IsScreenCommandBusy(2)==(!!(n&192)||(n&31)==27));
        CHECK(!!Ov002_IsScreenCommandBusy(29)==((n&31)==10));
        CHECK(!!Ov002_IsScreenCommandBusy(4)==!!(n&224));
    }
    puts("262144 solo gate and signed count pairs, 1024 screen decisions");
}
