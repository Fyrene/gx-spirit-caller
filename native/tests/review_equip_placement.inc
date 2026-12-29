#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "card_assets.h"
#include "records.h"
#include "list_owner.h"
#include "command_queue.h"
#define D gOv002_Duel
#define E gOv002_Chain
#define Q gOv002_CommandQueue
extern PcCommandQueue Q;
extern void Ov002_CommandPlaceSpellOrTrap(void);
extern void Ov002_CommandClearSlotFlagOne(void);
extern void Ov002_CommandLinkSlots(void);
extern void Ov002_CommandSetPlayerFlag(void);
extern void Ov002_CommandFlipCard(void);
extern int Ov002_CanActivateCollectedPower(void);
extern int Ov002_CanRetargetEquip(int,int,int,int);
extern void Ov002_PlaceSelectedSpellOrTrap(int,int,void *);
extern void Ov002_ActivateSelectedFieldCard(int);
extern int Ov002_StartPendingChain(void);
extern unsigned Card_GetIcon(int);
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);
    int n=0;
    for(int p=0;p<2;p++)for(int j=5;j<10;j++)for(int t=0;t<5;t++)
    for(int flip=0;flip<2;flip++)for(int depth=1;depth<=16;depth++)
    for(int different=0;different<=(depth>1);different++){
        memset(&D,0,sizeof D);
        memset(&E,0,sizeof E);
        memset(&Q,0,sizeof Q);
        D.turnPlayer=p;
        D.players[0].lifePoints=D.players[1].lifePoints=8000;
        int id=0x1318;
        assert(Card_GetIcon(id)==3);
        D.players[p].handCount=1;
        D.players[p].hand[0]=(Ov002CardWord){.id=id,.index=1,.player=p};
        D.records[2+p].id=id;
        Ov002Slot *s=&D.players[p].slots[j],*target=&D.players[p].slots[t];
        target->card=(Ov002CardWord){.id=0xfa7,.index=2,.player=p};
        target->active=1;
        D.records[4+p].id=0xfa7;
        /* Leave a single spell zone free. */
        for(int k=5;k<10;k++)if(k!=j)D.players[p].slots[k].card.id=0x148d;
        D.selectedPlayer=D.selectionPlayer=p;
        D.selectedId=id;
        D.selectedCopy=2+p;
        D.selectedArea=11;
        Ov002_PlaceSelectedSpellOrTrap(!flip,0,NULL);
        assert(D.actionSlot==j && Q.count==1);
        Q.current=Q.entries[--Q.count];
        assert(Q.current.number==((p<<15)|0x50) && Q.current.kind==id &&
               Q.current.id==((j<<1)|p|(!flip<<14)) && Q.current.flags==2+p);
        Q.next=1;
        Ov002_CommandPlaceSpellOrTrap();
        assert(s->card.id==id && !D.players[p].handCount);
        Ov002_PlaceSelectedSpellOrTrap(!flip,0,NULL);
        if(flip){
            assert(!s->active && !Ov002_CanActivateCollectedPower());
            assert(!E.primary_count && !Q.count);
            D.selectedArea=j;
            E.reactions=(PcReactions){0};
            Ov002_ActivateSelectedFieldCard(0);
            assert(Q.count==1 && !s->active);
            Q.current=Q.entries[--Q.count];
            assert(Q.current.number==((p<<15)|0x35) && Q.current.kind==j &&
                   Q.current.id==1 && Q.current.flags==4);
            Q.next=1;
            Ov002_CommandFlipCard();
            Ov002_CommandFlipCard();
        }
        if(!flip){
            assert(Q.count==1);
            Q.current=Q.entries[--Q.count];
            assert(Q.current.number==((p<<15)|0x22) && Q.current.kind==26 && Q.current.id==1);
            Ov002_CommandSetPlayerFlag();
        }
        assert(D.players[p].slots[11].flags&(1u<<26));
        assert(E.primary_count==1 && Ov002_StartPendingChain() && E.secondary_count==1);
        PcTrigger equip=E.entries[32];
        assert(equip.id==id && equip.side==p && equip.slot==j && equip.index==2+p);
        assert(s->active && (s->flags&6)==2);
        assert(Ov002_CanActivateCollectedPower() && Ov002_CanRetargetEquip(p,j,p,t));
        PcChain chain={0};
        if(depth==1){
            /* Execute the flag cleanup of a higher link first. */
            E.secondary_count=2;
            E.resolution_step=100;
            E.entries[33]=equip;
            assert(pc_resolve_chain(&E,&chain) && Q.count==1);
            Q.current=Q.entries[--Q.count];
            assert(Q.current.number==((p<<15)|0x39) && Q.current.kind==j);
            E.entries[33]=(PcTrigger){0};
            unsigned serial=s->serial;
            Ov002_CommandClearSlotFlagOne();
            assert(s->serial==serial+1 && !(s->flags&6));
        }
        E.secondary_count=depth;
        E.resolution_step=6;
        E.result=0x80;
        PcTrigger *self=&E.entries[31+depth];
        *self=(PcTrigger){.id=0x148d,.side=1-p,.slot=5,.target_count=1,
            .target_slots={p|(t<<1)|((4+p)<<5)}};
        PcTrigger expected=equip;
        expected.target_count=1;
        if(different)expected.slot=5+(j-4)%5;
        if(depth>1)self[-1]=expected;
        if(!different)expected.target_slots[0]=self->target_slots[0];
        assert(pc_resolve_chain(&E,&chain) && E.result==0x7f);
        assert(pc_resolve_chain(&E,&chain));
        if(depth>1){
            assert(E.result==0x7e && !memcmp(&self[-1],&expected,sizeof expected));
            assert(pc_resolve_chain(&E,&chain) && E.resolution_step==7);
        }else{
            assert(E.result==0x7f && Q.count==1);
            PcCommand link=Q.entries[Q.count-1];
            assert(link.number==((p<<15)|0x42) && link.kind==(p|(j<<8)) &&
                   link.id==(p|(t<<8)) && link.flags==10);
            Q.current=link;
            Q.count--;
            Q.next=1; /* Resume after the screen animation. */
            Ov002_CommandLinkSlots();
            assert(target->chain && D.nodes[target->chain].kind==10 &&
                   D.nodes[target->chain].pair==link.kind);
            assert(pc_resolve_chain(&E,&chain) && E.result==0x7e);
            assert(pc_resolve_chain(&E,&chain) && E.resolution_step==7);
        }
        n++;
    }
    assert(n==3100);
    printf("equip placement and resolution %d\n",n);
}
