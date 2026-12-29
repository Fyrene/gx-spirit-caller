#include "game/ov002_duel.h"

struct Node {
 u16 f0;
 u16 player:1; u16 slot:5; u16 kind:6; u16 rest2:4;
 u16 rest4:6; u16 value:9; u16 top4:1;
};

extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int Ov002_CanChangeControl(int player,int slot,int id);
extern void Ov002_RequestChangeControl(int unused0,int unused1);
extern int Ov002_ResolveRemoveGraveTargets(struct Node *);
int Ov002_ResolveGiveControlOrRemoveGraveCards(struct Node *self) {
 if (self->kind==6) {
  int player=self->player;
  int slot=self->slot;
  int value=self->value;
  Ov002CardWord *key = &gOv002_Duel.players[player&1].slots[slot].card;
  if (value != key->index*2+key->player) return 0;
  Ov002_QueueAddSlotEffect(player,slot,self->f0,5,(u16)(1-player));
  if (Ov002_CanChangeControl(self->player,self->slot,self->f0)) {
   Ov002_RequestChangeControl(self->player,self->slot);
  }
 } else {
  return Ov002_ResolveRemoveGraveTargets(self);
 }
 return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveGiveControlOrRemoveGraveCards)
