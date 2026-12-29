typedef unsigned short u16;
struct Event {
 u16 id;
 u16 player:1; u16 idx:5; u16 rest:10;
 u16 pad:2; u16 active:1; u16 pad2:3; u16 value:9; u16 pad3:1;
};
struct Word { unsigned int id:13; unsigned int half:1; unsigned int pad:8; unsigned int level:8; unsigned int pad2:2; };
extern char gOv002_Duel[];
extern void Ov002_DisableSlotCopyAndShowNegation(int player, int idx, int value);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int Ov002_ResolveNegateAndMarkSpellOrTrap(void *self, struct Event *event) {
 (void)self;
 event->active = 1;
 Ov002_DisableSlotCopyAndShowNegation(event->player, event->idx, event->value);
 if (event->idx >= 5 && event->idx <= 10) {
  int player = event->player;
  int idx = event->idx;
  char *row = gOv002_Duel + (player & 1) * 0x868;
  struct Word *w = (struct Word *)(row + 0x30 + idx * 0x14);
  if (w->half + (w->level << 1) == event->value) {
   Ov002_QueueAddSlotEffect(player, idx, 0x17c2, 3, 0);
  }
 }
 return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveNegateAndMarkSpellOrTrap, 1)
