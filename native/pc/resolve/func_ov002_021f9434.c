#include "game/ov002_duel.h"

struct Node {
 u16 kind;
 u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2;
 u16 low:6; u16 index:9; u16 high:1;
};

struct State { char pad[0x5b4]; int step; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern int Ov002_CountListableCards(int self, int arg1, int arg2);
extern int Ov002_AskYesNoAboutCard(int self, int idx);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern int Ov002_SendSlotWithoutSourceId(void *arg0, int arg1, int arg2);
extern void Ov002_RequestCardPrompt(int arg0, int arg1);
int Ov002_StartOptionalLevelUp(struct Node *self, int unused1) {
    (void)unused1;
 switch (gOv002_Chain.step) {
 case 0:
  if (self->index != gOv002_Duel.players[self->owner & 1].slots[self->slot].card.index * 2 + gOv002_Duel.players[self->owner & 1].slots[self->slot].card.player) return -1;
  if (gOv002_PlayerTypes[self->owner] == 1) {
   gOv002_Duel.dialogResult = Ov002_CountListableCards(self->owner, self->kind, 0) > 0;
  } else {
   if (Ov002_CountListableCards(self->owner, self->kind, 0) == 0)
    Ov002_AskYesNoAboutCard(0x142, self->index);
   else Ov002_AskYesNoAboutCard(0xec, self->index);
  }
  ++gOv002_Chain.step;
  return 0;
 case 1:
  if (gOv002_Duel.dialogResult) {
   Ov002_QueueCardActivation(self->owner, self->slot, self->index);
   Ov002_SendSlotWithoutSourceId(self, self->owner, self->slot);
  } else {
   Ov002_RequestCardPrompt(1-self->owner, 0x10d6);
   ++gOv002_Chain.step;
   return 0;
  }
  return 1;
 case 2: return -1;
 }
 return 1;
}

#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_StartOptionalLevelUp)
