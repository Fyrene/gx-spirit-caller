/* Same board, actual EUR C gate and host gate, including rejection reason. */
#include "list_owner.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>

#include "attack/stats.h"
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
extern int data_ov002_022cd73c[];
extern int eur_attack_gate(int,int,int);
extern int Ov002_PassesAttackRestrictions(int,int,int);
_Static_assert(offsetof(Ov002Duel,unk1d80)==0x1d80,"reason field");
static int run(void){
    static Ov002Duel start,after;
    Ov002Duel *d=&data_ov002_022cf16c;
    int accepted=0,cases=0,prohibited=0,blocked=0,changed=0;
    int ids[]={4007,4507,5418,0x127d,0x11cd,0x1622,0x1636,0x1813,0x1a79,0x17c7};
    int life[]={499,500,501,999,1000,1001,8000};
    for(int p=0;p<2;p++)for(int slot=0;slot<5;slot++)
    for(int k=0;k<10;k++)for(int mode=0;mode<2;mode++)
    for(int j=0;j<7;j++){
        int plain=-1;
        for(int variant=0;variant<16;variant++){
            memset(d,0,sizeof *d);
            data_ov002_022cd73c[1]=p;
            d->unk1d80=0x75;
            d->players[p].lifePoints=life[j];
            d->players[1-p].lifePoints=8000;
            d->turnPlayer=p;
            d->phase=3;
            Ov002Slot *s=&d->players[p].slots[slot],*trap=&d->players[1-p].slots[9];
            s->card=(Ov002CardWord){.id=ids[k],.index=slot,.player=p};
            s->active=1;
            if(variant>0 && variant<=6){
                trap->card.id=0x1a19;
                trap->active=1;
                trap->counter=variant;
            }else if(variant==7){
                trap->card.id=0x1368;
                trap->active=1;
                trap->counter=ids[k];
            }else if(variant==8)d->players[p].handCount=1;
            else if(variant>=14){
                trap->card.id=0x131d;
                trap->active=1;
                d->players[p].deckCount=variant-14;
            }else if(variant>=9){
                unsigned bits[]={6,16,17,18,24};
                s->flags=1u<<bits[variant-9];
            }
            start=*d;
            int expect=eur_attack_gate(p,slot,mode);
            after=*d;
            *d=start;
            int got=Ov002_PassesAttackRestrictions(p,slot,mode);
            CHECK(got==expect && !memcmp(d,&after,sizeof after));
            if(!variant)plain=got;
            if(variant>0 && variant<=6 && plain && !got)changed++;
            accepted+=got;
            prohibited+=d->unk1d80==0x10;
            blocked+=d->unk1d80==0x13;
            cases++;
        }
    }
    printf("%d attack gates, %d accepted, %d prohibited, %d blocked, %d attribute reversals\n",
           cases,accepted,prohibited,blocked,changed);
    CHECK(accepted && prohibited && blocked && changed);
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    CHECK(!run());
    CardData_Free();
}
