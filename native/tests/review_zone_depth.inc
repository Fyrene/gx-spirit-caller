#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "card_assets.h"
#include "records.h"
#include "main_phase.h"
#include "links/dispatch.h"
#include "command_queue.h"
#define E data_ov002_022ce288
#define R E.reactions
#define D data_ov002_022cf16c
extern int data_ov002_022cd73c[];
extern PcCommandQueue data_ov002_022ce950;
extern int func_ov002_021b1254(void),func_ov002_02259420(int,int,unsigned);
extern void func_ov002_02259834(void);
static int active,shows,menus,queries;
static unsigned depths;
static u32 flags;
static PcTrigger *last;
/* Supply availability, observe both UI requests and stop at the two
 * predicates that receive the previous record from the zone query. */
int func_ov002_02245f18(PcTrigger *p,int side,int mode){
    assert(p==last && side==active && (unsigned)mode<=1);
    return 1;
}
static void show(const char *text,int mode){
    assert(text[0] && (mode==2 || mode==3));
    shows++;
}
int func_ov002_0229ade0(int command,int a,int b,int c){
    assert(command==3 && !a && !b && !c);
    menus++;
    return 1;
}
static int offer(PcTrigger *p,int side){
    const int controllers[2]={0};
    assert(E.depth==(int)E.secondary_count && E.depth>=1 && E.depth<16);
    assert(p==last && p==&E.entries[31+E.depth]);
    active=data_ov002_022cd73c[1]=side;
    return pc_chain_response(p,side,&E,controllers,2,&flags,NULL,show);
}
int func_ov002_021fbf74(int p,int owner,int slot,ReactionCard *prev){
    assert(p==active && (void *)prev==last);
    queries++;
    return (owner+slot)&1;
}
int func_ov002_021fc0c8(int p,int index,ReactionCard *prev){
    assert(p==active && (void *)prev==last);
    queries++;
    return index&1;
}
static PcChain chain={.flags=&flags,.offer=offer,.highlight=pc_chain_highlight,.dispatch=pc_chain_dispatch};
static void tick(void){assert(pc_build_chain(&E,&chain));}
static void open_menu(void){
    assert(R.reserved==2);
    D.dialogResult=1;
    tick();
    assert(R.reserved==10);
    tick();
    assert(R.reserved==11 && D.selectionKind==5 && !D.selectionDone);
    assert(func_ov002_021b1254() && D.selectionActive);
    depths|=1u<<E.depth;
    /* The borrowed owner must not replace the preceding chain entry. */
    PcTrigger *old=pc_swap_list_owner(&E.entries[0]);
    int start=queries;
    for(int p=0;p<2;p++){
        D.players[p].handCount=3;
        for(int i=0;i<5;i++)
            assert(func_ov002_02259420(p,11,i)==(p==active && i==1?8:0));
        for(int j=0;j<=10;j++)
            assert(func_ov002_02259420(p,0,j)==(((p+j)&1)?8:0));
    }
    assert(queries-start==25 && pc_swap_list_owner(old)==&E.entries[0]);
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);CardData_Load(1);
    int cases=0;
    for(int p=0;p<2;p++)for(int n=1;n<=16;n++)for(int reject=-1;reject<n;reject++){
        memset(&D,0,sizeof D);memset(&E,0,sizeof E);
        memset(&data_ov002_022ce950,0,sizeof data_ov002_022ce950);
        D.players[0].lifePoints=D.players[1].lifePoints=8000;
        E.secondary_count=n;E.chain_active=1;D.turnPlayer=p;
        for(int j=0;j<n;j++)
            E.entries[32+j]=(PcTrigger){.id=0xfa7,.index=2+j,.side=p,.mode=2,.slot=14};
        int size=n-(reject>=0);
        last=&E.entries[31+size];
        for(int i=0;E.chain_active && E.chain_step!=11;i++){
            assert(i<160);
            if(E.chain_step==6 && E.entries[32+E.depth].index==reject+2)
                E.entries[32+E.depth].disabled=0;
            tick();
        }
        assert(E.depth==size && E.secondary_count==(unsigned)size);
        if(!size){assert(!E.chain_active);continue;}
        assert(last->index==n+1-(reject==n-1));
        tick();
        if(size==16){assert(E.resolving && !E.chain_active);continue;}
        for(int who=0;who<2;who++){
            assert(E.chain_step==(who?14:12) && active==(who?p:1-p));
            for(int j=0;j<2;j++){
                open_menu();
                func_ov002_02259834();
                assert(!func_ov002_021b1254() && !D.selectionKind);
                tick();
                assert(R.reserved==5);
                tick();
            }
            D.dialogResult=0;
            tick();
            tick();
            cases++;
        }
        assert(E.resolving && !E.chain_active);
    }
    assert(cases==600 && shows==3*cases && menus==2*cases && queries==50*cases && depths==0xfffe);
    printf("zone offers %d menus %d previous checks %d\n",cases,menus,queries);
}
