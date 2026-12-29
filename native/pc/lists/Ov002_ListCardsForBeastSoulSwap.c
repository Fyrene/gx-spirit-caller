#include "../list_owner.h"
#include "game/ov002_duel.h"

struct Slot {
    unsigned id : 13;
    unsigned lo : 1;
    unsigned mid : 8;
    unsigned hi : 8;
    unsigned rest : 2;
};

extern int Card_IsMonster(int x);
extern unsigned int Card_GetType(int id);
extern int Ov002_GetHandCardLevel(int player, int index);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForBeastSoulSwap(int player, int unused, int idx) {
    (void)unused;
    Ov002Player *base = gOv002_Duel.players;
    int side = player & 1;
    struct Slot *slots;
    slots = (struct Slot *)base[side].hand;
    int id = slots[idx].id;
    if (Card_IsMonster(id) == 0) return;
    if (Card_GetType(id) != 11) return;
    if (Ov002_GetHandCardLevel(player, slots[idx].hi * 2 + slots[idx].lo) != pc_list_owner()->target_slots[2]) return;
    if (Ov002_CanSpecialSummonCard(player, id) == 0) return;
    Ov002_AddToCardList(player, 11, idx);
}
