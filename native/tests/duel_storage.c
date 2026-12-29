#include "storage_check.c"

extern int init_fit_tables(void);
extern int Ov002_EffectFitsSlot(void *,int,int);
extern int Ov002_CountFittingSlotsOf(void *,int);
extern int Ov002_EffectStillFitsSlot(void *,int,int);
extern unsigned char gOv002_Chain[];
extern int Ov002_ResolveApplyKindTwoToFittingSlots(void *),Ov002_ResolveApplyKindFiveToFittingSlots(void *);
extern unsigned char gOv002_CommandQueue[];
static int verify_queue(unsigned short *q,int player) {
    unsigned count;
    for (int op=0;op<2;op++) {
        memset(gOv002_CommandQueue,0,0x80c);
        int result=op?Ov002_ResolveApplyKindFiveToFittingSlots(q):Ov002_ResolveApplyKindTwoToFittingSlots(q);
        memcpy(&count,gOv002_CommandQueue+0x808,4);
        VERIFY(!result && count==2);
        for (int i=0;i<2;i++) {
            unsigned short words[4];
            memcpy(words,gOv002_CommandQueue+8+i*8,8);
            VERIFY(words[0]==(54|(player<<15)));
            VERIFY(words[1]==((op?5:2)<<8)+(i?4:2));
            VERIFY(words[2]==q[0] && words[3]==(op?player:0));
        }
    }
    return 0;
}
typedef int (*DuelFilter)(void *,int,int);
extern DuelFilter duel_filter(int);
extern int Ov002_CountSlotsWhere(void *,DuelFilter);
int check_fit_tables(void) {
    VERIFY(init_fit_tables());
    Ov002Player *side=gOv002_Duel.players;
    for (int p=0;p<2;p++) {
        unsigned short q[]={0x17b4,p};
        side[p].slots[2].card.id=123;
        side[p].slots[4].card.id=321;
        VERIFY(Ov002_CountFittingSlotsOf(q,p)==2 && !Ov002_CountFittingSlotsOf(q,1-p));
        DuelFilter direct=duel_filter(0x022575c8),guarded=duel_filter(0x0225764c);
        VERIFY(direct!=guarded);
        VERIFY(Ov002_CountSlotsWhere(q,direct)==2);
        VERIFY(Ov002_CountSlotsWhere(q,guarded)==2);
        VERIFY(!verify_queue(q,p));
        VERIFY(Ov002_EffectStillFitsSlot(q,p,2));
        VERIFY(Ov002_EffectFitsSlot(q,p,2));
        side[p].slots[2].flags=4;
        VERIFY(!Ov002_EffectFitsSlot(q,p,2));
        VERIFY(Ov002_CountSlotsWhere(q,direct)==1 && Ov002_CountSlotsWhere(q,guarded)==1);
        VERIFY(!Ov002_EffectStillFitsSlot(q,p,2) && Ov002_CountFittingSlotsOf(q,p)==1);
        side[p].slots[2].flags=0;
        q[0]=0x184d;
        q[1]=1-p;
        VERIFY(Ov002_CountFittingSlotsOf(q,p)==2 && Ov002_EffectStillFitsSlot(q,p,4));
        side[p].slots[4].active=1;
        VERIFY(!Ov002_EffectFitsSlot(q,p,4));
        VERIFY(!Ov002_EffectStillFitsSlot(q,p,4) && Ov002_CountFittingSlotsOf(q,p)==1);
        q[0]=0x14f5;
        VERIFY(Ov002_CountFittingSlotsOf(q,p)==1 && Ov002_EffectStillFitsSlot(q,p,4));
        VERIFY(Ov002_EffectFitsSlot(q,p,4) && !Ov002_EffectFitsSlot(q,p,2));
        side[p].slots[4].value=1;
        VERIFY(!Ov002_CountFittingSlotsOf(q,p) && !Ov002_EffectStillFitsSlot(q,p,4));
        side[p].slots[4].value=0;
        int gate;
        memcpy(&gate,gOv002_Chain+0x5c0,4);
        VERIFY(gate==0);
    }
    return 0;
}
