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
static int keys[4],owners[4],positions[4],expected_n;
static void expect(int side,int slot,int key){
    assert(expected_n<4);
    owners[expected_n]=side;
    positions[expected_n]=slot;
    keys[expected_n++]=key;
}
static int attempts;
static int stopped;
static void append(int mode,u32 packed,int index,u32 value){
    assert(mode==1 && value==(unsigned)attempts && (u16)packed==0x1771);
    int p=packed>>31;
    assert(attempts<expected_n && index==keys[attempts]);
    assert(p==owners[attempts] && ((packed>>16)&31)==(unsigned)positions[attempts]);
    assert((packed&0x7fe0ffff)==0x201771);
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
    /* The assembler exports two labels inside Battle. Compare loaded
     * addresses so the compiler cannot assume disjoint C globals. */
    void *volatile saved_cards[]={&gOv002_SavedBattleSlots,&gOv002_SavedTargetSlot};
    for(int j=0;j<2;j++)assert(saved_cards[j]==(void *)&gOv002_Battle.cards[j]);
    int total=0,full=0;
    for(int saved=0;saved<4;saved++)for(int swap=0;swap<=(saved!=0);swap++)
    for(int overlap=0;overlap<=(saved!=0);overlap++)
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
            /* Either the same copy as a field slot or a distinct saved copy.
             * Put a distinct copy under the opposite controller. */
            memset(&gOv002_Battle,0,sizeof gOv002_Battle);
            expected_n=0;
            for(int i=0;i<2;i++){
                int p=turn^i,j=p^swap,slot=p?b:a;
                int owner=overlap?p:1-p,index=overlap?1:3;
                int saved_slot=overlap?slot:(slot+1)%5;
                gOv002_Battle.side[j]=p;
                gOv002_Battle.slot[j]=saved_slot;
                if(saved>>j&1){
                    gOv002_Battle.cards[j].info=(struct Word){.id=0x1771,.flag=owner,.value=index};
                    D.records[2*index+owner].id=0x1771;
                }
                if(count==16 || (mask&4))continue;
                if(!(mask>>p&1))expect(p,slot,2+p);
                if(saved>>j&1)expect(p,saved_slot,2*index+owner);
            }
            attempts=stopped=0;
            int result=pc?current(&Q):original(&Q);
            int want=expected_n;
            if(attempts!=want){fprintf(stderr,"count %d mask %d got %d expected %d\n",count,mask,attempts,want);abort();}
            assert(result==!!want);
            assert(stopped==(count+want>16?count+want-16:0));
            assert(Q.secondary_count==(unsigned)(count+want>16?16:count+want));
            if(!pc)expected=Q;
            else {assert(!memcmp(&expected,&Q,sizeof Q));total++;full+=count+attempts>16;}
        }
    }
    assert(total==83200 && full==3250);
    printf("knight %d paired, %d beyond capacity\n",total,full);
}
