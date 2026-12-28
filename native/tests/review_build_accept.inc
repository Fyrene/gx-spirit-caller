#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "card_assets.h"
#include "records.h"
#include "links/dispatch.h"
#include "command_queue.h"
#define E data_ov002_022ce288
#define R E.reactions
#define D data_ov002_022cf16c
extern PcCommandQueue data_ov002_022ce950;
extern int func_ov002_021e3dac(void);
extern void func_ov002_02259774(int,int,int,int);
extern int Card_IsMonster(int);
extern int Card_GetSpellSpeed(int);
static void tick(void){assert(func_ov002_021e3dac()==1);}

int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);
    /* A hand monster routed to primary placement has speed one. */
    assert(Card_IsMonster(0xfee) && Card_GetSpellSpeed(0xfee)==1);
    int ncases=0;
    for(int n=1;n<16;n++)for(int p=0;p<2;p++)for(int offer=0;offer<2;offer++)
    for(int path=0;path<4;path++)for(int pos=0;pos<5;pos++){
        memset(&D,0,sizeof D);memset(&E,0,sizeof E);
        memset(&data_ov002_022ce950,0,sizeof data_ov002_022ce950);
        D.players[0].lifePoints=D.players[1].lifePoints=8000;
        D.turnPlayer=p;
        E.secondary_count=E.depth=n;
        E.chain_active=1;E.chain_step=offer?14:12;
        R.reserved=11;R.blocked=1;
        PcTrigger *rows=E.entries+32;
        for(int i=0;i<n;i++)rows[i]=(PcTrigger){.id=0xfa7,.side=p,.slot=14,.index=20+i};
        PcTrigger previous[16];memcpy(previous,rows,sizeof previous);
        int side=offer?p:1-p;
        int id=path==0?0x1774:path==1?0x1318:path==2?0x1849:0xfa7;
        Ov002CardWord card={.id=id,.index=3,.player=side};
        D.records[6+side].id=id;
        D.selectionPlayer=side;
        if(path<2){
            D.players[side].handCount=pos+1;
            D.players[side].hand[pos]=card;
            func_ov002_02259774(side,11,pos,3);
        }else{
            int slot=path==2?5+pos:pos;
            D.players[side].slots[slot]=(Ov002Slot){.card=card,.active=path==3};
            func_ov002_02259774(side,slot,0,3);
        }
        assert(D.selectionDone && D.selectedId==id && D.selectedCopy==6+side);
        tick();
        assert(R.reserved==30 && E.secondary_count==(unsigned)n);
        tick();
        if(path==1){
            assert(R.reserved==31 && D.selectionDone && E.secondary_count==(unsigned)n);
            tick();
        }
        assert(E.chain_step==1 && R.result==1 && !D.selectionDone && E.depth==n);
        assert(!E.primary_count && E.secondary_count==(unsigned)n+1);
        assert(!memcmp(previous,rows,n*sizeof *rows));
        assert(rows[n].id==id && rows[n].index==6+side && rows[n].side==side);
        assert(rows[n].mode==(path==0?2:path==3?3:0));
        tick();
        assert(E.chain_step==2 && E.depth==n);
        ncases++;
    }
    assert(ncases==1200);
    printf("build accepted replies %d\n",ncases);
}
