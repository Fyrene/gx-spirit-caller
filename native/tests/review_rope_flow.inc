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
#define D gOv002_Duel
#define E gOv002_Chain
#define R E.reactions
#define Q gOv002_CommandQueue
extern PcCommandQueue Q;
extern int Ov002_RunChainsAndEvents(void);
extern int Ov002_RunMainAndBattlePhases(void),Ov002_AiRunBattlePhase(void),Ov002_RunLastTurn(void);
extern int gOv002_AiState[];
extern int Ov002_RunDamageStepRequest(int,int);
extern void Ov002_CommandDestroyInBattle(void);
extern void Ov002_BeginEventGroup(void);
extern int Ov002_ListCards(int,int,int);
#include "battle/snapshot.h"
extern void Ov002_CommandSaveBattleSlot(void);
extern void Ov002_CommandResumeBattleAtStepNine(void);
extern Ov002Slot gOv002_SavedBattleSlots,gOv002_SavedTargetSlot;
#define G gOv002_Battle
static int (*phase)(void);
static void decline(void){
    R.step=2;
    D.dialogResult=0;
    assert(Ov002_RunChainsAndEvents() && R.step==50 && R.running);
    assert(Ov002_RunChainsAndEvents());
}
extern void Ov002_CommandCalculateBattleDamage(void);
static void init(int route,int p,int outer){
    memset(&D,0,sizeof D);
    memset(&E,0,sizeof E);
    memset(&Q,0,sizeof Q);
    D.players[0].lifePoints=D.players[1].lifePoints=8000;
    D.turnPlayer=p;
    if(!route){phase=Ov002_RunMainAndBattlePhases;D.stepState=22;}
    else if(route==1){phase=Ov002_AiRunBattlePhase;gOv002_AiState[2]=2;}
    else{phase=Ov002_RunLastTurn;D.lastTurnState=6;}
    if(outer)Ov002_BeginEventGroup();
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
        Ov002_CommandSaveBattleSlot();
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
    assert(Ov002_RunChainsAndEvents() && E.chain_step==6);
    if(cancel){
        /* Inject a rejected link to check the re-offer branch. */
        E.entries[32].blocked=0;
        assert(Ov002_RunChainsAndEvents() && !E.chain_active && !E.secondary_count);
        assert(R.count==2 && R.running && !R.blocked);
        assert(Q.count==1 && (Q.entries[0].number&32767)==0x39);
        Q.current=Q.entries[--Q.count];
        Ov002_CommandClearSlotFlagOne();
        assert(R.step==30);
        if(cancel==2){
            /* Leave the response cursor alone after rejecting the link. */
            assert(Ov002_RunChainsAndEvents() && E.primary_count==1 && !R.running);
            assert(E.entries[0].id==0x14a7 && R.count==2);
            assert(Ov002_RunChainsAndEvents() && E.chain_active && E.secondary_count==1);
            return;
        }
        /* Separately supply two declines from the prompt. */
        decline();
        if(R.running)decline();
        assert(!R.running && !R.count && !Ov002_RunChainsAndEvents());
    }else{
        assert(Ov002_RunChainsAndEvents() && E.chain_step==11);
        offers=0;
        PcChain chain={.offer=pass};
        for(int i=0;i<3;i++)assert(pc_build_chain(&E,&chain));
        assert(offers==2 && E.resolving && !E.chain_active);
        assert(!R.blocked && !R.running && !R.count);
    }
}
extern int Ov002_CanActivateSlotAgainstEffect(int,int,int,void *);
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
    assert(Ov002_CanActivateSlotAgainstEffect(owner,owner,5,NULL));
    R.step=11;
    D.selectedAction=3;
    D.selectedId=0x14a7;D.selectedPlayer=D.selectionPlayer=owner;
    D.selectedArea=5;D.selectedCopy=key;D.selectionDone=1;
    assert(Ov002_RunChainsAndEvents());
    assert(R.step==30 && R.running && Ov002_RunChainsAndEvents());
    assert(!R.running && R.result && E.primary_count==1 && Q.count==1);
    Q.current=Q.entries[--Q.count];
    assert((Q.current.number&32767)==0x35);
    Q.next=1;
    Ov002_CommandFlipCard();Ov002_CommandFlipCard();
    assert(own->slots[5].active);
    assert(Ov002_RunChainsAndEvents() && E.chain_active && E.secondary_count==1);
    PcTrigger *t=E.entries+32;
    assert(t->kind==(retained?13:0x16) && t->side==owner && t->id==0x14a7);
    for(int i=0;i<hand+8 && E.chain_step<4;i++){
        if(retained && E.chain_step==3 && E.first_result==2)break;
        assert(Ov002_RunChainsAndEvents());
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
            assert(gOv002_CardListCards[i].index==2u+i && gOv002_CardListCards[i].player==owner);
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
    assert(Ov002_RunChainsAndEvents() && E.secondary_count==1 && E.entries[32].id==0x1370);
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
    assert(gOv002_CardListCards[0].index==21 && gOv002_CardListCards[1].index==20);
    gOv002_CardList.index=i; /* Resume after the local choice. */
    R.step=11;
    D.selectedAction=3;
    D.selectedArea=14;D.selectedPlayer=D.selectionPlayer=p;
    D.selectionDone=1;D.actionState=2;
    PcReactions old=R;
    assert(Ov002_RunChainsAndEvents() && R.step==30);
    assert(Ov002_RunChainsAndEvents() && R.result && !R.running);
    assert(R.count==old.count && !memcmp(old.kind,R.kind,sizeof R.kind) &&
           !memcmp(old.value,R.value,sizeof R.value));
}
static void reject_copy(int p){
    choose_copy(p,1);
    assert(!E.primary_count && !Ov002_RunChainsAndEvents());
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
            assert(!E.primary_count && !Ov002_RunChainsAndEvents());
        }else{
            PcTrigger *t=E.entries;
            assert(E.primary_count==1 && t->id==id && t->side==p && t->slot==14 && t->index==key);
            assert(Ov002_RunChainsAndEvents() && E.chain_active && E.secondary_count==1);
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
    puts("Rope noncatalog pile controls 48, six-battle sequences 600, 300 stops before 12 copies");
}
extern int Ov002_GetSelectionActionMask(int,int,unsigned);
extern int Card_HasSameName(int,int);
extern void Ov002_QueuePackedEffect(int,u32,int,u32);
static void catalog(const DuelCardTables *db){
    int masks=0,appends=0;
    for(int p=0;p<2;p++){
        init(0,p,1);
        D.selectionKind=4;
        D.selectionActive=1;
        D.selectionPlayer=p;
        Ov002Player *own=&D.players[p];
        own->graveCount=1;
        R.running=1;
        R.count=32;
        for(int i=1;i<1460;i++){
            int id=db->properties[i][0]&8191;
            assert(id>=4000 && id<7040 && db->indices[id-4000]==i);
            assert(!Card_HasSameName(id,0x1aac) && !Card_HasSameName(id,0x1b2c));
            own->grave[0]=(Ov002CardWord){.id=id,.index=2,.player=p};
            D.records[4+p].id=id;
            for(int pos=0;pos<32;pos++){
                R.kind[pos]=0x16;
                R.value[pos]=(14u<<19)|(7u<<15)|(4+p);
                D.phase=2+pos%3;
                for(int zone=12;zone<=15;zone++){
                    assert(!(Ov002_GetSelectionActionMask(p,zone,0)&8));
                    assert(!Ov002_ListCards(p,0xfffe,zone));
                    masks++;
                }
                R.kind[pos]=0;
            }
            /* Both success and fallback in 021e311c use mode zero.
             * With no older primary there is no duplicate to suppress. */
            for(int tag=0;tag<=0x16;tag+=0x16)for(int z=0;z<=14;z++){
                E.primary_count=0;
                Ov002_QueuePackedEffect(0,((u32)p<<31)|(tag<<25)|(z<<16)|id,4+p,0);
                assert(E.primary_count==1 && E.entries[0].id==id && E.entries[0].slot==z);
                appends++;
            }
        }
    }
    assert(masks==373504 && appends==87540);
    printf("Rope catalog %d action masks, %d primary insertions\n",masks,appends);
}
static void exits(void){
    const int ids[]={0xfa7,0x1318,0x14a7,0xfee};
    for(int p=0;p<2;p++)for(int outer=0;outer<2;outer++)
    for(int n=1;n<=32;n++)for(int route=0;route<6;route++){
        init(0,p,outer);
        R.count=n;R.running=1;R.player=p;
        R.kind[n-1]=0x16;
        R.value[n-1]=(14u<<19)|(7u<<15)|(8+p);
        if(route==0){
            D.players[p].lifePoints=0;
            assert(Ov002_RunChainsAndEvents() && D.over && !R.running);
            continue;
        }
        if(route==1){
            decline();decline();
            assert(!R.count && !R.running);
            continue;
        }
        /* Exercise the three hand paths and a face-down field card
         * at selection completion. The fixture supplies the choice. */
        int id=ids[route-2],hand=route!=4;
        Ov002CardWord card={.id=id,.index=2,.player=p};
        D.records[4+p].id=id;
        if(hand){
            D.players[p].handCount=1;
            D.players[p].hand[0]=card;
        }else D.players[p].slots[5].card=card;
        R.step=11;
        D.selectedPlayer=D.selectionPlayer=p;
        D.selectedArea=hand?11:5;
        D.selectedId=id;D.selectedCopy=4+p;D.selectedAction=3;D.selectionDone=1;
        assert(Ov002_RunChainsAndEvents() && R.step==30);
        assert(Ov002_RunChainsAndEvents());
        if(D.selectionDone){
            assert(R.running && !E.primary_count && D.actionState==1);
            assert(Ov002_RunChainsAndEvents());
        }
        assert(!R.running && !D.selectionDone && R.result && E.primary_count==1);
        assert(E.entries[0].id==id && E.entries[0].index==4+p);
        assert(Ov002_RunChainsAndEvents() && E.chain_active && E.secondary_count==1);
    }
    puts("Rope local response exits 768");
}
extern void Ov002_RecordSelectedAction(int,int,int,int);
extern void Ov002_StartLocalSelection(int);
extern void Ov002_CommandPlaceSpellOrTrap(void);
extern int Ov002_CanActivateCollectedPower(void);
extern int Ov002_CanRetargetEquip(int,int,int,int);
extern int Ov002_RunDuelPlayStep(void);
extern void Ov002_ClearSelectionAction(void);
extern int gOv002_DuelInfo[];
static int resumes;
int Ov002_RunTurnStep(void){
    assert(D.idle);
    resumes++;
    return 0;
}
static int tick(void){
    assert(!Ov002_RunDuelPlayStep());
    return !D.idle;
}
static void retry(void){
    int saved=gOv002_DuelInfo[1];
    for(int p=0;p<2;p++)for(int clear=0;clear<2;clear++)
    for(int t=0;t<5;t++)for(int j=5;j<10;j++){
        init(0,p,1);
        resumes=0;
        D.phase=3;
        gOv002_DuelInfo[1]=p;
        R.running=1;R.player=p;R.step=11;R.count=1;R.kind[0]=0x16;
        D.players[p].slots[j].card=(Ov002CardWord){.id=0x14a7,.index=2,.player=p};
        D.records[4+p].id=0x14a7;
        D.players[p].handCount=1;
        D.players[p].hand[0]=(Ov002CardWord){.id=0x1318,.index=3,.player=p};
        D.records[6+p].id=0x1318;
        D.players[p].slots[t]=(Ov002Slot){.card={.id=0xfa7,.player=p,.index=5},.active=1};
        D.records[10+p].id=D.records[8+p].id=0xfa7;
        D.players[p].graveCount=1;
        D.players[p].grave[0]=(Ov002CardWord){.id=0xfa7,.player=p,.index=4};
        R.value[0]=(14u<<19)|(7u<<15)|(8+p);
        assert(Ov002_CanActivateSlotAgainstEffect(p,p,j,NULL));
        Ov002_RecordSelectedAction(p,j,0,3);
        assert(tick() && R.step==30);
        assert(tick() && E.primary_count==1 && !R.running);
        assert(Q.count==1);
        Q.current=Q.entries[--Q.count];
        Q.next=1;
        Ov002_CommandFlipCard();Ov002_CommandFlipCard();
        assert(tick() && E.secondary_count==1 && E.chain_active);
        /* Inject an intervening hand target and a rejected link. */
        E.chain_step=6;
        R.blocked=1;
        Ov002_RecordSelectedAction(p,11,0,11);
        Ov002_StartLocalSelection(4);
        D.selectionActive=1;
        for(int frame=0;frame<3;frame++){
            assert(tick() && D.selectionActive && !D.selectionDone);
            assert(E.chain_active && E.chain_step==6 && !Q.count && !resumes);
        }
        if(clear)Ov002_ClearSelectionAction();
        else Ov002_RecordSelectedAction(p,11,0,11);
        assert(tick() && !E.chain_active && R.running && R.step==30);
        assert(!D.selectionActive && D.selectionDone==!clear && !resumes);
        assert(Q.count==1 && (Q.entries[0].number&32767)==0x39);
        Q.current=Q.entries[--Q.count];
        Ov002_CommandClearSlotFlagOne();
        assert(tick());
        assert(R.running==!clear && !E.primary_count && R.count==1 && Q.count==1);
        Q.current=Q.entries[--Q.count];
        assert((Q.current.number&32767)==0x50);
        Q.next=1;
        Ov002_CommandPlaceSpellOrTrap();
        Ov002_CommandPlaceSpellOrTrap();
        assert(!D.players[p].handCount);
        Ov002Slot *s=&D.players[p].slots[D.actionSlot];
        assert(s->card.id==0x1318 && s->active && (s->flags&6)==2);
        if(clear){
            assert(!tick() && resumes==1 && R.count==1 && !E.secondary_count);
            assert(Ov002_ListCards(p,0x14a7,0)==1);
            assert(Ov002_CanActivateCollectedPower() && Ov002_CanRetargetEquip(p,D.actionSlot,p,t));
        }else{
            assert(tick() && E.primary_count==1 && !R.running);
            assert(E.entries[0].id==0x1318);
        }
    }
    gOv002_DuelInfo[1]=saved;
    puts("Rope hand target on rejected link 50 retained, 50 inserted");
}
/* Skip only prompt rendering. Inject the same hand answer even for filters
 * which would hide this spell. This tests continuation, not eligibility. */
void Ov002_ShowPrompt(int side,int msg){assert((unsigned)side<2 && msg>0);}
extern int Ov002_RunFieldSelectionScreen(void),Ov002_CanCancelFieldSelection(int);
extern u32 gOv002_LinkState;
static void hand_paths(void){
    static const int rows[][3]={
        {0x16f9,2,2},{0x1a24,2,1},{0x1a25,2,1},{0x1a61,2,2},
        {0x14d7,3,0},{0x1727,3,0},{0x1748,3,0},{0x1754,3,0},
        {0x1758,3,0},{0x17da,3,0},{0x17db,3,0},{0x1895,3,0},
        {0x16c1,1,10},{0x197c,0,0},{0x1764,0,0},{0x18cb,0,0},{0x1b26,0,0}
    };
    int saved=gOv002_DuelInfo[1];
    u32 flags=gOv002_LinkState;
    for(int p=0;p<2;p++)for(unsigned i=0;i<sizeof rows/sizeof *rows;i++){
        init(0,p,1);
        gOv002_LinkState=0;
        gOv002_DuelInfo[1]=p;
        D.phase=3;
        D.players[p].handCount=1;
        D.players[p].hand[0]=(Ov002CardWord){.id=0x1318,.index=3,.player=p};
        D.records[6+p].id=0x1318;
        Ov002_RecordSelectedAction(p,11,0,11);
        R.player=p;R.step=30;R.count=1;R.kind[0]=0x16;R.blocked=1;
        E.chain_active=1;E.secondary_count=1;E.chain_step=3;E.first_result=rows[i][2];
        PcTrigger *t=E.entries+32;
        *t=(PcTrigger){.id=rows[i][0],.mode=rows[i][1],.side=p,.slot=0,.index=4+p};
        PcTrigger *old=pc_swap_list_owner(t);
        for(int pick=0;pick<2;pick++){
            assert(Ov002_RunChainsAndEvents() && E.chain_step==3 && D.selectionKind==7);
            D.selectionActive=1;
            assert(Ov002_RunFieldSelectionScreen() && Ov002_CanCancelFieldSelection(1));
            if(pick)Ov002_RecordSelectedAction(p,11,0,11);
            else Ov002_ClearSelectionAction();
            assert(!Ov002_RunFieldSelectionScreen() && D.selectionDone==pick);
            assert(Ov002_RunChainsAndEvents());
            if(!pick)assert(E.chain_step==3 && E.first_result==rows[i][2] && !D.selectionDone);
        }
        for(int j=0;j<4 && E.chain_step==3;j++)assert(Ov002_RunChainsAndEvents());
        assert(E.chain_step==4 && t->disabled);
        assert(Ov002_RunChainsAndEvents() && E.chain_step==6 && t->blocked);
        pc_swap_list_owner(old);
    }
    gOv002_DuelInfo[1]=saved;
    gOv002_LinkState=flags;
    puts("Rope hand prompt gates 34");
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);
    catalog(&db);
    exits();
    hand_paths();
    retry();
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
    for(int cancel=0;cancel<3;cancel++)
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
            assert(!R.count && !Ov002_RunChainsAndEvents());
            assert(!phase() && D.battleStep==11);
            assert(!phase() && D.battleStepState==1);
            assert(!R.count && R.active==outer);
        }
        cases++;
    }
    assert(cases==59400);
    printf("Rope %d starts after %d battle passes, ordinary peak two copies\n",cases,cases*6);
    return 0;
}
