#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "game/ov002_duel.h"
#include "game/ov002_battle.h"
#define OFFSET(t,f,n) _Static_assert(offsetof(t,f)==n,#t "." #f)
_Static_assert(sizeof(Ov002Player)==0x868 && sizeof(Ov002Duel)==0x1dc0,"duel");
_Static_assert(sizeof(Ov002Battle)==0x130 && sizeof(Ov002CardWord)==4,"battle");
OFFSET(Ov002Player,deck,0x260);
OFFSET(Ov002Player,grave,0x418);
OFFSET(Ov002Duel,phase,0x1cf8);
OFFSET(Ov002Duel,linked,0x1d0c);
OFFSET(Ov002Battle,sides,0x2c);
OFFSET(Ov002Battle,damage,0x9c);
extern void func_ov002_021ae7b8(void);
extern int Ov002_CountInGrave(int,unsigned);
extern void Ov002_PutOnTopOfDeck(int,const int *);
extern unsigned char data_ov002_022cf17c[],data_ov002_022cf180[];
extern unsigned char gOv002_BattleSides[],gOv002_BattleDamage[],data_ov002_022cd744[];
#define VERIFY(x) do { if (!(x)) return __LINE__; } while (0)
int check_duel_storage(void) {
    Ov002Duel *d=&data_ov002_022cf16c;
    Ov002Battle *b=&gOv002_Battle;
    int link=2,zero=0;
    memset(d,0xff,sizeof(*d));
    memset(b,0xff,sizeof(*b));
    memcpy(data_ov002_022cd744,&link,4);
    func_ov002_021ae7b8();
    VERIFY(d->linked==1 && d->phase==7 && !d->players[1].graveCount);
    VERIFY(!memcmp(gOv002_BattleSides,&zero,4) && !memcmp(gOv002_BattleDamage,&zero,4));
    b->sides[0].player=1;
    int read;
    memcpy(&read,gOv002_BattleSides,4);
    VERIFY(read==1);
    memcpy(data_ov002_022cd744,&zero,4);
    for (int side=0;side<2;side++) {
        int first=31+side,second=41+side,count=3;
        Ov002Player *p=&d->players[side];
        Ov002_PutOnTopOfDeck(side,&first);
        Ov002_PutOnTopOfDeck(side,&second);
        memcpy(&read,data_ov002_022cf17c+side*0x868,4);
        VERIFY(read==2 && p->deck[0].id==second && p->deck[1].id==first);
        memcpy(data_ov002_022cf180+side*0x868,&count,4);
        p->grave[0].id=p->grave[2].id=first;
        p->grave[1].id=second;
        VERIFY(Ov002_CountInGrave(side,first)==2 && Ov002_CountInGrave(side,second)==1);
    }
    func_ov002_021ae7b8();
    VERIFY(!d->linked && d->phase==7 && !d->players[0].deckCount && !d->players[1].graveCount);
    return 0;
}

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
