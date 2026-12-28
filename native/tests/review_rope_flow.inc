#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "card_list_storage.h"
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
#include "battle/snapshot.h"
extern void func_ov002_021cb30c(void);
extern void Ov002_CommandResumeBattleAtStepNine(void);
extern Ov002Slot gOv002_SavedBattleSlots,gOv002_SavedTargetSlot;
#define G gOv002_Battle
static int (*phase)(void);
static void decline(void){
    R.step=2;
    D.dialogResult=0;
    assert(func_ov002_021e73a4() && R.step==50 && R.running);
    assert(func_ov002_021e73a4());
}
extern void Ov002_CommandCalculateBattleDamage(void);
static void init(int route,int p,int outer){
    memset(&D,0,sizeof D);
    memset(&E,0,sizeof E);
    memset(&Q,0,sizeof Q);
    D.players[0].lifePoints=D.players[1].lifePoints=8000;
    D.turnPlayer=p;
    if(!route){phase=func_ov002_02265d24;D.stepState=22;}
    else if(route==1){phase=func_ov002_02299b5c;data_ov002_022cd524[2]=2;}
    else{phase=func_ov002_022663cc;D.lastTurnState=6;}
    if(outer)func_ov002_021e2b3c();
}
static void setup(int p,int owner,int a,int b,int round,int mask){
    memset(&G,0,sizeof G);
    G.player=p;
    G.other=1-p;
    G.slot=a;
    G.otherSlot=b;
    for(int j=0;j<2;j++){
        int side=p^j,slot=j?b:a,index=2+2*round+j;
        int original=(mask&(1<<j))?owner:1-owner;
        D.players[side].slots[slot]=(Ov002Slot){
            .card={.id=0xfa7,.player=original,.index=index},.active=1};
        D.records[2*index+original].id=0xfa7;
    }
    G.packed=attack_copy(p,a);
    Ov002_SaveAttackChoices(&gOv002_AttackSnapshot);
    assert(!Ov002_HaveBattleParticipantsChanged());
}
static void reject_copy(int p);
static void battle(int p,int owner,int a,int b,int round,int mask,int reject){
    setup(p,owner,a,b,round,mask);
    unsigned prior=R.active?R.count:0;
    D.battleStep=7;
    D.battleStepState=0;
    for(unsigned i=1;i<=6;i++){
        assert(!phase() && D.battleStep==7 && D.battleStepState==i);
        if(i==3){
            assert(Q.count==1 && (Q.entries[0].number&32767)==0x16);
            Q.current=Q.entries[--Q.count];
            Ov002_CommandCalculateBattleDamage();
            assert(R.running && R.count==(prior==32?32:prior+1));
            assert(R.kind[R.count-1]==13);
            if(reject){
                reject_copy(owner);
                continue;
            }
            decline();decline();
            assert(!R.count && !R.running);
        }
    }
    assert(G.sides[0].atk>0 && G.sides[0].atk==G.sides[1].atk);
    assert(G.sides[0].destroy && G.sides[1].destroy);
    assert(Q.count==1 && (Q.entries[0].number&32767)==0x17);
    Q.count=0;
    assert(!phase() && D.battleStep==8 && !D.battleStepState);
    assert(Q.count==2);
    for(int j=0;j<2;j++){
        Q.current=Q.entries[j];
        assert(Q.current.number==(((p^j)<<15)|0x21) && Q.current.id==j);
        Q.next=1;
        func_ov002_021cb30c();
        Ov002Slot *s=j?&gOv002_SavedTargetSlot:&gOv002_SavedBattleSlots;
        assert(s->card.id==0xfa7 && s->card.index==2+2*round+j);
        assert(!D.players[p^j].slots[j?b:a].card.id);
    }
    Q.count=0;
    for(int k=0;k<6;k++)assert(!phase());
    assert(D.battleStep==10 && !D.battleStepState && !Q.count);
    unsigned older=reject && R.active?3*round+1:0;
    assert(R.count==older);
    for(unsigned i=1;i<=3;i++){
        assert(!phase());
        assert(D.battleStepState==i && D.battleStep==10);
    }
    assert(R.running && R.count==older+2 && !E.primary_count && Q.count==2);
    for(int j=0;j<2;j++){
        int original=(mask&(1<<j))?owner:1-owner;
        unsigned key=2*(2+2*round+j)+original;
        unsigned word=key|((p^j)<<9)|((j?b:a)<<10)|(7u<<15)|((1-(p^j))<<18)|(14u<<19);
        assert(R.kind[older+j]==0x16 && R.value[older+j]==word);
        Q.current=Q.entries[j];
        assert(Q.current.number==(((p^j)<<15)|0x32) && Q.current.id==14);
        Q.next=2; /* After the destruction animation. */
        Ov002_CommandDestroyInBattle();
        assert(Q.next==3);
    }
    Q.count=0;
    int kept=(mask&1)+(mask>>1);
    assert(D.players[owner].graveCount==(unsigned)kept*(round+1)+2*reject);
    assert(Ov002_ListCards(owner,0x14a7,0)==kept*(reject && R.active?round+1:1));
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
extern int func_ov002_021fbf74(int,int,int,void *);
static void activate(int owner,int hand,int mask,int retained){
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
    assert(func_ov002_021fbf74(owner,owner,5,NULL));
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
    assert(t->kind==(retained?13:0x16) && t->side==owner && t->id==0x14a7);
    for(int i=0;i<hand+8 && E.chain_step<4;i++){
        if(retained && E.chain_step==3 && E.first_result==2)break;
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
    assert(!own->handCount && R.blocked);
    if(retained){
        assert(E.chain_step==3 && E.first_result==2 && R.count==18);
        assert(Ov002_ListCards(owner,0x14a7,0)==12);
        for(int i=0;i<12;i++){
            assert(data_ov002_022cdc88[i].index==2u+i && data_ov002_022cdc88[i].player==owner);
        }
        return; /* No write beyond the eight target slots. */
    }
    assert(E.chain_step==4 && R.count==2);
    unsigned n=0;
    for(int j=0;j<2;j++)if(mask&(1<<j)){
        assert(t->target_slots[n]==2*(12+j)+owner);
        n++;
    }
    assert(t->target_base==n && own->graveCount==6*n+hand);
}
extern void Ov002_CommandDestroyCard(void);
extern void Ov002_CommandMoveSlot(void),Ov002_CommandLinkSlots(void);
static void resume(int p,int a,int b,int z){
    int q=1-p;
    setup(p,q,a,b,0,2);
    Ov002Slot *s=&D.players[q].slots[b];
    s->card.id=D.records[6+q].id=0x1370;
    s->value=1;
    for(int k=5;k<10;k++)if(k!=z)D.players[q].slots[k].card.id=0x148d;
    /* Resume after the defender was revealed. */
    G.unk24=0x1370;
    D.battleStep=6;
    D.battleStepState=3;
    assert(!phase() && E.primary_count==1 && !Q.count);
    PcTrigger *t=E.entries;
    assert(t->id==0x1370 && t->side==q && t->slot==b && t->kind==20 && t->index==6+q);
    assert(R.running && R.count==1 && R.kind[0]==20);
    assert(func_ov002_021e73a4() && E.secondary_count==1 && E.entries[32].id==0x1370);
    /* Enter one-link resolution directly after promotion. */
    PcChain chain={0};
    assert(pc_resolve_chain(&E,&chain) && E.resolution_step==2);
    for(int k=0;k<8 && E.resolution_step<6;k++)assert(pc_resolve_chain(&E,&chain));
    assert(E.resolution_step==6 && !Q.count);
    assert(pc_resolve_chain(&E,&chain) && E.resolution_step==7);
    if(z<5){ /* No free spell zone. */
        assert(Q.count==2);
        Q.current=Q.entries[0];
        assert(Q.current.number==((q<<15)|0x31) && Q.current.kind==b &&
               Q.current.id==14 && Q.current.flags==6+q);
        Q.next=2;
        Ov002_CommandDestroyCard();
        assert(!s->card.id && D.players[q].graveCount==1 && D.players[q].grave[0].id==0x1370);
        Q.current=Q.entries[1];
    }else{
        assert(Q.count==4);
        int dst=q|(z<<8);
        Q.current=Q.entries[0];
        assert(Q.current.number==((q<<15)|0x3d) && Q.current.kind==(q|(b<<8)) && Q.current.id==dst);
        Q.next=1;
        Ov002_CommandMoveSlot();
        assert(!s->card.id && D.players[q].slots[z].card.id==0x1370);
        Q.current=Q.entries[1];
        assert(Q.current.number==((q<<15)|0x42) && Q.current.kind==dst &&
               Q.current.id==(p|(a<<8)) && Q.current.flags==10);
        Q.next=1;
        Ov002_CommandLinkSlots();
        unsigned node=D.players[p].slots[a].chain;
        assert(node && D.nodes[node].kind==10 && D.nodes[node].pair==dst);
        Q.current=Q.entries[2];
        assert(Q.current.number==((q<<15)|0x36) && Q.current.kind==(z|0x2100) && Q.current.id==0x1370);
        Ov002_CommandAddSlotEffect();
        Q.current=Q.entries[3];
    }
    assert(Q.current.number==0x1f);
    Q.count=0;
    Ov002_CommandResumeBattleAtStepNine();
    assert(D.battleStep==9 && !D.battleStepState);
    assert(!G.sides[0].destroy && !G.sides[1].destroy);
    unsigned before=R.count;
    for(int k=0;k<5;k++)assert(!phase());
    assert(!Q.count && D.battleStep==10 && D.battleStepState==3);
    for(unsigned k=0;k<R.count;k++)assert(R.kind[k]!=0x16);
    assert(R.count<=before);
}
extern void Ov002_AddPlayerEffect(int,int,int,int);
static void choose_copy(int p,int i){
    if(R.player!=p)decline();
    assert(R.running && R.player==p && !E.primary_count);
    assert(Ov002_ListCards(p,0xfffe,14)==2);
    assert(data_ov002_022cdc88[0].index==21 && data_ov002_022cdc88[1].index==20);
    data_ov002_022cdc78.index=i; /* Resume after the local choice. */
    R.step=11;
    D.selectedAction=3;
    D.selectedArea=14;D.selectedPlayer=D.selectionPlayer=p;
    D.selectionDone=1;D.actionState=2;
    PcReactions old=R;
    assert(func_ov002_021e73a4() && R.step==30);
    assert(func_ov002_021e73a4() && R.result && !R.running);
    assert(R.count==old.count && !memcmp(old.kind,R.kind,sizeof R.kind) &&
           !memcmp(old.value,R.value,sizeof R.value));
}
static void reject_copy(int p){
    choose_copy(p,1);
    assert(!E.primary_count && !func_ov002_021e73a4());
}
static void prepare_pile(int owner,int id,int ban){
    D.phase=3;
    D.players[owner].graveCount=2;
    for(int i=0;i<2;i++){
        D.players[owner].grave[i]=(Ov002CardWord){.id=id,.index=20+i,.player=owner};
        D.records[40+2*i+owner].id=id;
    }
    if(!ban)return;
    Ov002_AddPlayerEffect(D.turnPlayer,0x15ff,4,40+owner+2*(ban-1));
    Q.current=Q.entries[--Q.count];
    Ov002_CommandAddSlotEffect();
}
/* A tag above 5 leaves only these two grave actions in 02259b4c.
 * The list tests the last copy, then includes every copy of its ID. */
static void pile_controls(void){
    for(int p=0;p<2;p++)for(int id=0x1aac;id<=0x1b2c;id+=0x80)
    for(int hit=0;hit<2;hit++)for(int ban=0;ban<=2;ban++)for(int i=0;i<2;i++){
        init(0,1-p,1);
        setup(1-p,p,1,2,0,2);
        D.players[p].slots[2].card.id=D.records[6+p].id=0x1291;
        prepare_pile(p,id,ban);
        R.count=1+hit;
        R.kind[0]=0x16;
        R.kind[1]=18;R.value[1]=1;
        R.player=p;R.running=1;
        int n=Ov002_ListCards(p,0xfffe,14);
        if(ban==2 || (id==0x1b2c && !hit)){
            assert(!n);
            continue;
        }
        assert(n==2);
        int key=42+p-2*i;
        choose_copy(p,i);
        if(ban && i){
            assert(!E.primary_count && !func_ov002_021e73a4());
        }else{
            PcTrigger *t=E.entries;
            assert(E.primary_count==1 && t->id==id && t->side==p && t->slot==14 && t->index==key);
            assert(func_ov002_021e73a4() && E.chain_active && E.secondary_count==1);
        }
    }
}
static void pile(void){
    pile_controls();
    /* Supply the outer group and the copy restriction. Refill the
     * board at step 7, leaving the reaction queue untouched. */
    for(int route=0;route<3;route++)for(int p=0;p<2;p++)
    for(int owner=0;owner<2;owner++)for(int a=0;a<5;a++)for(int b=0;b<5;b++)
    for(int outer=0;outer<2;outer++){
        init(route,p,outer);
        prepare_pile(owner,0x1aac,1);
        for(int round=0;round<6;round++){
            battle(p,owner,a,b,round,3,1);
            if(round==5 && outer){
                activate(owner,3,3,1);
                break;
            }
            reject_copy(owner);
            assert(!phase() && D.battleStep==11);
            assert(!phase() && D.battleStepState==1);
        }
    }
    puts("Rope pile controls 48, six-battle sequences 600, 300 stops before 12 copies");
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);
    pile();
    int cases=0;
    /* The fourth caller finishes its request when step 8 advances to 9. */
    for(int p=0;p<2;p++){
        D.requestState=1;
        D.battleStep=8;
        D.battleStepState=3;
        assert(Ov002_RunDamageStepRequest(p,0) && D.battleStep==9 && !D.battleStepState);
    }
    for(int route=0;route<3;route++)for(int p=0;p<2;p++)
    for(int a=0;a<5;a++)for(int b=0;b<5;b++)for(int outer=0;outer<2;outer++){
        for(int z=4;z<10;z++){
            init(route,p,outer);
            resume(p,a,b,z);
        }
        for(int n=0;n<=32;n++){
            init(route,p,outer);
            R.count=n;
            for(int i=0;i<n;i++){
                R.kind[i]=0x16;
                R.value[i]=(14u<<19)|(7u<<15)|(2*i+p);
            }
            battle(p,p,a,b,0,3,0);
        }
        init(route,p,outer);
        setup(p,p,a,b,0,3);
        G.sides[0].destroy=G.sides[1].destroy=1;
        Ov002_CommandResumeBattleAtStepNine();
        assert(D.battleStep==9 && !D.battleStepState);
        assert(!G.sides[0].destroy && !G.sides[1].destroy);
        for(int i=0;i<5;i++)assert(!phase());
        assert(D.battleStep==10 && D.battleStepState==3);
        assert(!Q.count && !R.count && !R.running);
        for(int state=0;state<=3;state++){
            if(state==1)continue;
            init(route,p,outer);
            setup(p,p,a,b,0,3);
            D.battleStep=7;
            D.battleStepState=state;
            D.players[p].slots[a].card.index++;
            assert(Ov002_HaveBattleParticipantsChanged());
            assert(!phase());
            if(!state)assert(D.battleStepState==10 && !phase());
            assert(D.battleStep==11 && !D.battleStepState);
            assert(!Q.count && !R.count && !R.running);
        }
    }
    const int hands[]={1,2,3,4,5,6,7,8,20,40,60};
    for(int cancel=0;cancel<2;cancel++)
    for(int route=0;route<3;route++)
    for(int p=0;p<2;p++)for(int owner=0;owner<2;owner++)
    for(int a=0;a<5;a++)for(int b=0;b<5;b++)
    for(int mask=1;mask<=3;mask++)for(int outer=0;outer<2;outer++)
    for(unsigned h=0;h<sizeof hands/sizeof *hands;h++){
        init(route,p,outer);
        for(int round=0;round<6;round++){
            battle(p,owner,a,b,round,mask,0);
            assert(R.active==outer);
            if(round==5){
                activate(owner,hands[h],mask,0);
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
    printf("Rope %d starts after %d battle passes, ordinary peak two copies\n",cases,cases*6);
}
