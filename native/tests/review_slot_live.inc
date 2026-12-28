#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "links/slot_selection.h"
#include "effects/effects.h"
#include "list_owner.h"
extern int data_ov002_022cd744[];
extern PcFit func_ov002_022423dc,func_ov002_02244b08;
#define d data_ov002_022cf16c
/* FILTERS */
static int ground(void *owner,int side,int slot){return eur_ground(owner,side,slot);}
static int seismic(void *owner,int side,int slot){return eur_seismic(owner,side,slot);}
int main(void){
    int total=0,empty=0;
    for(int spell=0;spell<2;spell++)for(int p=0;p<2;p++)
    for(int bits=0;bits<1024;bits++)for(int n=0;n<3;n++){
        int id=spell?0x1aa9:0x1432;
        PcTrigger *r=&data_ov002_022ce288.entries[32+bits%16];
        *r=(PcTrigger){.id=id,.side=p,.target_base=n};
        for(int i=0;i<n;i++)r->target_slots[i]=(1-p)|((5*spell+i)<<8);
        PcTrigger *saved=pc_swap_list_owner(r);
        data_ov002_022cd744[p]=1;
        for(int side=0;side<2;side++)for(int i=0;i<5;i++){
            Ov002Slot *v=&d.players[side].slots[5*spell+i];
            int taken=bits>>(5*side+i)&1;
            v->flags=taken && (i&1)?4:0;
            v->card.id=taken && !(i&1)?0x1234:0;
        }
        PcFit *filter=spell?func_ov002_02244b08:func_ov002_022423dc;
        unsigned mask=raw_mask(r,spell?seismic:ground);
        assert(func_ov002_02257750(r,filter)==mask);
        unsigned seed=bits*1234567u+n;
        memcpy(&d.randomSeed,&seed,4);
        d.selectionPlayer=d.selectedPlayer=-1;
        d.selectionKind=10;d.selectionDone=0;
        func_ov002_022593a8(p,id,filter);
        assert(d.selectionPlayer==p && pc_swap_list_owner(saved)==r);
        if(!mask){
            assert(!d.selectionDone && d.selectedPlayer==-1 && d.selectionKind==10);
            empty++;
        }else{
            int side=(mask&(0x7ffu<<((1-p)*16)))?1-p:p;
            int choices[11],len=0;
            for(int i=0;i<11;i++)if(mask&(1u<<(16*side+i)))choices[len++]=i;
            seed=seed*0x343fd+0x269ec3;
            int choice=choices[(len*((seed>>16)&32767))>>15];
            assert(d.selectionDone==1 && d.selectionKind==0 && d.selectedPlayer==side);
            assert(d.selectedArea==(unsigned)choice && !d.selectedIndex && d.selectedAction==11);
        }
        assert((unsigned)d.randomSeed==seed);
        total++;
    }
    assert(empty && empty<total);
    printf("linked AI slots %d decisions including %d empty masks\n",total,empty);
}
