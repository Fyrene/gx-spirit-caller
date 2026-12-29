/* Native version of 021e3dac. The effect records remain 24 bytes.
 * Current and previous entries are full pointers throughout dispatch. */
#include "chain.h"
#include "list_owner.h"
#include <stdio.h>
#include <stdlib.h>

struct Word { unsigned id:13; unsigned flag:1; unsigned pad:8; unsigned value:8; unsigned rest:2; };
struct Entry { struct Word info; u32 pad; u16 active; u16 x; u32 y; u32 flags; };
struct Events { int side[2]; char pad[20]; int slot[2]; char rest[160]; struct Entry cards[2]; };
extern struct Events gOv002_Battle;
typedef struct { unsigned int id:13; unsigned int rest:19; } Obj;
extern Obj gOv002_SavedBattleSlots, gOv002_SavedTargetSlot;
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int x);
extern int Card_TracksSpellActivation(int x);
extern int Ov002_DecideDuelWinner(void);
extern void Ov002_SendLinkMessage(int a,int b,void *c,int n);
extern int Ov002_SlotHasEffect(int a,int b,int c);
extern int Ov002_GetSlotCardId(int a,int b);
extern int Ov002_GetBattleCardIdBeforeAliases(Obj *p);
extern void Ov002_QueueCommand(u16 a,u16 b,u16 c,u16 d);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueCardActivation(int a,int b,int c);
extern void Ov002_QueuePackedEffect(int mode,u32 packed,int index,u32 value);
extern int Ov002_ShouldShowChainActivation(PcTrigger *p);
extern int Ov002_CanReplyToChainLink(PcTrigger *p);
extern int Ov002_CheckPackedEffectActivation(u32 packed,u16 value,int extra);
extern void Ov002_SendLinkEvents(int flag);
extern int Ov002_RecheckBattlePositions(void);
extern int Ov002_RecheckFieldEffects(void);
extern int Ov002_HasStartEffectHandler(PcTrigger *p);
extern int Ov002_HasChooseEffectHandler(PcTrigger *p);
static int remote(const PcChain *chain, const PcTrigger *p)
{
    return gOv002_Duel.linked && chain->local_player != (p->side ^ p->flag14);
}

static int offer(PcChain *chain, PcTrigger *p, int side)
{
    if (!chain->offer) {
        fputs("Unbound chain response 021e3968\n", stderr);
        abort();
    }
    return chain->offer(p,side);
}

int pc_build_chain(LegacyEvents *events, PcChain *chain) {
 PcTrigger *cards = events->entries + 32;
 if (!events->secondary_count || events->secondary_count>16 || events->depth<0 ||
     (unsigned)events->depth > events->secondary_count) {
    fputs("Invalid effect chain bounds\n",stderr);
    abort();
 }
 int current=events->depth;
 PcTrigger *p=&cards[current];
 PcTrigger *prev=current>0?p-1:0;
 int count=events->secondary_count;
 PcTrigger *last=&cards[count-1];
 int side,slot,id,yes,result,i;
 switch(events->chain_step) {
 case 0:
  if(Ov002_DecideDuelWinner()) return 1;
  if(Ov002_RecheckBattlePositions()) return 1;
  events->reactions.blocked=1; events->depth=0; events->pending=0;
  Ov002_SendLinkEvents(0); events->chain_step++; return 1;
 case 1:
  if(Ov002_ShouldShowChainActivation(p)) {
   if(chain->highlight(p)) {
    if(p->slot!=16) Ov002_QueueCommand((u16)((p->side?0x8000:0)|0x28),p->slot,p->index,0);
   } else Ov002_QueueCardActivation(p->side,p->slot,p->index);
  }
  if(p->mode==0) {
   for(side=0;side<2;side++) {
    for(slot=0;slot<=10;slot++) {
     if(!gOv002_Duel.players[side&1].slots[slot].active) continue;
     id=Ov002_GetSlotCardId(side,slot); yes=0;
     if(Card_IsMonster(id)) { if(slot<5) { /* monster slot */ } else continue; }
     else if(slot<=4) continue;
     if(Card_GetType(p->id)==0x16) {
      if(Card_TracksSpellActivation(id)) yes=1;
      switch(id) {
      case 0x1520: result=Card_GetIcon(p->id); if(result==0 || result==5) yes=1; break;
      case 0x15fe: case 0x171d: yes=1; break;
      case 0x16bb: yes=p->id==0x12ec; break;
      case 0x1964: case 0x1982: yes=Card_GetIcon(p->id)==0; break;
      }
     } else if(Card_GetType(p->id)==0x17) {
      switch(id) {
      case 0x184f: yes=1; break;
      case 0x1a22: case 0x1a26: case 0x1a37: yes=Card_GetIcon(p->id)==1; break;
      }
     }
     if(yes) Ov002_QueueAddSlotEffect(side,slot,0x161a,2,p->index);
    }
   }
  }
  *chain->flags &= ~0x800; *chain->flags &= ~0x2000; events->first_result=0; events->second_result=0; events->chain_step++; return 1;
 case 2:
  chain->owner=p; pc_swap_list_owner(p);
  if(p->disabled || !Ov002_HasStartEffectHandler(p)) { p->disabled=1; events->chain_step+=2; return 1; }
  if(remote(chain,p)) Ov002_SendLinkMessage(0x1c,events->depth,p,24);
  events->chain_step++; events->callback_step=0;
 /* fall through */
 case 3:
  if(!remote(chain,p)) {
   result=chain->dispatch(p,prev,0);
   if(result) { p->disabled=(u16)(result>0); *chain->flags |= 0x2000; }
  }
  if(*chain->flags & 0x2000) { if(p->disabled) events->chain_step++; else events->chain_step=6; }
  return 1;
 case 4:
  chain->owner=p; pc_swap_list_owner(p);
  if(p->blocked || !Ov002_HasChooseEffectHandler(p)) { p->blocked=1; events->chain_step+=2; return 1; }
  if(remote(chain,p)) Ov002_SendLinkMessage(0x1a,events->depth,p,24);
  events->chain_step++; events->callback_step=0;
 /* fall through */
 case 5:
  if(!remote(chain,p)) {
   result=chain->dispatch(p,prev,1);
   if(result) { p->blocked=(u16)(result>0); *chain->flags |= 0x800; }
  }
  if(*chain->flags & 0x800) { if(p->blocked) events->chain_step++; else events->chain_step=6; }
  return 1;
 case 6:
  if(p->disabled && p->blocked) {
   if(gOv002_Duel.linked) Ov002_SendLinkMessage(0x12,events->depth,p,24);
   events->depth++;
   if(events->depth>=2) {
    int side,slot,id;
    for(side=0;side<2;side++) {
     for(slot=0;slot<5;slot++) {
      if(!gOv002_Duel.players[side&1].slots[slot].card.id || !gOv002_Duel.players[side&1].slots[slot].active) continue;
      if(((gOv002_Duel.players[side&1].slots[slot].flags>>1)|(gOv002_Duel.players[side&1].slots[slot].flags>>2))&1) continue;
      id=Ov002_GetSlotCardId(side,slot);
      switch(id) { case 0x1ae0: {
       if(Card_IsMonster(p->id) || p->mode || Ov002_SlotHasEffect(side,slot,0x1ae0)) continue;
       Ov002_QueueAddSlotEffect(side,slot,0x1ae0,3,0);
      break; } case 0x1aec: case 0x1aed: {
       if(side==gOv002_Duel.turnPlayer && gOv002_Duel.phase==2 && !Ov002_SlotHasEffect(side,slot,id)) Ov002_QueueAddSlotEffect(side,slot,(u16)id,2,0);
      } }
     }
    }
   }
  } else {
   if(p->slot<=10) {
    side=p->side;
    if((gOv002_Duel.players[side&1].slots[p->slot].flags>>1)&1) Ov002_QueueCommand((u16)((side?0x8000:0)|0x39),p->slot,0,0);
   }
   if(--events->secondary_count==0) {
    if(events->reactions.count) { events->reactions.running=1; events->reactions.result=0; }
    events->chain_active=0; events->resolving=0; events->reactions.blocked=0; return 1;
   }
   for(i=events->depth;i<(int)events->secondary_count;i++) cards[i]=cards[i+1];
  }
  if(events->depth<(int)events->secondary_count) { events->chain_step=1; return 1; }
  events->chain_step++;
 /* fall through */
 case 7:
  if(Ov002_RecheckFieldEffects()) return 1;
  if(Ov002_DecideDuelWinner()) return 1;
  if(events->secondary_count<2) { events->chain_step=11; return 1; }
  events->chain_step++; return 1;
 case 8:
  while(events->pending<count) {
   PcTrigger *bits=&cards[events->pending];
   int pos=bits->slot;
   Ov002_QueueCommand((u16)((bits->side?0x8000:0)|0x12),(u16)pos,(u16)(events->pending+1),0);
   events->pending++;
   count=events->secondary_count;
  }
  events->chain_step+=3; return 1;
 case 11:
  if(count>=16 || !Ov002_CanReplyToChainLink(last)) break;
  if(Card_IsMonster(last->id)) {
   int side,slot,n;
   u32 packed;
   int value;
   n=0;
   for(i=0;i<2;i++) {
    side=gOv002_Duel.turnPlayer^i;
    for(slot=0;slot<5;slot++) {
     if(Ov002_GetSlotCardId(side,slot)!=0x1771 || !gOv002_Duel.players[side&1].slots[slot].active || (((gOv002_Duel.players[side&1].slots[slot].flags>>1)|(gOv002_Duel.players[side&1].slots[slot].flags>>2))&1)) continue;
     packed=(((u32)side<<31)&0x80000000)|0x200000|(((u32)slot<<16)&0x1f0000)|0x1771;
     value=gOv002_Duel.players[side&1].slots[slot].card.index*2+gOv002_Duel.players[side&1].slots[slot].card.player;
     if(Ov002_CheckPackedEffectActivation(packed,(u16)value,n)) { Ov002_QueuePackedEffect(1,packed,(u16)value,n); n++; }
    }
    if(side==gOv002_Battle.side[0] && Ov002_GetBattleCardIdBeforeAliases(&gOv002_SavedBattleSlots)==0x1771) {
     packed=(((u32)side<<31)&0x80000000)|0x200000|(((u32)gOv002_Battle.slot[0]<<16)&0x1f0000)|0x1771;
     value=gOv002_Battle.cards[0].info.value*2+gOv002_Battle.cards[0].info.flag;
     if(Ov002_CheckPackedEffectActivation(packed,(u16)value,n)) { Ov002_QueuePackedEffect(1,packed,(u16)value,n); n++; }
    }
    if(side==gOv002_Battle.side[1] && Ov002_GetBattleCardIdBeforeAliases(&gOv002_SavedTargetSlot)==0x1771) {
     packed=(((u32)side<<31)&0x80000000)|0x200000|(((u32)gOv002_Battle.slot[1]<<16)&0x1f0000)|0x1771;
     value=gOv002_Battle.cards[1].info.value*2+gOv002_Battle.cards[1].info.flag;
     if(Ov002_CheckPackedEffectActivation(packed,(u16)value,n)) { Ov002_QueuePackedEffect(1,packed,(u16)value,n); n++; }
    }
   }
   if(n) { events->chain_step=1; return 1; }
  }
  events->reactions.reserved=0; events->reactions.result=0; events->chain_step++;
 /* fall through */
 case 12:
  if(offer(chain,last,1-last->side)) {
   if(events->reactions.result) events->chain_step=1; else events->chain_step++;
  }
  return 1;
 case 13:
  events->reactions.reserved=0; events->reactions.result=0; events->chain_step++;
 /* fall through */
 case 14:
  if(offer(chain,last,last->side)) { if(events->reactions.result) events->chain_step=1; else events->chain_step++; }
  return 1;
 }
 events->chain_active=0; events->resolving=1; events->resolution_step=0; events->pending=events->secondary_count; events->reactions.blocked=0; events->reactions.count=0; events->reactions.running=0; return 1;
}
