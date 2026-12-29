#include "request/request.h"

struct Self { u16 id; u16 player:1; u16 row:5; u16 rest:10; u16 pad4:6; u16 value:9; u16 pad5:1; u16 pad6; u16 slots[2]; u16 key; u16 saved; };
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;
struct State { char pad[0x5a8]; int step; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern int Ov002_CanActivateEffect(void *p, void *q);
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AskForCardPosition(int p, unsigned int b, unsigned int c);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern void Ov002_StartSpecialSummon(int a, Ov002CardWord *b, int c, int d, u32 e);
extern int Ov002_GetSlotAttack(int a, int b);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int Ov002_ResolveCommonSoul(struct Self *self, void *arg) {
 int packed = Ov002_GetTargetSlot((struct node *)self, 0);
 int player = packed & 0xff;
 int row = ((int)(u16)packed >> 8) & 0xff;
 switch (gOv002_Chain.step) {
 case 0x80:
  if (Ov002_IsTargetStillThere((struct Node *)self,0,0) != 0 && Ov002_EffectStillFitsSlot(self,player,row) != 0 && Ov002_CanActivateEffect(self,arg) != 0) {
   Ov002_ShowPrompt(self->player,0x11e);
   return 0x7f;
  }
  return 0;
 case 0x7f:
  if (gOv002_PlayerTypes[self->player] == 1) Ov002_AiPickTarget(self->player,self->id,Ov002_GetOwnListableHandAction);
  else Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnListableHandAction));
  return 0x7e;
 case 0x7e:
  if (Ov002_IsTargetPicked() != 0) {
   Ov002CardWord *entry = gOv002_Duel.players[gOv002_Duel.selectedPlayer & 1].hand;
   self->key = entry[gOv002_Duel.selectedIndex].index * 2 + entry[gOv002_Duel.selectedIndex].player;
   if (gOv002_PlayerTypes[self->player] == 1) gOv002_Duel.dialogResult = 0;
   else Ov002_AskForCardPosition(0xf7,self->key,1);
   return 0x7d;
  }
  return 0x80;
 case 0x7d: {
  int flags;
  self->saved = Ov002_FindFreeMonsterZone(player);
  flags = 0;
  if (player != self->player) flags = 0x10;
  Ov002_StartSpecialSummon(player,Ov002_GetCardWordByCopy(self->key),1,gOv002_Duel.dialogResult,(u16)flags | ((u32)self->id << 16));
  return 0x7c;
 }
 case 0x7c: {
  int amount = Ov002_GetSlotAttack(player,self->saved);
  if (amount > 0xffff) amount = 0xffff;
  Ov002_QueueAddSlotEffect(player,row,(u16)((u8)self->player | ((u8)self->row << 8)),0x17,(u16)amount);
  Ov002_QueueAddSlotEffect(player,self->saved,(u16)((u8)self->player | ((u8)self->row << 8)),7,0);
  Ov002_QueueAddSlotEffect(player,self->saved,self->id,3,self->value);
  return 0;
 }
 }
 return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveCommonSoul, 0)
