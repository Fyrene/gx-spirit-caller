#include "list_owner.h"
#include "duel_commands.h"
#include "command_queue.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
int eur_02262994(void),eur_02265d24(void);
int func_ov002_02262994(void),func_ov002_02265d24(void);
extern PcCommandQueue data_ov002_022ce950;
extern int data_ov002_022cd744[];
#define CHECK(x) do { if(!(x)) { fprintf(stderr,"turn:%d %s\n",__LINE__,#x);return 1; } } while(0)
int main(int argc,char **argv)
{
    CHECK(argc==4 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=3;
    CardData_Load(gSave.language);
    FILE *f=fopen(argv[2],"wb");
    CHECK(f);
    int ref=!strcmp(argv[3],"eur");
    Ov002Duel *d=&data_ov002_022cf16c;
    LegacyEvents *e=&data_ov002_022ce288;
    PcCommandQueue *q=&data_ov002_022ce950;
    static const int steps[]={0,1,2,3,4,5,6,7,8,9,0,1,2,3,10,20,21,30};
    unsigned calls=0,commands=0,events=0;
    for(unsigned t=0;t<sizeof steps/sizeof *steps;t++)for(unsigned n=0;n<128;n++){
        int mainphase=t>=10, step=steps[t], p=n&1;
        memset(d,0,sizeof *d);
        memset(e,0,sizeof *e);
        memset(q,0,sizeof *q);
        q->active=1;
        d->turnPlayer=p;
        d->phase=mainphase?(n&2?4:2):0;
        d->stepState=step;
        d->selectionDone=(n>>2)&1;
        d->selectedAction=n&8?12:11;
        d->dialogResult=n%3==0?3:n%3==1?5:1;
        e->pending=(n>>3)&1;
        data_ov002_022cd744[1-p]=1;
        data_ov002_022cd744[p]=(n>>4)&1;
        if(mainphase){
            if(step==1 || step==2)data_ov002_022cd744[p]=0;
            if(step==3)d->selectionDone=1;
            if(step==10)data_ov002_022cd744[p]=1;
        }
        for(int s=0;s<2;s++){
            Ov002Player *r=&d->players[s];
            r->lifePoints=8000;
            if(n&16){
                r->deckCount=1;
                r->deck[0]=(Ov002CardWord){.id=4507,.index=60,.player=s};
                d->records[120+s].id=4507;
            }
            if(n&32){
                Ov002Slot *slot=&r->slots[(n>>1)%5];
                slot->active=1;
                slot->card=(Ov002CardWord){.id=mainphase?0x1954:n&4?0x14c4:0x1a97,.index=10,.player=s};
                d->records[20+s].id=slot->card.id;
            }
            if(n&64){
                r->graveCount=1+n%5;
                for(unsigned j=0;j<r->graveCount;j++){
                    r->grave[j]=(Ov002CardWord){.id=j%2?4507:0x1984,.index=j,.player=s};
                    d->records[2*j+s].id=r->grave[j].id;
                }
            }
        }
        if(mainphase && step==0 && (n&8))d->players[p].slots[11].flags=1u<<24;
        int result=mainphase?(ref?eur_02265d24():func_ov002_02265d24()):
                            (ref?eur_02262994():func_ov002_02262994());
        CHECK(fwrite(&result,sizeof result,1,f)==1 && fwrite(d,sizeof *d,1,f)==1 &&
              fwrite(e,sizeof *e,1,f)==1 && fwrite(q,sizeof *q,1,f)==1);
        commands+=q->count;
        events+=e->primary_count;
        calls++;
    }
    for(unsigned n=0;n<2048;n++){
        unsigned copy=n&255, player=(n>>8)&1, reason=(n>>9)&1;
        memset(d,0,sizeof *d);
        memset(e,0,sizeof *e);
        memset(q,0,sizeof *q);
        q->active=1;
        d->turnPlayer=player;
        d->phase=n&1024?2:0;
        d->players[0].lifePoints=d->players[1].lifePoints=8000;
        d->players[player].deckCount=1;
        d->players[player].deck[0]=(Ov002CardWord){.id=4507,.index=copy>>1,.player=copy&1};
        d->records[copy].id=4507;
        unsigned other=1-player;
        unsigned which=copy==22+other?12:11;
        Ov002Slot *trap=&d->players[other].slots[5+n%5];
        trap->active=1;
        trap->card=(Ov002CardWord){.id=0x1353,.index=which,.player=other};
        d->records[2*which+other].id=0x1353;
        CHECK(Ov002_QueueDrawCards(player,1,reason)==1);
        CHECK(e->reactions.count==1 && e->reactions.kind[0]==25);
        CHECK(e->reactions.value[0]==(copy|(player<<9)|(reason<<10)));
        if(!d->phase){CHECK(e->primary_count==0);continue;}
        CHECK(e->primary_count==1 && e->entries[0].id==0x1353);
        CHECK(e->entries[0].value==((player<<9)|0x400));
    }
    puts("2048 draws with 1024 expected Appropriate triggers and 1024 draw-phase controls");
    CHECK(!fclose(f));
    CardData_Free();
    printf("%s %u states %u commands %u triggers\n",argv[3],calls,commands,events);
    CHECK(commands && events);
}
