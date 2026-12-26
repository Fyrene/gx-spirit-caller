#include "game/ov002_duel.h"

#include "game/ov002_battle.h"
#include <stddef.h>

_Static_assert(offsetof(Ov002Battle,damage)==offsetof(Ov002Battle,sides)+
               sizeof(gOv002_Battle.sides), "EUR damage follows both participants");

extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
void func_ov002_021ab874(Ov002BattleCard *a, Ov002BattleCard *b, int c) {
 int which = gOv002_Battle.damage[0].amount != 0;
 int done = 0;
 int i;
 gOv002_Battle.damage[which].amount = c;
 gOv002_Battle.damage[which].source = a->player;
 gOv002_Battle.damage[which].slot = a->slot;
 if (b == 0) {
  gOv002_Battle.damage[which].target = 1 - a->player;
  gOv002_Battle.damage[which].targetSlot = 5;
 } else {
  gOv002_Battle.damage[which].target = b->player;
  gOv002_Battle.damage[which].targetSlot = b->slot;
 }
 for (i=0; i<2; i++) {
  if (!done && gOv002_Battle.damage[which].target == gOv002_Battle.sides[i].player) {
   switch (gOv002_Battle.sides[i].id) {
   case 0x14a4:
   case 0x1639:
   if (!((data_ov002_022cf16c.players[gOv002_Battle.sides[i].player & 1].slots[gOv002_Battle.sides[i].slot].flags >> 6)&1)) {
   done=1;
   if (a->player != gOv002_Battle.sides[i].player) gOv002_Battle.damage[which].targetSlot=a->slot;
   else gOv002_Battle.damage[which].targetSlot=5;
   gOv002_Battle.damage[which].target ^= 1;
   }
   break;
   }
  }
 }
 if (done) return;
 if (!Ov002_SlotHasEffect(gOv002_Battle.damage[which].target,11,0x1930)) return;
 /* The EUR read at sides + 2 * 0x38 is the first damage word. */
 if ((u32)a->player != gOv002_Battle.damage[0].amount) gOv002_Battle.damage[which].targetSlot=a->slot;
 else gOv002_Battle.damage[which].targetSlot=5;
 gOv002_Battle.damage[which].target ^= 1;
}
