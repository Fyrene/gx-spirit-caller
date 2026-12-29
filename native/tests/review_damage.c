#include "list_owner.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include "game/ov002_battle.h"
#include "command_queue.h"
#include "card_list_storage.h"
#include "state/departure.h"
#include <stdio.h>
#include <stddef.h>
#include <string.h>

extern PcCommandQueue gOv002_CommandQueue;
void Ov002_RecordBattleDamage(Ov002BattleCard *,Ov002BattleCard *,int);
int Ov002_GetDirectAttackEffectMode(int,int,int);
void Ov002_CommandSaveBattleSlot(void);
void Ov002_CommandRecordFusionMaterial(void);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
_Static_assert(sizeof(PcCommand)==8 && offsetof(PcCommandQueue,active)==0x80c &&
               offsetof(PcCommandQueue,next)==0x810,"EUR command queue");
_Static_assert(offsetof(Ov002Duel,records)==0x10e4 && sizeof(Ov002CardRecord)==4 &&
               offsetof(Ov002Player,graveCount)==20 && offsetof(Ov002Slot,counter)==12,
               "EUR card records");
int main(int argc,char **argv)
{
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    Ov002Duel *d=&gOv002_Duel;
    PcCommandQueue *q=&gOv002_CommandQueue;
    Ov002Battle *b=&gOv002_Battle;
    for(int p=0;p<2;p++){
        for(int i=0;i<5;i++){
            memset(d,0,sizeof *d);
            Ov002Slot *self=&d->players[p].slots[i];
            self->active=1;
            self->card.id=0x1af1;
            for(int j=-1;j<10;j++){
                Ov002Slot *other=d->players[1-p].slots;
                if(j>=0) other[j].card.id=4507;
                CHECK(Ov002_GetDirectAttackEffectMode(p,i,1)==(j!=4-i && j!=9-i));
                if(j>=0) other[j].card.id=0;
            }
            for(int k=0;k<2;k++){
                *b=(Ov002Battle){0};
                b->sides[p].player=p;
                b->sides[p].slot=i;
                b->sides[1-p].player=1-p;
                b->sides[1-p].slot=4-i;
                d->players[1-p].slots[11].chain=1;
                d->nodes[1]=(Ov002Node){.pair=0x1930};
                b->damage[0].amount=k?p:700;
                Ov002_RecordBattleDamage(&b->sides[p],&b->sides[1-p],k?1:400);
                int n=(k && !p)?0:1;
                CHECK(b->damage[n].target==p);
                CHECK(b->damage[n].targetSlot==((k && p)?5:i));
            }
            *q=(PcCommandQueue){.current={p<<15,i,p,0},.next=1,.active=1};
            b->player=p;
            b->sides[0].unk34=1;
            b->sides[1].unk34=0;
            self->counter=900+i;
            Ov002_CommandSaveBattleSlot();
            CHECK(!q->active && !self->card.id && !self->counter);
            CHECK(gOv002_SavedBattleSlots[p].card.used && gOv002_SavedBattleSlots[p].counter==900u+i);
        }
        for(int id=1;id<=255;id+=127){
            memset(d,0,sizeof *d);
            d->records[id].id=4507+id;
            *q=(PcCommandQueue){.current={p<<15,0x10,p,id},.active=1};
            Ov002_CommandRecordFusionMaterial();
            Ov002CardWord w=gOv002_CardListCards[p];
            CHECK(!q->active && w.id==4507u+id && w.index==(unsigned)id/2 && w.player==(unsigned)id%2);
        }
    }
    CardData_Free();
    puts("110 opposing columns, 20 damage redirects, 10 saved slots, 6 copy lookups");
}
