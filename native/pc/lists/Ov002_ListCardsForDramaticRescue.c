#include "game/ov002_duel.h"

struct State { char pad[0x494]; int index; unsigned short entries[128]; };

extern struct State gOv002_Chain;
extern unsigned short gOv002_ExtraTargets[];
extern int Card_IsMonster(int x);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForDramaticRescue(int player, int unused, int idx) {
    (void)unused;
 int id = gOv002_Duel.players[player & 1].hand[idx].id;
 int i, count, start; unsigned value;
 if (Card_IsMonster(id) == 0) return;
 if (Ov002_CanSpecialSummonCard(player, id) == 0) return;
 start = gOv002_Chain.index;
 count = gOv002_ExtraTargets[start & 127];
 i = 0;
 if (count > 0) {
  value = gOv002_Duel.players[player & 1].hand[idx].index * 2 + gOv002_Duel.players[player & 1].hand[idx].player;
  do {
   i++;
   { unsigned short entry = gOv002_Chain.entries[(start + i) & 127];
   if (entry == value) return; }
  } while (i < count);
 }
 Ov002_AddToCardList(player, 11, idx);
}
