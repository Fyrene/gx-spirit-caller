#include "storage_check.c"

extern int init_fit_tables(void);
extern int Ov002_EffectFitsSlot(void *,int,int);
extern int Ov002_CountFittingSlotsOf(void *,int);
extern int func_ov002_0225764c(void *,int,int);
extern unsigned char data_ov002_022ce288[];
extern int func_ov002_02215344(void *),func_ov002_02221a38(void *);
extern unsigned char data_ov002_022ce950[];
static int verify_queue(unsigned short *q,int player) {
    unsigned count;
    for (int op=0;op<2;op++) {
        memset(data_ov002_022ce950,0,0x80c);
        int result=op?func_ov002_02221a38(q):func_ov002_02215344(q);
        memcpy(&count,data_ov002_022ce950+0x808,4);
        VERIFY(!result && count==2);
        for (int i=0;i<2;i++) {
            unsigned short words[4];
            memcpy(words,data_ov002_022ce950+8+i*8,8);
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
    Ov002Player *side=data_ov002_022cf16c.players;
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
        VERIFY(func_ov002_0225764c(q,p,2));
        VERIFY(Ov002_EffectFitsSlot(q,p,2));
        side[p].slots[2].flags=4;
        VERIFY(!Ov002_EffectFitsSlot(q,p,2));
        VERIFY(Ov002_CountSlotsWhere(q,direct)==1 && Ov002_CountSlotsWhere(q,guarded)==1);
        VERIFY(!func_ov002_0225764c(q,p,2) && Ov002_CountFittingSlotsOf(q,p)==1);
        side[p].slots[2].flags=0;
        q[0]=0x184d;
        q[1]=1-p;
        VERIFY(Ov002_CountFittingSlotsOf(q,p)==2 && func_ov002_0225764c(q,p,4));
        side[p].slots[4].active=1;
        VERIFY(!Ov002_EffectFitsSlot(q,p,4));
        VERIFY(!func_ov002_0225764c(q,p,4) && Ov002_CountFittingSlotsOf(q,p)==1);
        q[0]=0x14f5;
        VERIFY(Ov002_CountFittingSlotsOf(q,p)==1 && func_ov002_0225764c(q,p,4));
        VERIFY(Ov002_EffectFitsSlot(q,p,4) && !Ov002_EffectFitsSlot(q,p,2));
        side[p].slots[4].value=1;
        VERIFY(!Ov002_CountFittingSlotsOf(q,p) && !func_ov002_0225764c(q,p,4));
        side[p].slots[4].value=0;
        int gate;
        memcpy(&gate,data_ov002_022ce288+0x5c0,4);
        VERIFY(gate==0);
    }
    return 0;
}
