#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "card_assets.h"
#include "records.h"
#include "list_owner.h"
#include "command_queue.h"
#define D data_ov002_022cf16c
#define E data_ov002_022ce288
#define R E.reactions
#define Q data_ov002_022ce950
extern PcCommandQueue Q;
extern int func_ov002_021e73a4(void);
extern int func_ov002_02265d24(void),func_ov002_02299b5c(void),func_ov002_022663cc(void);
extern int data_ov002_022cd524[];
extern int Ov002_RunDamageStepRequest(int,int);
extern void Ov002_CommandDestroyInBattle(void);
extern void func_ov002_021e2b3c(void);
extern int Ov002_ListCards(int,int,int);
extern int gOv002_Battle[];
extern Ov002Slot gOv002_SavedBattleSlots,gOv002_SavedTargetSlot;
typedef struct {int side,slot,mode,key,id,pad[6],special,disabled,last;} Side;
extern Side gOv002_BattleSides[2];
_Static_assert(sizeof(Side)==0x38 && offsetof(Side,special)==0x2c,"battle sides");
static int (*phase)(void);
static void decline(void){
    R.step=2;
    D.dialogResult=0;
    assert(func_ov002_021e73a4() && R.step==50 && R.running);
    assert(func_ov002_021e73a4());
}
static void battle(int p,int owner,int a,int b,int round,int mask){
    gOv002_Battle[0]=p;
    gOv002_Battle[1]=1-p;
    gOv002_Battle[7]=a;
    gOv002_Battle[8]=b;
    for(int j=0;j<2;j++){
        int side=p^j,slot=j?b:a,index=2+2*round+j;
        Ov002Slot *s=j?&gOv002_SavedTargetSlot:&gOv002_SavedBattleSlots;
        int original=(mask&(1<<j))?owner:1-owner;
        *s=(Ov002Slot){.card={.id=0xfa7,.player=original,.index=index},.active=1};
        D.records[2*index+original].id=0xfa7;
        gOv002_BattleSides[side]=(Side){.side=side,.slot=slot,.key=2*index+original,.id=0xfa7,.special=1};
    }
    D.battleStep=10;
    D.battleStepState=0;
    for(unsigned i=1;i<=3;i++){
        assert(!phase());
        assert(D.battleStepState==i && D.battleStep==10);
    }
    assert(R.running && R.count==2 && !E.primary_count && Q.count==2);
    for(int j=0;j<2;j++){
        int original=(mask&(1<<j))?owner:1-owner;
        unsigned key=2*(2+2*round+j)+original;
        unsigned word=key|((p^j)<<9)|((j?b:a)<<10)|(7u<<15)|((1-(p^j))<<18)|(14u<<19);
        assert(R.kind[j]==0x16 && R.value[j]==word);
        Q.current=Q.entries[j];
        assert(Q.current.number==(((p^j)<<15)|0x32) && Q.current.id==14);
        Q.next=2; /* After the destruction animation. */
        Ov002_CommandDestroyInBattle();
        assert(Q.next==3);
    }
    Q.count=0;
    int kept=(mask&1)+(mask>>1);
    assert(D.players[owner].graveCount==(unsigned)kept*(round+1));
    assert(Ov002_ListCards(owner,0x14a7,0)==kept);
}
extern void Ov002_CommandFlipCard(void),Ov002_CommandMoveCopy(void);
extern void Ov002_CommandAddSlotEffect(void),Ov002_CommandClearSlotFlagOne(void);
static int offers;
static int pass(PcTrigger *t,int side){
    assert(t==E.entries+32 && side==(offers?t->side:1-t->side));
    ++offers;
    /* Resume the local prompt after a negative answer. */
    R.reserved=2;
    D.dialogResult=0;
    int controllers[2]={0};
    u32 flags=0;
    return pc_chain_response(t,side,&E,controllers,0,&flags,NULL,NULL);
}
static void finish(int cancel){
    assert(func_ov002_021e73a4() && E.chain_step==6);
    if(cancel){
        /* Inject a rejected link to check the re-offer branch. */
        E.entries[32].blocked=0;
        assert(func_ov002_021e73a4() && !E.chain_active && !E.secondary_count);
        assert(R.count==2 && R.running && !R.blocked);
        assert(Q.count==1 && (Q.entries[0].number&32767)==0x39);
        Q.current=Q.entries[--Q.count];
        Ov002_CommandClearSlotFlagOne();
        decline();
        if(R.running)decline();
        assert(!R.running && !R.count && !func_ov002_021e73a4());
    }else{
        assert(func_ov002_021e73a4() && E.chain_step==11);
        offers=0;
        PcChain chain={.offer=pass};
        for(int i=0;i<3;i++)assert(pc_build_chain(&E,&chain));
        assert(offers==2 && E.resolving && !E.chain_active);
        assert(!R.blocked && !R.running && !R.count);
    }
}
static void activate(int owner,int hand,int mask){
    Ov002Player *own=&D.players[owner];
    int key=60+owner;
    own->slots[5].card=(Ov002CardWord){.id=0x14a7,.index=30,.player=owner};
    D.records[key].id=0x14a7;
    own->handCount=hand;
    for(int i=0;i<hand;i++){
        own->hand[i]=(Ov002CardWord){.id=0xfa7,.index=40+i,.player=owner};
        D.records[80+2*i+owner].id=0xfa7;
    }
    if(R.player!=owner){
        decline();
        assert(R.running && R.player==owner);
    }
    R.step=11;
    D.selectedAction=3;
    D.selectedId=0x14a7;D.selectedPlayer=D.selectionPlayer=owner;
    D.selectedArea=5;D.selectedCopy=key;D.selectionDone=1;
    assert(func_ov002_021e73a4());
    assert(R.step==30 && R.running && func_ov002_021e73a4());
    assert(!R.running && R.result && E.primary_count==1 && Q.count==1);
    Q.current=Q.entries[--Q.count];
    assert((Q.current.number&32767)==0x35);
    Q.next=1;
    Ov002_CommandFlipCard();Ov002_CommandFlipCard();
    assert(own->slots[5].active);
    assert(func_ov002_021e73a4() && E.chain_active && E.secondary_count==1);
    PcTrigger *t=E.entries+32;
    assert(t->kind==0x16 && t->side==owner && t->id==0x14a7);
    for(int i=0;i<hand+8 && E.chain_step<4;i++){
        assert(func_ov002_021e73a4());
        for(unsigned j=0;j<Q.count;j++){
            Q.current=Q.entries[j];
            if(Q.current.number==0x3f){
                Q.next=1;
                Ov002_CommandMoveCopy();
                assert(Q.next==2);
            }else if((Q.current.number&32767)==0x36){
                Ov002_CommandAddSlotEffect();
            }else{
                assert((Q.current.number&32767)==0x2e && Q.current.id==0x14a7);
            }
        }
        Q.count=0;
    }
    assert(E.chain_step==4 && !own->handCount && R.blocked && R.count==2);
    unsigned n=0;
    for(int j=0;j<2;j++)if(mask&(1<<j)){
        assert(t->target_slots[n]==2*(12+j)+owner);
        n++;
    }
    assert(t->target_base==n && own->graveCount==6*n+hand);
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);
    int cases=0;
    /* The fourth caller finishes its request when step 8 advances to 9. */
    for(int p=0;p<2;p++){
        D.requestState=1;
        D.battleStep=8;
        D.battleStepState=3;
        assert(Ov002_RunDamageStepRequest(p,0) && D.battleStep==9 && !D.battleStepState);
    }
    const int hands[]={1,2,3,4,5,6,7,8,20,40,60};
    for(int cancel=0;cancel<2;cancel++)
    for(int route=0;route<3;route++)
    for(int p=0;p<2;p++)for(int owner=0;owner<2;owner++)
    for(int a=0;a<5;a++)for(int b=0;b<5;b++)
    for(int mask=1;mask<=3;mask++)for(int outer=0;outer<2;outer++)
    for(unsigned h=0;h<sizeof hands/sizeof *hands;h++){
        memset(&D,0,sizeof D);
        memset(&E,0,sizeof E);
        memset(&Q,0,sizeof Q);
        D.players[0].lifePoints=D.players[1].lifePoints=8000;
        D.turnPlayer=p;
        if(!route){phase=func_ov002_02265d24;D.stepState=22;}
        else if(route==1){phase=func_ov002_02299b5c;data_ov002_022cd524[2]=2;}
        else{phase=func_ov002_022663cc;D.lastTurnState=6;}
        if(outer)func_ov002_021e2b3c();
        for(int round=0;round<6;round++){
            battle(p,owner,a,b,round,mask);
            assert(R.active==outer);
            if(round==5){
                activate(owner,hands[h],mask);
                finish(cancel);
                break;
            }
            /* Both local responders decline before the next battle step. */
            for(int j=0;j<2;j++){
                decline();
                assert(R.running==!j);
            }
            assert(!R.count && !func_ov002_021e73a4());
            assert(!phase() && D.battleStep==11);
            assert(!phase() && D.battleStepState==1);
            assert(!R.count && R.active==outer);
        }
        cases++;
    }
    assert(cases==39600);
    printf("Rope %d starts after %d battle passes, peak two copies\n",cases,cases*6);
}
