/* EUR 021e4ba8. The trigger pool and the native owner share the chain
 * binding with 021e3dac. Original effect ordering is significant. */
#include "chain.h"
#include "list_owner.h"
#include "links/trigger_actions.h"
#include <stdlib.h>
struct node; struct Node; struct Self; struct Ov002Self2; struct Card;
extern int gOv002_DuelInfo[];

static int move_by_effect(PcTrigger *card, int player, int index)
{
    if ((unsigned)index > 10) return 0;
    u32 mask = 1u << (index + player*16);
    return (pc_move_trigger_slots(card,mask,14,10) & mask) != 0;
}

#define FIELD(p,i) (&duel->players[(p)&1].slots[i])
#define CARD(p,i) (&FIELD(p,i)->card)
#define HAND(p,i) (&duel->players[(p)&1].hand[i])
#define KEY(e) ((e)->index*2 + (e)->player)
#define ACTIVE(e) ((e)->active & ~(((e)->flags>>6)&1) & ~((((e)->flags>>1)|((e)->flags>>2))&1))
#define MARK(r) ((r)->flag2=1, Ov002_DisableSlotCopyAndShowNegation((r)->side,(r)->slot,(r)->index))
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int x);
extern int Card_IsArchfiend(int x);
extern int Card_GetMaxCounters(int x);
extern int Ov002_DecideDuelWinner(void);
extern void Ov002_RecordSpellTrapActivation(PcTrigger *p, int n);
extern void Ov002_SendShortLinkMessage(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_SendLinkMessage(int a, int b, void *c, int n);
extern int Ov002_CountEnabledSlotLinksById(int arg0, int arg1, int arg2);
extern u16 Ov002_FindLinkSourceById(int arg0,int arg1,int arg2,int arg3);
extern unsigned short Ov002_FindActiveLinkSourceByFlag5(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_MatchesArchfiendDieRoll(int arg0, int arg1);
extern int Ov002_GetSlotCounterBelowLimit(int player, int idx);
extern int Ov002_GetSlotSpellCounterCount(int arg0, int arg1);
extern int Ov002_GetSlotCardId(int player, int idx);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveAttackMonstersWithBattle(int self, int id);
extern int Ov002_IsSlotProhibited(int a, int b);
extern int Ov002_CountInHand(int arg0, int arg1);
extern int Ov002_FindInHandById(int player, int arg1);
extern int Ov002_GetSlotType(int player, int slot);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueFlipCard(int player,int index,int active,int card,int extra);
extern int Ov002_QueueChangePosition(int player, int idx, int active, int limit, int self, int other);
extern void Ov002_DisableSlotCopyAndShowNegation(int player, int idx, int value);
extern void Ov002_QueueChangeCappedCounters(int a, int b, int c);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, unsigned short v);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern void Ov002_QueueShowActiveCardEffects(int arg0, int arg1);
extern void Ov002_QueueShowCardEffect(int arg0, int arg1);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
extern void Ov002_QueueGainLifePoints(int side,int amount);
extern void Ov002_QueueWait(int arg0);
extern void Ov002_QueueSetSlotFlag(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_IsRemoteEffect(struct Ov002Self2 *self);
extern int Ov002_TryTriggerEffect(int arg0, int arg1, int arg2);
extern int Ov002_ShouldSendToGraveAfterChain(unsigned short *p);
struct Card;
extern int Ov002_CanResolveLink(struct Card *card);
extern int Ov002_IsCardEffectNegated(struct Self *self);
extern unsigned short Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern void Ov002_RefreshMovedTargetSlot(struct Node *self, int index);
extern void Ov002_ApplyRoyalWritOfTaxation(int card);
extern int Ov002_RecheckFieldEffects(void);
extern void Ov002_RequestDieRoll(int player, int slot);
int pc_resolve_chain(LegacyEvents *events, PcChain *chain) {
 Ov002Duel *duel=&gOv002_Duel;
 PcTrigger *cards=events->entries+32;
 if (events->secondary_count>16 || (unsigned)events->pending>16 ||
     (!events->secondary_count && events->resolution_step<102)) abort();
 int current=(int)events->secondary_count-1;
 PcTrigger *r = current>=0 ? &cards[current] : NULL;
 PcTrigger *prev;
 int i, j, side, index, id, loc;
 if (events->secondary_count>1) prev=r-1; else prev=0;
 switch (events->resolution_step) {
 case 0: {
  int player, slot, cardid;
  events->reactions.count=0; events->reactions.running=0;
  if (events->secondary_count<2) { events->resolution_step+=2; return 1; }
  Ov002_QueueWait(0x1e);
  if (events->secondary_count>=3) {
   for (player=0;player<2;player++) {
    for (slot=0;slot<5;slot++) {
     if (FIELD(player,slot)->card.id && FIELD(player,slot)->active && !(((FIELD(player,slot)->flags>>1)|(FIELD(player,slot)->flags>>2))&1)) {
      cardid=Ov002_GetSlotCardId(player,slot);
      switch(cardid) {
      case 0x1ae9: case 0x1aea:
       if (!Ov002_SlotHasEffect(player,slot,0x1ae0)) Ov002_QueueAddSlotEffect(player,slot,0x1ae0,3,0);
       break;
      }
     }
    }
   }
  }
  events->resolution_step++; return 1;
 }
 case 1: {
  u32 idx=r->slot;
  u32 owner=r->side;
  Ov002_QueueCommand((u16)((owner?0x8000:0)|0x13),(u16)idx,(u16)(current+1),0);
  events->resolution_step++; return 1;
 }
 case 2:
  if (duel->linked) Ov002_SendShortLinkMessage(0x13,(u16)current,0,0);
  events->depth=events->secondary_count-1; events->resolution_step++;
  /* fall through */
 case 3:
  if (!r->flag2 && Ov002_IsCardEffectNegated((struct Self *)r)) { MARK(r); }
  events->resolution_step++; events->target=0; events->attempt=0;
  duel->replyValues[0]=0;
  for (i=0;i<r->target_count;i++) Ov002_RefreshMovedTargetSlot((struct Node *)r,i);
  return 1;
 case 4:
  if (r->flag1 || r->flag2) {
   if (r->mode==2 || r->index != KEY(CARD(r->side,r->slot))) { events->resolution_step++; return 1; }
  }
  while (events->target<r->target_count) {
   loc=Ov002_GetTargetSlot((struct node *)r,events->target);
   side=(u8)loc; index=(u8)((u16)loc>>8);
   j=events->target;
   if (index<=4 && Ov002_IsTargetStillThere(r,j,&loc)) {
    id=Ov002_GetSlotCardId(side,index);
    if (pc_target_fits(r,side,index)) {
     if (events->attempt==0) {
      if (Card_GetType(r->id)==0x16 && Ov002_CountEnabledSlotLinksById(side,index,0x1660)) {
       int pair=Ov002_FindLinkSourceById(side,index,0x1660,1);
       int slot=((u16)pair>>8)&0xff;
       Ov002_QueueCardActivation((u8)pair,(u8)slot,KEY(CARD((u8)pair,(u8)slot)));
       MARK(r);
       if (r->slot<=10) Ov002_DestroySlotByCardId(r->side,r->slot,r->side!=side,0x1660);
       events->resolution_step++; return 1;
      }
      if (Card_GetType(r->id)==0x16 && FIELD(side,index)->active && Ov002_GetSlotType(side,index)==15 && Ov002_CountActiveCardsOf(side,0x14ca,-1)) {
       Ov002_QueueShowActiveCardEffects(side,0x14ca); MARK(r);
       if (r->slot<=10) Ov002_DestroySlotByCardId(r->side,r->slot,r->side!=side,0x1660);
       events->resolution_step++; return 1;
      }
      if (!Card_IsMonster(r->id) && r->target_count==1 && FIELD(side,index)->active && Ov002_GetSlotType(side,index)==7 && Ov002_CountActiveAttackMonstersWithBattle(side,0x1a07) && !r->flag2) { MARK(r); }
      if (Card_GetType(r->id)==0x16) {
       int pair=Ov002_FindActiveLinkSourceByFlag5(side,index,0x184b,0);
       if (pair!=0xffff) {
        int i=(u8)((u16)pair>>8);
        Ov002_QueueCardActivation((u8)pair,i,KEY(CARD((u8)pair,i))); MARK(r);
        if (r->slot<=10) Ov002_QueueAddSlotEffect(r->side,r->slot,0x17c2,5,0);
        Ov002_QueueSetSlotFlag((u8)pair,i,5,1);
       }
      }
      switch (id) {
      case 0x129c: case 0x18bd: {
       if (Card_GetType(r->id)!=0x16 || r->target_count!=1) break;
       if (!FIELD(side,index)->active && !Ov002_IsSlotProhibited(side,index)) {
        if (!FIELD(side,index)->value || !Ov002_SlotHasEffect(0,11,0x12bf)) {
         if (!FIELD(side,index)->value) Ov002_QueueChangePosition(side,index,0,0,id,0);
         Ov002_QueueFlipCard(side,index,0,0,0);
         r->flag3=r->flag2=r->flag1=1;
         Ov002_QueueCardActivation(side,index,KEY(CARD(side,index)));
         Ov002_DisableSlotCopyAndShowNegation(r->side,r->slot,r->index);
         events->resolution_step++; return 1;
        }
       }
       break;
      }
      case 0x14c4: case 0x14c7:
       if (Card_GetType(r->id)==0x16 && ACTIVE(FIELD(side,index))) {
        Ov002_QueueCardActivation(side,index,KEY(CARD(side,index))); MARK(r);
        if (r->slot<=10) Ov002_DestroySlotByCardId(r->side,r->slot,r->side!=side,0x1660);
        events->resolution_step++; return 1;
       }
       break;
      case 0x14d5: case 0x14da: case 0x1ab9:
       if (Card_GetType(r->id)==0x17 && ACTIVE(FIELD(side,index))) {
        Ov002_QueueCardActivation(side,index,KEY(CARD(side,index))); MARK(r);
        if (r->slot<=10) Ov002_DestroySlotByCardId(r->side,r->slot,r->side!=side,0x1660);
        events->resolution_step++; return 1;
       }
       break;
      case 0x1529:
       if (!Ov002_GetSlotCounterBelowLimit(side,index)) break;
       /* fall through */
      case 0x1534:
       if (!Card_IsMonster(r->id) && r->mode==0 && ACTIVE(FIELD(side,index))) {
        PcTrigger tmp={0};
        tmp.id=id; tmp.mode=1; tmp.index=(u16)KEY(CARD(side,index));
        tmp.side=(u16)side; tmp.slot=(u16)index;
        Ov002_QueueCardActivation(side,index,KEY(CARD(side,index)));
        r->flag3=r->flag2=r->flag1=1;
        Ov002_DisableSlotCopyAndShowNegation(r->side,r->slot,r->index);
        move_by_effect(&tmp,r->side,r->slot);
        events->resolution_step++; return 1;
       }
       break;
      case 0x1614:
       if (Card_IsMonster(r->id) && r->target_count==1 && (r->slot<=4 || r->slot>10) && ACTIVE(FIELD(side,index)) && !r->flag2) {
        Ov002_QueueCardActivation(side,index,KEY(CARD(side,index))); MARK(r);
       }
       break;
      case 0x172e:
       if (r->side!=side) {
        if (!Card_IsMonster(r->id) || (r->slot>=5 && r->slot<10)) {
         if (ACTIVE(FIELD(side,index)) && !r->flag2) { Ov002_QueueCardActivation(side,index,KEY(CARD(side,index))); MARK(r); }
        }
       }
       break;
      case 0x1812:
       if (r->side!=side && Card_GetType(r->id)==0x16 && ACTIVE(FIELD(side,index)) && !r->flag2) {
        Ov002_QueueCardActivation(side,index,KEY(CARD(side,index))); MARK(r);
       }
       break;
      case 0x1a1d:
       if (r->target_count==1 && (!Card_IsMonster(r->id) || (r->slot>=5 && r->slot<10)) && FIELD(side,index)->counter==0x1a2f && ACTIVE(FIELD(side,index)) && !r->flag2) {
        Ov002_QueueCardActivation(side,index,KEY(CARD(side,index))); MARK(r);
       }
       break;
      case 0x168c: case 0x168d: case 0x168f: case 0x1690: case 0x1691: case 0x1692:
       if (ACTIVE(FIELD(side,index)) && r->side!=side) {
        if (duel->replyValues[0]==0) {
         Ov002_QueueCardActivation(side,index,KEY(CARD(side,index)));
         Ov002_RequestDieRoll(side,index); return 1;
        }
        if (Ov002_MatchesArchfiendDieRoll(id,duel->replyValues[0])) {
         MARK(r);
         if (r->slot<=10) Ov002_DestroySlotByCardId(r->side,r->slot,r->side!=side,id);
         events->resolution_step++; return 1;
        }
        duel->replyValues[0]=0;
       }
       break;
      }
      if (r->side!=side && Card_IsArchfiend(id) && FIELD(side,index)->active && Ov002_CountActiveCardsOf(side,0x168e,-1)) {
       Ov002_QueueShowCardEffect(side,id); events->attempt++; return 1;
      }
     } else {
      if (events->attempt<=Ov002_CountActiveCardsOf(side,0x168e,-1)) {
       if (!duel->replyValues[0]) { Ov002_RequestDieRoll(side,index); return 1; }
       if (Ov002_MatchesArchfiendDieRoll(0x168e,duel->replyValues[0])) {
        MARK(r);
        if (r->slot<=10) Ov002_DestroySlotByCardId(r->side,r->slot,r->side!=side,id);
        events->resolution_step++; return 1;
       }
       duel->replyValues[0]=0; events->attempt++; return 1;
      }
     }
    }
   } else if (index==14 && !r->flag2 && Ov002_CountActiveCards(0x17b9)) {
    Ov002_QueueShowActiveCardEffects(-1,0x17b9); MARK(r);
   }
   events->target++; events->attempt=0;
  }
  events->resolution_step++; return 1;
 case 5:
  chain->owner=r; pc_swap_list_owner(r); events->result=0x80; events->target=0; events->attempt=0;
  if (Ov002_IsRemoteEffect((struct Ov002Self2 *)r)) {
   Ov002_SendLinkMessage(0x18,events->secondary_count-1,r,0x18);
  } else {
   if (!r->flag1) {
    if (!Card_IsMonster(r->id) && gOv002_DuelInfo[1]==(r->side^r->flag14)) duel->records[r->index].known=1;
    Ov002_RecordSpellTrapActivation(r,events->secondary_count-1);
   }
   if (!Ov002_CanResolveLink((struct Card *)r)) { events->result=0; events->resolution_step=7; return 1; }
  }
  events->resolution_step++; return 1;
 case 6:
  if (!Ov002_IsRemoteEffect((struct Ov002Self2 *)r)) events->result=pc_resolve_effect(r,prev);
  if (!events->result) events->resolution_step++;
  return 1;
 case 7: {
  int n;
  if (r->slot<=10 && KEY(CARD(r->side,r->slot))==r->index && FIELD(r->side,r->slot)->active && Ov002_ShouldSendToGraveAfterChain((u16 *)r))
   Ov002_QueueSetSlotFlag(r->side,r->slot,3,1);
  if (!r->flag1 && !r->mode) {
   for (int s=0;s<2;s++) {
    int p,i,id;
    p=duel->turnPlayer^s;
    for (i=0;i<=10;i++) {
     id=Ov002_GetSlotCardId(p,i);
     if (!id || !ACTIVE(FIELD(p,i)) || !Ov002_SlotHasEffectValue(p,i,0x161a,r->index)) continue;
     if (Card_IsMonster(id)) { if (i<5) { /* monster slot */ } else continue; }
     else { if (i<=4) continue; }
     switch (id) {
     case 0x15fe:
      Ov002_QueueCardActivation(p,i,KEY(&FIELD(p,i)->card)); Ov002_QueueGainLifePoints(p,0x1f4); break;
     case 0x1520:
      Ov002_QueueCardActivation(p,i,KEY(&FIELD(p,i)->card)); Ov002_QueueAddSlotEffect(p,i,(u16)id,2,0xc8); break;
     case 0x184f: case 0x171d:
      Ov002_QueueCardActivation(p,i,KEY(&FIELD(p,i)->card)); Ov002_QueueLoseLifePointsByEffect(r->side,0x3e8,r->side!=p,id); break;
     case 0x1964:
      if (p==r->side) { Ov002_QueueCardActivation(p,i,KEY(&FIELD(p,i)->card)); Ov002_QueueLoseLifePointsByEffect(1-p,0x190,1,id); }
      break;
     case 0x1982:
      Ov002_QueueCardActivation(p,i,KEY(&FIELD(p,i)->card)); Ov002_QueueLoseLifePointsByEffect(1-p,0x3e8,1,id); break;
     case 0x16bb:
      Ov002_TryTriggerEffect((((u32)p<<31)&0x80000000)|(((p!=r->side)<<24)&0x1000000)|0x200000|(((u32)i<<16)&0x1f0000)|(u16)id,(u16)KEY(&FIELD(p,i)->card),0); break;
     case 0x1a22: case 0x1a26: case 0x1a37:
      Ov002_TryTriggerEffect((((u32)p<<31)&0x80000000)|0x200000|(((u32)i<<16)&0x1f0000)|(u16)id,(u16)KEY(&FIELD(p,i)->card),0); break;
     default:
      n=Ov002_GetSlotSpellCounterCount(p,i);
      if (n<Card_GetMaxCounters(id)) {
       Ov002_QueueChangeCappedCounters(p,i,1);
       if (Ov002_GetSlotCardId(p,i)==0x16de && Ov002_GetSlotSpellCounterCount(p,i)+1==4) Ov002_QueueAddSlotEffect(p,i,0x16de,3,r->side);
      }
      break;
     }
    }
   }
  }
  if (!r->flag1 && (!r->flag5 || current>=15 || r[1].id!=0x1975) && r->target_count) {
   for (int s=0;s<2;s++) {
    int p,i;
    p=duel->turnPlayer^s;
    for (i=0;i<=4;i++) {
     if (FIELD(p,i)->card.id && ACTIVE(FIELD(p,i)) && Ov002_SlotHasEffectValue(p,i,0x1596,r->index)) Ov002_QueueAddSlotEffect(p,i,0x1598,2,0);
    }
   }
  }
  if (!r->flag1 && r->slot<=10 && !r->mode && Ov002_SlotHasEffectValue(r->side,11,0x1379,r->index)) {
   Ov002_QueueShowCardEffect(r->side,0x1379); Ov002_QueueLoseLifePointsByEffect(r->side,0x7d0,0,0x1379);
  }
  Ov002_ApplyRoyalWritOfTaxation(r->id);
  if (Card_GetIcon(r->id)==1 && prev && prev->side!=r->side && prev->flag1 && !(duel->flags&1) && Ov002_CountInHand(r->side,0x190a)) {
   Ov002_TryTriggerEffect((((u32)r->side<<31)&0x80000000)|0x50190a,(u16)KEY(HAND(r->side,Ov002_FindInHandById(r->side,0x190a))),prev->id);
  }
  if (Card_GetIcon(r->id)==1 && !r->flag1 && !(duel->flags&1) && Ov002_CountInHand(r->side,0x1a28)) {
   Ov002_TryTriggerEffect((((u32)r->side<<31)&0x80000000)|0x501a28,(u16)KEY(HAND(r->side,Ov002_FindInHandById(r->side,0x1a28))),0);
  }
  if (r->flag1) {
   switch (r->id) {
   case 0x12d2: case 0x12de: case 0x1710: case 0x1973: case 0x1af7:
    Ov002_QueueRemoveSlotEffect(r->side,11,r->id,0); break;
   }
  }
  events->resolution_step=100; return 1;
 }
 case 100:
  if (r->slot<=10 && ((FIELD(r->side,r->slot)->flags>>1)&1)) {
   Ov002_QueueCommand((u16)((r->side?0x8000:0)|0x39),r->slot,0,0); return 1;
  }
  if (Ov002_RecheckFieldEffects()) return 1;
  events->resolution_step++; return 1;
 case 101:
  Ov002_DecideDuelWinner();
  if (--events->secondary_count) { events->resolution_step=1; return 1; }
  events->resolution_step++;
  /* fall through */
 case 102: {
  events->reactions.blocked=1;
  for (index=events->pending-1;index>=0;index--) {
   r=&cards[index];
   if (r->slot<=10) {
    if (FIELD(r->side,r->slot)->card.id && FIELD(r->side,r->slot)->active && ((FIELD(r->side,r->slot)->flags>>3)&1)) Ov002_SendSlotToGraveByCardId(r->side,r->slot,0,0);
   }
  }
  for (int s=0;s<2;s++) {
   int p,i,id;
   p=duel->turnPlayer^s;
   for (i=0;i<5;i++) {
    if (FIELD(p,i)->card.id && FIELD(p,i)->active && !(((FIELD(p,i)->flags>>1)|(FIELD(p,i)->flags>>2))&1) && Ov002_SlotHasEffect(p,i,0x1ae0)) {
     id=Ov002_GetSlotCardId(p,i);
     switch(id) { case 0x1ae0: case 0x1ae9: case 0x1aea: Ov002_TryTriggerEffect((((u32)p<<31)&0x80000000)|0x200000|(((u32)i<<16)&0x1f0000)|(u16)id,(u16)KEY(&FIELD(p,i)->card),0); break; }
    }
   }
  }
  for (side=0;side<2;side++) {
   for (index=0;index<=10;index++) {
    if (FIELD(side,index)->card.id) {
     id=Ov002_GetSlotCardId(side,index);
     if (id==0x1596 || id==0x1598) Ov002_QueueRemoveSlotEffect(side,index,0x1596,1);
     Ov002_QueueRemoveSlotEffect(side,index,0x161a,1);
     Ov002_QueueRemoveSlotEffect(side,index,0x1518,1);
     Ov002_QueueRemoveSlotEffect(side,index,0x1ae0,1);
    }
   }
  }
  events->resolution_step++; return 1;
 }
 case 103:
  if (Ov002_RecheckFieldEffects()) return 1;
  events->reactions.blocked=0; events->resolution_step++; return 1;
 default:
  events->resolving=0; return 1;
 }
}
