#include "pc/duel.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
extern int eur_attack(int,int,int,int,int),Ov002_CanAttackMonster(int,int,int,int,int);
extern int eur_controller(int,int,int),Ov002_GetSlotController(int,int,int);
_Static_assert(offsetof(Ov002Duel,nodes)==0x14e4 && sizeof(Ov002Node)==8 &&
               sizeof(Ov002Player)==0x868 && sizeof(Ov002Slot)==20,"EUR slot arrays");
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d row %u %s\n",__LINE__,rows,#x);return 1;} } while(0)
static unsigned rows;
static int check_pair(int p,int slot,int target,int mode,int controller){
    Ov002Duel *d=&data_ov002_022cf16c;
    static Ov002Duel initial,after;
    initial=*d;
    int a=controller?eur_controller(p,slot,mode):eur_attack(p,slot,1-p,target,mode);
    after=*d;
    *d=initial;
    int b=controller?Ov002_GetSlotController(p,slot,mode):Ov002_CanAttackMonster(p,slot,1-p,target,mode);
    CHECK(a==b && !memcmp(d,&after,sizeof after));
    *d=initial;
    rows++;
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    CardData_Load(1);
    Ov002Duel *d=&data_ov002_022cf16c;
    const int attackers[]={4507,0x14fe,0x1505,0x1644,0x1958,0x1a4e,0x1a79,0x1753,0x1744,
        0x1755,0x1756,0x1863,0x179d,0x1b7e};
    const int targets[]={0,4507,0x127d,0x127e,0x127f,0x12a5,0x154a,0x1399,0x13cd,0x164e,0x18b6};
    for(int p=0;p<2;p++) for(int i=0;i<5;i++) for(int j=0;j<5;j++)
    for(unsigned a=0;a<sizeof attackers/sizeof *attackers;a++)
    for(unsigned t=0;t<sizeof targets/sizeof *targets;t++) for(int mask=0;mask<8;mask++){
        memset(d,0,sizeof *d);
        Ov002Slot *from=&d->players[p].slots[i],*to=&d->players[1-p].slots[j];
        from->card.id=attackers[a];
        from->active=mask&1;
        from->counter=(a+t)%2;
        from->flags=(mask&4)?64:0;
        to->card.id=targets[t];
        to->active=(mask>>1)&1;
        to->value=(a+j)%2;
        to->flags=(mask&4)?2:0;
        d->players[1-p].slots[(j+1)%5].card.id=4507;
        for(int mode=0;mode<2;mode++) CHECK(!check_pair(p,i,j,mode,0));
    }
    unsigned attacks=rows;
    const int ids[]={0x11cf,0x1857,0x1925,0x1322,0x13ea,0x18bf,0x1a9c,4507};
    const int kinds[]={1,5,6,7,10};
    for(int p=0;p<2;p++) for(int i=0;i<5;i++) for(int j=0;j<5;j++)
    for(int k=0;k<5;k++) for(int a=0;a<8;a++) for(int mask=0;mask<16;mask++){
        memset(d,0,sizeof *d);
        Ov002Slot *from=&d->players[p].slots[i],*to=&d->players[1-p].slots[j];
        from->card.id=4507;
        from->card.player=mask&1;
        from->active=1;
        from->flags=(mask>>1)&1;
        from->chain=1;
        to->card.id=ids[a];
        to->active=(mask>>2)&1;
        to->counter=mask&1;
        to->flags=((mask>>3)&1)*64;
        d->nodes[1]=(Ov002Node){.kind=kinds[k],.pair=k<2?ids[a]:256*j+1-p,.value=mask&1,.next=255};
        d->nodes[255]=(Ov002Node){.kind=5,.pair=a%2?0x1857:4507,.value=1};
        for(int mode=0;mode<2;mode++) CHECK(!check_pair(p,i,j,mode,1));
    }
    CardData_Free();
    printf("%u attacks, %u controller queries matched EUR C and full duel state\n",attacks,rows-attacks);
    return 0;
}
