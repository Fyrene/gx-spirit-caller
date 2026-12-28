#include "slot_pair.h"
#include "activate/checks.h"
#include "duel_trigger.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>

int main(int argc,char **argv)
{
    if(argc!=2 || !card_open_eur(argv[1])) return 2;
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    unsigned misses=0,trials=0;
    for(int p=0;p<2;p++) for(int j=0;j<5;j++) for(int k=0;k<2;k++)
    for(int state=0;state<4;state++){
        Ov002Duel *d=&data_ov002_022cf16c;
        memset(d,0,sizeof *d);
        PcTrigger t={.id=0x1ad6+k,.side=p,.slot=j};
        Ov002Player *r=&d->players[p];
        r->deckCount=1;
        r->deck[0].id=0x17d2;
        r->slots[j].card.id=t.id;
        r->slots[j].active=1;
        r->slots[j].chain=state?1:0;
        d->nodes[1].kind=12;
        d->nodes[1].next=state>=2?255:0;
        d->nodes[255].kind=13;
        d->nodes[255].pair=state==2?0:0x104;
        unsigned expected=state<2?0xffff:d->nodes[255].pair;
        if(func_ov002_021b3958(p,j)!=expected) return 3;
        int absent=check_func_ov002_021fffa8(&t,NULL);
        int present=check_func_ov002_0220db18(&t,NULL);
        misses+=(absent!=(state<2))+(present!=(state>=2));
        trials+=2;
    }
    printf("Slot pair: %u checks, %u differences\n",trials,misses);
    CardData_Free();
    return misses!=0;
}
