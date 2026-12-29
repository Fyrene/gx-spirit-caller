#include "prompt_text.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "game/ov002_duel.h"
#include "game/ov002_battle.h"
#include "effect_walk.h"
#include "commands/screen.h"
#include "chain.h"
#include "command_queue.h"
#include "target_filter.h"
#include "battle/target.h"
#include "battle/ai.h"
#include "ai/tests.h"
#include "effects/effects.h"
#include "card_list.h"
#include "game/ov002_selection.h"
int Ov002_StartDeckSummon(int,int,int);
int Ov002_StartExtraDeckSummon(int,int,int);
void Ov002_ListCardsForBigEye(int,int,int);
void Ov002_ListCardsForAncientTelescope(int,int,int);
#include "battle/snapshot.h"
void Ov002_RecordBattleDamage(Ov002BattleCard *, Ov002BattleCard *, int);
void Ov002_UpdateDuelRecordMax(int,int);
int Ov002_GetDuelRecord(int);
#include "duel_card_tables.h"
int Ov002_CountAttackTargets(int, int);
int Ov002_CountInGraveWhere(int, int (*)(int));
static int is_test_card(int id) { return id==4001; }
extern int gOv002_DuelInfo[];
void Ov002_StartKind7LocalSelection(int);
void Ov002_StartKind9CardSelection(int);
void Ov002_CancelAttackSelection(int, int);
int Ov002_ClearFairyBoxLinks(void);
extern LegacyEvents gOv002_Chain;
extern int Ov002_GetSpellImmunityMask(int,int);
extern int Ov002_StartPendingChain(void);
extern PcCommandQueue gOv002_CommandQueue;
extern int Ov002_GetRawCardIdAt(int,int,int);
extern void Ov002_ShuffleDeck(int);
extern void Ov002_QueueSetSlotFlag(int,int,int,int);
static int stop_on_value(Ov002Node *node, void *context) {
    return node->value==*(int *)context;
}
#define OFFSET(t,f,n) _Static_assert(offsetof(t,f)==n,#t "." #f)
_Static_assert(sizeof(Ov002Player)==0x868 && sizeof(Ov002Duel)==0x1dc0,"duel");
_Static_assert(sizeof(Ov002Battle)==0x130 && sizeof(Ov002CardWord)==4,"battle");
OFFSET(Ov002Player,deck,0x260);
OFFSET(Ov002Player,grave,0x418);
OFFSET(Ov002Duel,phase,0x1cf8);
OFFSET(Ov002Duel,linked,0x1d0c);
OFFSET(Ov002Battle,sides,0x2c);
OFFSET(Ov002Battle,damage,0x9c);
extern void Ov002_StartLocalSelection(int);
extern void Ov002_ResetDuelState(void);
extern int Ov002_CountInGrave(int,unsigned);
extern int Ov002_FindInDeck(int,int), Ov002_FindInExtraDeck(int,int);
extern int Ov002_FindInGrave(int,int), Ov002_FindInRemoved(unsigned,unsigned);
extern void Ov002_MoveGraveCopyToEnd(int,int), Ov002_MoveRemovedCopyToEnd(int,u16);
extern int Ov002_TakeNextCardIndex(int);
extern void Ov002_WriteSlotFlag(int,int,int,int);
extern unsigned char gOv002_Duel_DeckCount[],gOv002_Duel_GraveCount[];
extern unsigned char gOv002_BattleDamage[];
#define VERIFY(x) do { if (!(x)) return __LINE__; } while (0)
#include "state_check.inc"
#include "activation_table.inc"
#include "flip.inc"
#include "end_countdown.inc"
#include "card_list_check.inc"
int check_duel_storage(void) {
    int list_error=check_card_list();
    if (list_error) return list_error;
    char message[256];
    pc_expand_text(message,"[%s] %s","%s","100% %d");
    VERIFY(!strcmp(message,"[100% %d] %s"));
    pc_expand_text(message,NULL,"%s","none");
    VERIFY(!message[0]);
    pc_expand_text(message,"cost %d","%d","500");
    VERIFY(!strcmp(message,"cost 500"));
    int countdown_error=check_countdowns();
    if (countdown_error) return countdown_error;
    unsigned char src[12]={0,1,2,3,4,5,6,7,8,9,10,11},dst[14];
    for (int n=0;n<=10;n++) {
        memset(dst,0xff,sizeof dst);
        Ov002_CopyDuelBytes(dst+1,src+1,n);
        VERIFY(dst[0]==0xff && !memcmp(dst+1,src+1,n) && dst[n+1]==0xff);
    }
    LegacyEvents *events=&gOv002_Chain;
    events->primary_count=17;
    for (int i=0;i<17;i++) events->entries[i].id=i+1;
    VERIFY(Ov002_StartPendingChain()==1 && events->primary_count==2);
    VERIFY(events->secondary_count==16 && events->entries[47].id==16);
    VERIFY(Ov002_StartPendingChain()==1 && events->primary_count==0);
    VERIFY(events->secondary_count==2 && events->entries[33].id==17);
    VERIFY(Ov002_StartPendingChain()==1 && !events->chain_active && !events->secondary_count);
    memset(events,0,sizeof *events);
    Ov002Duel *d=&gOv002_Duel;
    extern int Link_Send(int channel,void *data,int bytes);
    extern int gLinkKind, Link_GetKind(void);
    unsigned char packet[]={1,2,3};
    VERIFY(!gLinkKind && !Link_GetKind());
    VERIFY(Link_Send(5,packet,sizeof packet)==0 && packet[0]==1 && packet[2]==3);
    PcTrigger query={.id=0x130f,.mode=1};
    const PcEffect *entry=Ov002_FindEffectRecord(&query);
    VERIFY(entry && entry->fitsSlot==Fit_Ov002_FitsSlotSetCard);
    VERIFY(!Ov002_HasStartEffectHandler(&query) && !Ov002_HasChooseEffectHandler(&query));
    PcFit *face_down=fit_func_ov002_021f198c;
    d->players[0].slots[0].card.id=1;
    d->players[1].slots[10].card.id=2;
    d->players[0].slots[3].card.id=3;
    d->players[0].slots[3].flags=4;
    VERIFY(Ov002_GetSlotMaskWhere(&query,face_down)==(1u|(1u<<26)));
    VERIFY(pc_count_slots(&query,face_down,0,0,10,1)==1);
    VERIFY(pc_count_slots(&query,face_down,0,0,10,0)==2);
    events->fit_flag=1;
    VERIFY(Ov002_CountSlotsWhere(&query,face_down)==2 && !events->fit_flag);
    VERIFY(Ov002_CountSlotsWhereExcept(&query,face_down,0x0a01)==1);
    d->players[1].slots[10].active=1;
    VERIFY(Ov002_GetSlotMaskWhere(&query,face_down)==1);
    memset(d->players,0,sizeof d->players);
    query=(PcTrigger){.id=0x0fee};
    entry=Ov002_FindEffectRecord(&query);
    VERIFY(entry && Ov002_HasStartEffectHandler(&query) && Ov002_HasChooseEffectHandler(&query));
    query.mode=2;
    query.kind=0x23;
    VERIFY(Ov002_FindEffectRecord(&query)==entry);
    query.kind=0;
    VERIFY(!Ov002_FindEffectRecord(&query));
    query.id=0x0fe0;
    entry=Ov002_FindEffectRecord(&query);
    VERIFY(entry && entry->resolve==Resolve_Ov002_ResolveKuriboh && Ov002_HasResolveEffectHandler(&query));
    VERIFY(Ov002_HasPlayerStartedEffect(0xfb6) && Ov002_HasPlayerStartedEffect(0x1b4e));
    VERIFY(!Ov002_HasPlayerStartedEffect(0xfb5) && !Ov002_HasPlayerStartedEffect(0x1b4f));
    TargetFilter filters[]={Ov002_FilterStandbyTribute,Ov002_FilterStandbySpellCounter};
    for (unsigned i=0;i<2;i++) {
        d->selectionDone=d->actionRunning=d->selectionCard=1;
        pc_request_target_filter(filters[i]);
        VERIFY(d->selectionKind==7 && !d->actionRunning && !d->selectionDone && !d->selectionCard);
        TargetFilter selected=pc_target_filter(d->selectionKind,d->selectionFilter);
        VERIFY(selected==filters[i] && selected(0,11,0)==0);
        Ov002_StartLocalSelection(2);
        VERIFY(!pc_target_filter(d->selectionKind,d->selectionFilter));
    }
    Ov002Battle *b=&gOv002_Battle;
    /* Card_GetIndex accepts every 13-bit ID from 4000 onward.
     * Other IDs in the scoring fixtures use property record zero. */
    uint16_t indices[8192-4000]={0,1};
    uint32_t properties[][2]={{4000,0},{4001,0}};
    DuelCardTables fixture={.indices=indices,.properties=properties};
    DuelCardTables *saved=gCardData;
    gCardData=&fixture;
    int flip_error=check_flip(d);
    if (flip_error) return flip_error;
    int state_error=check_state_providers(d,events);
    if (state_error) return state_error;
    int activation_result=activation_table_check(d,events);
    if (activation_result) return activation_result;
    for (int player=0; player<2; ++player) {
        gOv002_DuelInfo[1]=player;
        d->selectionDone=d->actionRunning=d->selectionCard=1;
        Ov002_StartKind7LocalSelection(PC_ATTACK_TARGET);
        VERIFY(d->selectionKind==7 && d->selectionFilter==PC_ATTACK_TARGET);
        VERIFY(d->selectionPlayer==player && !d->actionRunning && !d->selectionDone && !d->selectionCard);
        d->selectionDone=d->actionRunning=d->selectionCard=1;
        Ov002_StartKind9CardSelection(PC_ATTACK_TARGET);
        VERIFY(d->selectionKind==9 && d->selectionFilter==PC_ATTACK_TARGET);
        VERIFY(d->selectionPlayer==player && !d->actionRunning && !d->selectionDone && !d->selectionCard);
        Ov002_StartKind7LocalSelection(PC_ATTACK_TRIBUTE);
        VERIFY(d->selectionKind==7 && d->selectionFilter==PC_ATTACK_TRIBUTE);
        b->player=player;
        b->slot=0;
        TargetFilter target=pc_battle_target_filter(7,PC_ATTACK_TARGET);
        TargetFilter tribute=pc_battle_target_filter(7,PC_ATTACK_TRIBUTE);
        VERIFY(target && tribute && target!=tribute);
        VERIFY(target==pc_battle_target_filter(9,PC_ATTACK_TARGET));
        VERIFY(!target(player,0,0) && !target(1-player,0,0));
        VERIFY(!target(1-player,3,2) && !tribute(player,4,1));
        Ov002Player *own=&d->players[player], *other=&d->players[1-player];
        extern int Ov002_GetSlotController(int side, int index, int mode);
        own->slots[2].card.player=player;
        VERIFY(Ov002_GetSlotController(player,2,0)==player);
        own->slots[2].flags=1;
        VERIFY(Ov002_GetSlotController(player,2,0)==1-player);
        own->slots[2].chain=1;
        d->nodes[1]=(Ov002Node){.pair=0x11cf,.kind=1,.value=player};
        VERIFY(Ov002_GetSlotController(player,2,0)==player);
        VERIFY(Ov002_GetSlotController(player,2,1)==1-player);
        own->slots[2]=(Ov002Slot){0};
        d->nodes[1]=(Ov002Node){0};
        own->slots[0].card.id=4000;
        own->slots[1].card.id=4001;
        other->slots[3].card.id=4001;
        VERIFY(target(1-player,1,2)==0x800 && Ov002_CountAttackTargets(player,0)==1);
        VERIFY(!tribute(player,0,0) && tribute(player,0,1)==0x800);
        VERIFY(!tribute(1-player,0,3));
        b->other=1-player;
        b->otherSlot=3;
        own->slots[0].card.index=5;
        own->slots[0].card.player=player;
        other->slots[3].card.index=11;
        other->slots[3].card.player=1-player;
        d->records[23-player].count=3;
        VERIFY((unsigned char *)&gOv002_AttackSnapshot==(unsigned char *)b+0xec);
        Ov002_SaveAttackChoices(&gOv002_AttackSnapshot);
        VERIFY(gOv002_AttackSnapshot.attackerCopy==10+player);
        VERIFY(gOv002_AttackSnapshot.targetCopy[3]==23-player);
        VERIFY(gOv002_AttackSnapshot.targetCount[3]==3);
        VERIFY(!Ov002_HaveBattleParticipantsChanged());
        d->records[23-player].count=1;
        VERIFY(Ov002_HaveBattleParticipantsChanged());
        b->direct=1;
        VERIFY(!Ov002_HaveBattleParticipantsChanged());
        own->slots[0].card.index++;
        VERIFY(Ov002_HaveBattleParticipantsChanged());
        memset(b,0,sizeof *b);
        Ov002BattleCard *attacker=&b->sides[player], *defender=&b->sides[1-player];
        attacker->player=player;
        attacker->slot=2;
        defender->player=1-player;
        defender->slot=3;
        Ov002_RecordBattleDamage(attacker,defender,700);
        VERIFY(b->damage[0].source==player && b->damage[0].target==1-player);
        VERIFY(b->damage[0].amount==700 && b->damage[0].targetSlot==3);
        Ov002_RecordBattleDamage(attacker,NULL,400);
        VERIFY(b->damage[1].amount==400 && b->damage[1].targetSlot==5);
        VERIFY(b->damage[0].amount==700);
        other->slots[11].chain=1;
        d->nodes[1]=(Ov002Node){.pair=0x1930};
        Ov002_RecordBattleDamage(attacker,defender,500);
        VERIFY(b->damage[1].target==player && b->damage[1].targetSlot==2);
        b->damage[0].amount=0;
        defender->id=0x14a4;
        other->slots[11].chain=0;
        Ov002_RecordBattleDamage(attacker,defender,600);
        VERIFY(b->damage[0].target==player && b->damage[0].targetSlot==2);
        memset(b,0,sizeof *b);
        extern int Ov002_AiIsPriorityCard(int id, int flag);
        VERIFY(Ov002_AiIsPriorityCard(0x1466,player)==!player);
        VERIFY(Ov002_AiIsPriorityCard(0x10f4,player));
        extern int Card_GetDeckLimit(int key);
        VERIFY(Card_GetDeckLimit(0x1386)==0);
        VERIFY(Card_GetDeckLimit(0x1657)==1);
        VERIFY(Card_GetDeckLimit(0x1548)==2);
        VERIFY(Card_GetDeckLimit(-1)==3);
        extern int Ov002_CountSetSpellTraps(int player);
        extern int Ov002_AiScoreCreatureSwapTarget(int player, int index);
        extern int Ov002_AiPickSlotByScore(int player, unsigned mask, int (*score)(int,int));
        const unsigned shift = player * 16;
        const int seed = d->randomSeed;
        own->slots[5].card.id = 0x118a;
        own->slots[5].active = 0;
        VERIFY(Ov002_CountSetSpellTraps(player)==1);
        own->slots[5].active = 1;
        VERIFY(Ov002_CountSetSpellTraps(player)==0);
        VERIFY(Ov002_AiPickSlotByScore(player,0,Ov002_AiScoreCreatureSwapTarget)==-1);
        VERIFY(Ov002_AiPickSlotByScore(player,32u<<shift,Ov002_AiScoreCreatureSwapTarget)==5);
        VERIFY(d->randomSeed==seed);
        own->slots[6].card.id = 0x156d;
        VERIFY(Ov002_AiPickSlotByScore(player,96u<<shift,Ov002_AiScoreCreatureSwapTarget)==5);
        VERIFY((unsigned)d->randomSeed==(unsigned)seed*0x343fdu+0x269ec3u);
        own->slots[5]=(Ov002Slot){0};
        own->slots[6]=(Ov002Slot){0};
        PcAiCard candidate={.id=0xfa6,.side=player};
        Ov002Slot saved[5];
        memcpy(saved,own->slots,sizeof saved);
        memset(own->slots,0,sizeof saved);
        VERIFY(test_Ov002_AiUsesShiftingShadows(&candidate,NULL));
        candidate.mode=1;
        VERIFY(!test_Ov002_AiUsesShiftingShadows(&candidate,NULL));
        own->slots[4].card.id=candidate.id;
        own->slots[4].flags=1u<<8;
        VERIFY(test_Ov002_AiUsesShiftingShadows(&candidate,NULL));
        own->slots[4].active=1;
        VERIFY(!test_Ov002_AiUsesShiftingShadows(&candidate,NULL));
        memcpy(own->slots,saved,sizeof saved);
        candidate.mode=0;
        own->lifePoints=1000;
        other->lifePoints=1500;
        VERIFY(!test_Ov002_AiUsesTremendousFire(&candidate,NULL));
        --other->lifePoints;
        VERIFY(test_Ov002_AiUsesTremendousFire(&candidate,NULL));
        own->lifePoints=other->lifePoints=0;
        own->deckCount=0;
        VERIFY(test_Ov002_AiUsesThunderDragon(&candidate,NULL)==0);
        own->deck[0].id=0xfa6;
        own->deck[1].id=0xfa7;
        own->deck[2].id=0xfa8;
        own->deckCount=3;
        VERIFY(test_Ov002_AiUsesThunderDragon(&candidate,NULL)==2);
        VERIFY(test_Ov002_AiAlwaysAcceptCard(&candidate,NULL)==1);
        for (int count=0; count<=6; ++count) {
            own->deckCount=count;
            other->deckCount=6-count;
            for (int index=0; index<6; ++index) {
                own->deck[index].id=4100+index;
                other->deck[index].id=4200+index;
            }
            gOv002_CardList.count=0;
            Ov002_ListCardsForBigEye(player,0x1051,0);
            int limit=count<5?count:5;
            VERIFY(gOv002_CardList.count==limit);
            for (int j=0; j<limit; ++j)
                VERIFY((gOv002_CardListCards[j]&8191)==4100+j && gOv002_CardListAreas[j]==13);
            gOv002_CardList.count=0;
            Ov002_ListCardsForAncientTelescope(player,0x12f4,0);
            limit=count?6-count:5;
            VERIFY(gOv002_CardList.count==limit);
            for (int j=0; j<limit; ++j)
                VERIFY((gOv002_CardListCards[j]&8191)==4200+j && gOv002_CardListAreas[j]==13);
        }
        int (*summon[])(int,int,int)={Ov002_StartDeckSummon,Ov002_StartExtraDeckSummon};
        for (int action=0; action<2; ++action) {
            int index=20+2*action+player;
            d->records[index].id=4100+index;
            d->selectionDone=1;
            VERIFY(summon[action](player,4100+index,index)==1);
            VERIFY(d->selectedCopy==index && d->selectedPlayer==player && d->selectionDone==0);
            VERIFY(gOv002_Selection.index==index && gOv002_Selection.player==player);
            VERIFY(gOv002_Selection.card==4100+index);
        }
        memset(&gOv002_Selection,0,sizeof gOv002_Selection);
        own->graveCount=3;
        own->grave[0].id=own->grave[2].id=4001;
        VERIFY(Ov002_CountInGraveWhere(player,is_test_card)==2);
        memset(own,0,sizeof *own);
        memset(other,0,sizeof *other);
        d->battleStep=4;
        d->battleStepState=3;
        b->replay=0;
        Ov002_CancelAttackSelection(player,2);
        VERIFY(d->battleStep==1 && d->battleStepState==0);
        d->players[player].slots[5].card.id=0x13f9;
        VERIFY(Ov002_ClearFairyBoxLinks()==1);
        d->players[player].slots[5].card.id=0;
    }
    Ov002_UpdateDuelRecordMax(17,2);
    Ov002_UpdateDuelRecordMax(17,1);
    VERIFY(Ov002_GetDuelRecord(17)==2);
    Ov002_UpdateDuelRecordMax(17,3);
    VERIFY(Ov002_GetDuelRecord(17)==3);
    gCardData=saved;
    b->player=0;
    gOv002_DuelInfo[1]=0;
    memset(d,0,sizeof *d);
    int link=2,zero=0;
    memset(d,0xff,sizeof(*d));
    memset(b,0xff,sizeof(*b));
    memcpy(gOv002_PlayerTypes,&link,4);
    Ov002_ResetDuelState();
    VERIFY(d->linked==1 && d->phase==7 && !d->players[1].graveCount);
    VERIFY(!memcmp(gOv002_BattleSides,&zero,4) && !memcmp(gOv002_BattleDamage,&zero,4));
    b->sides[0].player=1;
    int read;
    extern int read_battle_side(void);
    read=read_battle_side();
    VERIFY(read==1);
    memcpy(gOv002_PlayerTypes,&zero,4);
    for (int side=0;side<2;side++) {
        int first=31+side,second=41+side,count=3;
        Ov002Player *p=&d->players[side];
        Ov002_PutOnTopOfDeck(side,&(Ov002CardWord){.raw=first});
        Ov002_PutOnTopOfDeck(side,&(Ov002CardWord){.raw=second});
        memcpy(&read,gOv002_Duel_DeckCount+side*0x868,4);
        VERIFY(read==2 && p->deck[0].id==second && p->deck[1].id==first);
        memcpy(gOv002_Duel_GraveCount+side*0x868,&count,4);
        p->grave[0].id=p->grave[2].id=first;
        p->grave[1].id=second;
        VERIFY(Ov002_CountInGrave(side,first)==2 && Ov002_CountInGrave(side,second)==1);
        VERIFY(Ov002_GetLowestSteelScorpionValue(side,4)==0);
        unsigned i=1+side*3;
        p->slots[4].chain=i;
        d->nodes[i]=(Ov002Node){.pair=0x1130,.value=95,.next=i+1};
        d->nodes[i+1]=(Ov002Node){.pair=0x1131,.value=1,.next=i+2};
        d->nodes[i+2]=(Ov002Node){.pair=0x1130,.value=49+side};
        int target=1;
        VERIFY(Ov002_FindSlotNodeWhere(side,4,stop_on_value,&target)==&d->nodes[i+1]);
        VERIFY(Ov002_GetLowestSteelScorpionValue(side,4)==49+side);
        p->slots[2]=(Ov002Slot){.active=1,.card.id=0x164e};
        VERIFY(Ov002_GetSpellImmunityMask(side,2)==3);
        events->immunity_blocked=1;
        VERIFY(!Ov002_GetSpellImmunityMask(side,2));
        events->immunity_blocked=0;
        p->slots[2]=(Ov002Slot){0};
        p->nextIndex=126;
        p->lastIndex=63;
        VERIFY(Ov002_TakeNextCardIndex(side)==126 && p->nextIndex==127);
        VERIFY(Ov002_TakeNextCardIndex(side)==127 && p->nextIndex==65);
        Ov002_WriteSlotFlag(side,4,21,1);
        VERIFY(p->slots[4].flags==(1u<<21));
        Ov002_WriteSlotFlag(side,4,21,0);
        VERIFY(!p->slots[4].flags);
        int key=2*(71+side)+side;
        Ov002CardWord c={.id=31,.index=71+side,.player=side};
        Ov002CardWord other=c;
        other.player=!side;
        p->deck[0]=p->extra[0]=p->grave[0]=p->removed[0]=other;
        p->deck[1]=p->extra[1]=p->grave[1]=p->removed[1]=c;
        p->grave[2]=p->removed[2]=other;
        p->extraCount=2;
        p->removedCount=3;
        p->removedValues[1]=78;
        p->removedValues[2]=90;
        VERIFY(Ov002_FindInDeck(side,key)==1 && Ov002_FindInExtraDeck(side,key)==1);
        VERIFY(Ov002_FindInDeck(side,key+2)==-1 && Ov002_FindInExtraDeck(side,key+2)==-1);
        VERIFY(Ov002_FindInGrave(side,key)==1 && Ov002_FindInRemoved(side,key)==1);
        Ov002_MoveGraveCopyToEnd(side,key);
        Ov002_MoveRemovedCopyToEnd(side,key);
        VERIFY(Ov002_FindInGrave(side,key)==2 && Ov002_FindInRemoved(side,key)==2);
        VERIFY(p->removedValues[1]==90 && p->removedValues[2]==78);
        VERIFY(p->removedCount==3 && p->graveCount==3);
        VERIFY(Ov002_GetRawCardIdAt(side,13,0)==31);
        VERIFY(Ov002_GetRawCardIdAt(side,14,2)==31);
        d->randomSeed=1;
        Ov002_ShuffleDeck(side);
        VERIFY((u32)d->randomSeed==0xc823f683u);
        VERIFY(Ov002_FindInDeck(side,key)==0);
        VERIFY(Ov002_FindInExtraDeck(side,key)==1);
        PcCommandQueue *q=&gOv002_CommandQueue;
        q->count=0;
        Ov002_QueueSetSlotFlag(side,4,21,1);
        Ov002_QueueSetSlotFlag(side,4,21,1);
        VERIFY(q->count==1 && q->entries[0].number==(0x2a | (side<<15)));
        VERIFY(q->entries[0].kind==4 && q->entries[0].id==21 && q->entries[0].flags==1);
        Ov002_QueueSetSlotFlag(side,4,21,0);
        VERIFY(q->count==2 && !q->entries[1].flags && !p->slots[4].flags);
        q->count=0;
    }
    Ov002_ResetDuelState();
    VERIFY(!d->linked && d->phase==7 && !d->players[0].deckCount && !d->players[1].graveCount);
    return 0;
}
