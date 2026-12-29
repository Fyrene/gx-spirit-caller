#include "game/ov002_duel.h"

struct Self { u16 id, f2; u16 pad4:2, blocked:1, rest4:13; u16 f6; u16 counts[2], masks[2]; };
struct Ctrl { char pad[0x5a8]; int state, turn, flags; };
extern struct Ctrl gOv002_Chain;

extern char gOv002_HandCounts[];

extern int Card_IsMonster(int x);
extern int Card_IsFusion(int unused0);
extern int Card_IsToken(int unused0);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_LacksPlayerEffect1A1B(int arg);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueShuffleMonsterSlots(unsigned player, unsigned mask);
extern int Ov002_ReturnSlotsToHand(void *a, int b);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void Ov002_RequestChooseHandCard(int arg0, int arg1);
extern void Ov002_RequestCardPrompt(int arg0, int arg1);
extern void Ov002_RequestCardPromptWithValue(int arg0, int arg1, int arg2);
extern void Ov002_StartSpecialSummon(int a, Ov002CardWord *b, int c, int d, u32 e);
int Ov002_ResolveMajorRiot(struct Self *self) {
 int player = gOv002_Duel.turnPlayer ^ gOv002_Chain.turn;
 int i, mask, id, offset;
 unsigned j;
 Ov002Slot *slot;
 Ov002Player *row;
 switch(gOv002_Chain.state) {
 case 0x80:
  if(self->blocked) return 0;
  self->counts[1]=0; self->counts[0]=0; self->masks[1]=0; self->masks[0]=0;
  mask=Ov002_ReturnSlotsToHand(self,0x1f001f);
  for(i=0,offset=0;i<2;i++,offset+=16) {
   slot=gOv002_Duel.players[i&1].slots;
   for(j=0;j<5;j++,slot++) {
    if(mask & (1<<(j+offset))) {
     id=slot->card.id;
     if(Card_IsMonster(id)!=0 && Card_IsToken(id)==0 && Card_IsFusion(id)==0) self->counts[slot->card.player]++;
    }
   }
  }
  return 0x7f;
 case 0x7f:
  gOv002_Chain.turn=0;
  gOv002_Chain.flags=Ov002_CanSpecialSummon(0)|Ov002_LacksPlayerEffect1A1B(0);
  gOv002_Chain.flags|=(Ov002_CanSpecialSummon(1)|Ov002_LacksPlayerEffect1A1B(1))<<1;
  Ov002_BeginEventGroup(); return 0x7e;
 case 0x7e:
  if(self->counts[player]!=0 && Ov002_CountFreeMonsterZones(player)!=0 && ((gOv002_Chain.flags>>player)&1)) {
   j=0; if(j<*(u32 *)(gOv002_HandCounts+(player&1)*0x868)) { row=&gOv002_Duel.players[player&1]; do {
    if(Ov002_ListCards(player,self->id,j)) return 0x7d;
   } while(++j<row->handCount); }
   Ov002_QueueSetHandOpen(player,1); return 0x79;
  }
  return 0x78;
 case 0x7d:
  Ov002_RequestCardPrompt(player,self->id); return 0x7c;
 case 0x7c:
  j=0; if(j<*(u32 *)(gOv002_HandCounts+(player&1)*0x868)) { row=&gOv002_Duel.players[player&1]; do {
   if(Ov002_ListCards(player,self->id,j)) {
    Ov002_RequestChooseHandCard(player,self->id); return 0x7b;
   }
  } while(++j<row->handCount); }
  Ov002_QueueSetHandOpen(player,1); return 0x79;
 case 0x7b:
  Ov002_StartSpecialSummon(player, &gOv002_Duel.players[player&1].hand[gOv002_Duel.replyValues[0]],0,1,0);
  self->counts[player+2] |= 1<<Ov002_FindFreeMonsterZone(player);
  self->counts[player]--;
  return self->counts[player]!=0 ? 0x7c:0x78;
 case 0x79:
  Ov002_RequestCardPromptWithValue(1-player,self->id,1); return 0x78;
 case 0x78:
  Ov002_QueueSetHandOpen(player,0);
  gOv002_Chain.turn++;
  return gOv002_Chain.turn<2 ? 0x7e:0x77;
 case 0x77:
  for(i=0;i<2;i++) { player=gOv002_Duel.turnPlayer^i; Ov002_QueueShuffleMonsterSlots(player,self->masks[player]); }
  Ov002_EndEventGroup(); return 0;
 default: return 0;
 }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveMajorRiot)
