#undef NDEBUG
#include <assert.h>
#include <string.h>
#include "card.h"
#include "card_assets.h"
#include "records.h"
#include "chain.c"
extern LegacyEvents data_ov002_022ce288;
#define Q data_ov002_022ce288
#define D data_ov002_022cf16c
static int attempts;
static int stopped;
static void append(int mode,u32 packed,int index,u32 value){
    assert(mode==1 && value==(unsigned)attempts && (u16)packed==0x1771);
    int p=packed>>31;
    assert(index==2+p && (packed&0x7fe0ffff)==0x201771);
    assert(D.players[p].slots[(packed>>16)&31].card.id==0x1771);
    if(attempts)assert(p!=D.turnPlayer);
    attempts++;
    PcInsertResult r=pc_insert_trigger(Q.entries+32,16,&Q.secondary_count,1,packed,index,value);
    assert(r==PC_FULL || r==PC_INSERTED);
    stopped+=r==PC_FULL;
}
#define func_ov002_021e2e80 append
/* STEPS */
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db; CardData_SetWork(&db); CardData_Load(-1);
    assert(Card_IsMonster(0x1771) && Card_IsMonster(0x0fa7));
    int total=0,full=0;
    for(int count=1;count<=16;count++)for(int turn=0;turn<2;turn++)
    for(int a=0;a<5;a++)for(int b=0;b<5;b++)for(int mask=0;mask<8;mask++){
        LegacyEvents expected;
        for(int pc=0;pc<2;pc++){
            memset(&D,0,sizeof D);memset(&Q,0,sizeof Q);
            Q.depth=Q.secondary_count=count; Q.chain_step=11;
            D.turnPlayer=turn;
            for(int j=0;j<count;j++)Q.entries[32+j]=(PcTrigger){.id=0xfa7,.index=20+j};
            for(int p=0;p<2;p++){
                Ov002Player *r=&D.players[p];r->lifePoints=8000;
                Ov002Slot *s=&r->slots[p?b:a];
                s->card.id=0x1771;s->card.index=1;s->card.player=p;
                s->active=1;s->flags=(mask>>p&1)*2;
                D.records[2+p].id=0x1771;
            }
            if(mask&4){
                Ov002Slot *s=&D.players[0].slots[5];
                s->card.id=0x13f2;s->active=1;s->card.index=2;D.records[4].id=0x13f2;
            }
            attempts=stopped=0;
            int result=pc?current(&Q):original(&Q);
            int want=count==16 || (mask&4)?0:2-(mask&1)-((mask>>1)&1);
            if(attempts!=want){fprintf(stderr,"count %d mask %d got %d expected %d\n",count,mask,attempts,want);abort();}
            assert(result==!!want);
            assert(stopped==(count+want>16));
            assert(Q.secondary_count==(unsigned)(count+want>16?16:count+want));
            if(!pc)expected=Q;
            else {assert(!memcmp(&expected,&Q,sizeof Q));total++;full+=count+attempts>16;}
        }
    }
    printf("knight %d paired, %d beyond capacity\n",total,full);
}
