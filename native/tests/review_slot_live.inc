#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "links/slot_selection.h"
#include "effects/effects.h"
#include "list_owner.h"
extern int gOv002_PlayerTypes[];
extern PcFit Ov002_FitsFreeZoneExceptLast,Ov002_FitsUnusedOpponentSpellZone;
#define d gOv002_Duel
/* FILTERS */
static int ground(void *owner,int side,int slot){return eur_ground(owner,side,slot);}
static int seismic(void *owner,int side,int slot){return eur_seismic(owner,side,slot);}
_Static_assert(sizeof(Ov002Player)==0x868 && sizeof(Ov002Slot)==20 &&
               offsetof(Ov002Duel,players[0].slots[0].flags)==0x40 &&
               offsetof(Ov002Duel,players[0].slots[0].card)==0x30 &&
               offsetof(Ov002Duel,selectionPlayer)==0x1d6c &&
               offsetof(PcTrigger,target_slots[2])==12,"EUR routing views");
extern int gOv002_AiState;
static unsigned bits22,visits;
static PcTrigger *initial,*replacement;
static int scripted(void *owner,int side,int slot){
    assert(owner==initial && visits==(unsigned)(11*side+slot));
    if(visits==bits22%22)assert(pc_swap_list_owner(replacement)==initial);
    /* Change both publication words while the walker is active. */
    gOv002_AiState=d.selectionPlayer=-2;
    return bits22>>visits++&1 ? (side?-7:2):0;
}
static void every_mask(void){
    memset(&d,0,sizeof d);
    initial=&gOv002_Chain.entries[32];
    replacement=initial+1;
    for(int p=0;p<2;p++){
        gOv002_PlayerTypes[p]=1;
        for(int i=0;i<11;i++)
            d.players[p].slots[i].card=(Ov002CardWord){.id=0xfa7,.player=p,.index=i+1};
    }
    unsigned total=0;
    for(bits22=0;bits22<(1u<<22);bits22++)for(int p=0;p<2;p++){
        unsigned seed=bits22*1234567u+p;
        memcpy(&d.randomSeed,&seed,4);
        int kind=(p^(bits22&1))?10:8;
        d.selectionKind=kind;
        d.selectionDone=0;
        d.selectedPlayer=-1;
        visits=0;
        pc_swap_list_owner(initial);
        unsigned want=(bits22&2047)|((bits22>>11)<<16);
        assert(raw_mask(initial,scripted)==want && visits==22 && pc_list_owner()==replacement);
        visits=0;
        pc_swap_list_owner(initial);
        assert(Ov002_GetSlotMaskWhere(initial,scripted)==want && visits==22 && pc_list_owner()==replacement);
        visits=0;
        pc_swap_list_owner(initial);
        if(d.selectionKind==10)Ov002_StartKind10SlotSelection(p,0x1432,scripted);
        else Ov002_StartSlotSelection(p,0x1432,scripted);
        assert(visits==22 && pc_list_owner()==replacement);
        assert(d.selectionPlayer==p && gOv002_AiState==p);
        if(!want){
            assert(!d.selectionDone && d.selectedPlayer==-1 && d.selectionKind==kind);
        }else{
            int side=want&(2047u<<(16*(1-p)))?1-p:p;
            int choices[11],n=0;
            for(int i=0;i<11;i++)if(want&(1u<<(16*side+i)))choices[n++]=i;
            seed=seed*0x343fd+0x269ec3;
            int result=choices[(n*((seed>>16)&32767))>>15];
            assert(d.selectionDone==1 && !d.selectionKind && d.selectedPlayer==side);
            assert(d.selectedArea==(unsigned)result && !d.selectedIndex && d.selectedAction==11);
            assert(d.selectedId==0xfa7 && d.selectedCopy==2*(result+1)+side);
        }
        assert((unsigned)d.randomSeed==seed);
        total++;
    }
    assert(total==8388608);
    printf("slot fallback %u decisions with owner changes\n",total);
}
int main(void){
    int total=0,empty=0;
    for(int spell=0;spell<2;spell++)for(int p=0;p<2;p++)
    for(int bits=0;bits<1024;bits++)for(int n=0;n<3;n++){
        int id=spell?0x1aa9:0x1432;
        PcTrigger *r=&gOv002_Chain.entries[32+bits%16];
        *r=(PcTrigger){.id=id,.side=p,.target_base=n};
        for(int i=0;i<n;i++)r->target_slots[i]=(1-p)|((5*spell+i)<<8);
        PcTrigger *saved=pc_swap_list_owner(r);
        gOv002_PlayerTypes[p]=1;
        for(int side=0;side<2;side++)for(int i=0;i<5;i++){
            Ov002Slot *v=&d.players[side].slots[5*spell+i];
            int taken=bits>>(5*side+i)&1;
            v->flags=taken && (i&1)?4:0;
            v->card.id=taken && !(i&1)?0x1234:0;
        }
        PcFit *filter=spell?Ov002_FitsUnusedOpponentSpellZone:Ov002_FitsFreeZoneExceptLast;
        unsigned mask=raw_mask(r,spell?seismic:ground);
        assert(Ov002_GetSlotMaskWhere(r,filter)==mask);
        unsigned seed=bits*1234567u+n;
        memcpy(&d.randomSeed,&seed,4);
        d.selectionPlayer=d.selectedPlayer=-1;
        d.selectionKind=10;d.selectionDone=0;
        Ov002_StartKind10SlotSelection(p,id,filter);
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
    every_mask();
}
