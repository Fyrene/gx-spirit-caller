#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "battle/move.h"
#include "list_owner.h"
#include "command_queue.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#define D data_ov002_022cf16c
extern PcCommandQueue data_ov002_022ce950;
extern int func_ov002_022555a4(void);
extern u32 Ov002_MoveSlotsByEffect(Card021c1e44 *, u32, int, int);
extern void Ov002_QueueCommand(u16,u16,u16,u16);
extern void Ov002_WriteSlotFlag(int,int,int,int);
/* REFERENCE */
typedef struct {
    Ov002Duel duel;
    PcCommandQueue queue;
    LegacyEvents events;
    int result;
} Trace;
static Trace expected,actual;
static void run(int pc,int s,int j,int dest,int bits,int id){
    memset(&D,0,sizeof D);
    data_ov002_022ce288=(LegacyEvents){0};
    data_ov002_022ce950=(PcCommandQueue){.active=1};
    D.players[0].lifePoints=D.players[1].lifePoints=8000;
    D.turnPlayer=bits&1;
    Ov002Player *r=&D.players[s];
    Ov002Slot *src=&r->slots[j];
    src->card=(Ov002CardWord){.id=id,.player=s,.index=17};
    D.records[34+s].id=id;
    src->flags=0x400 | ((bits&2)?64:0);
    src->active=!!(bits&4);
    src->chain=1;
    D.nodes[1]=(Ov002Node){.pair=0x1472,.kind=5,.value=(dest<<8)|s};
    unsigned char *at=(unsigned char *)r+0x30+dest*20;
    u32 value=(bits&8)?0x1472:0;
    memcpy(at,&value,4);
    value=(bits&16)?1u<<20:0;
    memcpy(at+16,&value,4);
    Trace *out=pc?&actual:&expected;
    out->result=pc?func_ov002_022555a4():eur();
    out->duel=D;
    out->queue=data_ov002_022ce950;
    out->events=data_ov002_022ce288;
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    CardData_Load(1);
    int ids[]={0x1472,0x1636,0x172f,0x1809,0x1aca};
    int cases=0,flags=0,queued=0;
    for(int s=0;s<2;s++)for(int j=0;j<5;j++)for(int dest=5;dest<=16;dest++)
    for(int b=0;b<32;b++)for(int k=0;k<5;k++){
        run(0,s,j,dest,b,ids[k]);
        run(1,s,j,dest,b,ids[k]);
        assert(!memcmp(&actual,&expected,sizeof actual));
        cases++;
        queued+=actual.queue.count!=0;
        for(unsigned n=0;n<actual.queue.count;n++){
            PcCommand cmd=actual.queue.entries[n];
            if((cmd.number&0x7fff)==0x2a && cmd.kind==dest && cmd.id==20 && cmd.flags==1)
                flags++;
        }
    }
    assert(flags && queued>flags);
    printf("linked trap scans %d queues %d destination flags %d\n",cases,queued,flags);
    CardData_Free();
}
