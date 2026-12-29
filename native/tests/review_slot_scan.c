/* Run complete scan bodies with the canonical queue and card services. */
#include "list_owner.h"
#include "command_queue.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
extern int Ov002_TriggerMarkedCardEffect(int), Ov002_ApplyMagicalThorn(void), Ov002_TriggerStandbyLevelUpEffects(unsigned);
extern void Ov002_UpdateCastleOfDarkIllusions(int,int,int);
extern PcCommandQueue gOv002_CommandQueue;
#define CHECK(x) do { if(!(x)) { fprintf(stderr,"scan:%d\n",__LINE__);return 1; } } while(0)
int main(int argc,char **argv)
{
    CHECK(argc==3 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    FILE *f=fopen(argv[2],"wb");
    CHECK(f);
    Ov002Duel *d=&gOv002_Duel;
    LegacyEvents *e=&gOv002_Chain;
    PcCommandQueue *q=&gOv002_CommandQueue;
    static const unsigned short ids[]={0x17d1,0x17d5,0x17d9,0x1812,0x1814,0x1817,
        0x1822,0x185e,0x1ad6,0x1ad7,0x1adc,0x1add,4507};
    for(int test=0;test<4;test++){
        unsigned calls=0,commands=0,events=0,results=0,added=0,counters=0;
        for(unsigned n=0;n<2080;n++){
            memset(d,0,sizeof *d);
            memset(e,0,sizeof *e);
            memset(q,0,sizeof *q);
            q->active=1;
            unsigned side=n&1, index=(n/2)%5, id=ids[n%13];
            d->players[0].lifePoints=d->players[1].lifePoints=8000;
            if(n%3) for(unsigned p=0;p<2;p++) {
                d->players[p].deckCount=1;
                d->players[p].deck[0]=(Ov002CardWord){.id=0x17d2,.player=p,.index=12};
                d->records[24+p].id=0x17d2;
            }
            d->turnPlayer=(n>>2)&1;
            d->scanIndex=(n/5)%8;
            for(unsigned p=0;p<2;p++)for(unsigned j=0;j<10;j++){
                Ov002Slot *s=&d->players[p].slots[j];
                s->card.id=j>=5?0x1306:id;
                s->card.player=p;
                s->card.index=2+j;
                d->records[2*(2+j)+p].id=s->card.id;
                s->active=(n+j+p)%3;
                s->flags=(((n>>3)+3*j+p)&7)<<1;
                if((n+j)%3) s->flags|=32;
                if((n+p)%5==0) s->flags|=64;
                if(n%7==0) s->active=0;
                if(n%11==0) s->flags=0;
                if(n%17==0) s->card.id=0;
                s->counter=(n+j+2*p)%6;
            }
            if(test==1 && n%4<2) {
                unsigned other=side^1, target=(index+1)%5;
                Ov002Slot *src=&d->players[side].slots[index];
                Ov002Slot *dst=&d->players[other].slots[target];
                src->card.id=0xff9;
                src->flags=32;
                dst->card.id=6341;
                d->records[2*(index+2)+side].id=src->card.id;
                d->records[2*(target+2)+other].id=dst->card.id;
                dst->active=1;
                dst->flags=0;
                dst->chain=255;
                d->nodes[255].kind=7;
                d->nodes[255].pair=side|(index<<8);
            }
            int result=0;
            switch(test){
            case 0: result=Ov002_TriggerMarkedCardEffect((n&2)?id:0x1306);break;
            case 1: Ov002_UpdateCastleOfDarkIllusions(side,index,(n>>5)&1);break;
            case 2: result=Ov002_ApplyMagicalThorn();break;
            case 3: result=Ov002_TriggerStandbyLevelUpEffects(side);break;
            }
            CHECK(q->count<=256 && e->primary_count<32 && !e->secondary_count);
            CHECK(fwrite(&result,sizeof result,1,f)==1 && fwrite(d,sizeof *d,1,f)==1 &&
                  fwrite(e,sizeof *e,1,f)==1 && fwrite(q,sizeof *q,1,f)==1);
            for(unsigned k=0;k<q->count;k++){
                unsigned code=q->entries[k].number&0x7fff;
                added+=code==0x36;
                counters+=code==0x3b;
            }
            calls++; commands+=q->count; events+=e->primary_count; results+=result!=0;
        }
        printf("%d: %u calls, %u commands, %u triggers, %u nonzero\n",test,calls,commands,events,results);
        fflush(stdout);
        if(test==1){
            printf("%u added effects, %u counter updates\n",added,counters);
            CHECK(added && counters);
        }
        if(test!=1) CHECK(results && results<calls);
        if(test==0 || test==3) CHECK(events>0 && events<calls);
        if(test!=3) CHECK(commands);
    }
    CHECK(!fclose(f));
    CardData_Free();
    return 0;
}
