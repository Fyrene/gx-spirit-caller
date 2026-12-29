#include "game/ov002_duel.h"

struct node {
 u16 id; u16 info;
 u16 pad:2; u16 flag:1; u16 rest4:13;
 u16 count0:8; u16 count:8;
 u16 arr8[5]; u16 f18;
};
struct State { char pad[0x5a8]; int state; int index; int mask; };
extern struct State gOv002_Chain;

extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
struct Node0223def4;
extern int Ov002_GetTargetCopy(struct Node0223def4 *self, int idx);
extern int Card_IsSpecialSummonOnly(int a);
extern int Ov002_CountSlotEffects(int arg0, int arg1, int arg2);
extern int Ov002_FindInGrave(int player, int id);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern int Ov002_LacksPlayerEffect1A1B(int arg);
extern int Ov002_CanSpecialSummon(int a);
/* The first argument is a player number, as passed by the original caller. */
extern void Ov002_AddPlayerEffect(int self, int a, int b, int c);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartSpecialSummon(int a, Ov002CardWord *b, int c, int d, u32 e);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
int Ov002_ResolveReviveForBothPlayers(struct node *self) {
 int player = (u8)Ov002_GetTargetSlot(self, gOv002_Chain.index);
 int idx;
 Ov002CardWord *card;
 if (self->flag) return 0;
 switch (gOv002_Chain.state) {
 case 0x80:
  gOv002_Chain.index = 0;
  idx = Ov002_CanSpecialSummon(0);
  gOv002_Chain.mask = idx | (Ov002_CanSpecialSummon(1) << 1);
  Ov002_BeginEventGroup();
  return 0x7f;
 case 0x7f:
  if (gOv002_Chain.index < self->count && Ov002_CountFreeMonsterZones(player) != 0 && ((gOv002_Chain.mask >> player) & 1)) {
   idx = Ov002_FindInGrave(player, Ov002_GetTargetCopy((void *)self, gOv002_Chain.index));
   if (idx >= 0 && Ov002_CanSpecialSummonFromGrave(player, player, idx) != 0) {
    card = &gOv002_Duel.players[player & 1].grave[idx];
    switch (self->id) {
    case 0x133b:
     if (card->id == self->id) {
      if (Ov002_CountSlotEffects(player, 11, self->id) >= 10) break;
      Ov002_AddPlayerEffect(player, self->id, 1, 0);
     }
     Ov002_StartSpecialSummonAskPosition(player, card, Card_IsSpecialSummonOnly(card->id) != 0, self->id << 16);
     break;
    case 0x1365:
     if (Ov002_LacksPlayerEffect1A1B(player) != 0)
      Ov002_StartSpecialSummon(player, card, 0, 1, self->id << 16);
     break;
    case 0x1990:
     Ov002_StartSpecialSummon(player, card, 1, 1, self->id << 16);
     break;
    }
   }
  }
  return 0x7e;
 case 0x7e:
  gOv002_Chain.index++;
  return gOv002_Chain.index >= 2 ? 100 : 0x7f;
 case 100:
  Ov002_EndEventGroup();
  return 0;
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveReviveForBothPlayers)
