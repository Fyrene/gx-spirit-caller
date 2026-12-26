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
    extern int read_battle_side(void);
    read=read_battle_side();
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
