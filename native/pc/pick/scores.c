#include "target.h"
#include "attack/choice.h"

extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_CountListableCards(int, int, int);
extern int Ov002_GetSlotAttack(int, int);
extern int func_ov002_021c38c4(int, int);

/* Both EUR routines return directly after CountListableCards. Its
 * return register is the score used by the selection loop. */
int func_ov002_0228dd84(int player, int slot) {
    return Ov002_CountListableCards(player, 0x157a, Ov002_GetSlotCardId(player, slot));
}
int func_ov002_0228de34(int player, int slot) {
    return Ov002_CountListableCards(player, 0x198e, Ov002_GetSlotCardId(player, slot));
}

int func_ov002_0228deac(int player, int index) {
    const Ov002CardWord *card = &data_ov002_022cf16c.players[player & 1].hand[index];
    return func_ov002_021c38c4(player, card->index * 2 + card->player);
}

int func_ov002_0228dabc(int player, int index) {
    const Ov002Slot *slot = &data_ov002_022cf16c.players[player & 1].slots[index];
    Ov002CardStats stats;
    int base = Ov002_GetSlotAttack(gOv002_Battle.player, gOv002_Battle.slot);
    func_ov002_0227b090(player, index, &stats);
    if (slot->value) {
        int n = stats.defense + 1 - base;
        int extra = slot->card.id != 0x139c;
        if (n > 0)
            n = 0;
        return extra + (n + 1);
    }
    return (stats.attack - base) * 2;
}
