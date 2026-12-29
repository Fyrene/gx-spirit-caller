#include "target.h"
#include "attack/choice.h"

extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_CountListableCards(int, int, int);
extern int Ov002_GetSlotAttack(int, int);
extern int Ov002_GetHandCardLevel(int, int);

/* Both EUR routines return directly after CountListableCards. Its
 * return register is the score used by the selection loop. */
int Ov002_AiCountMachineDuplicationChoices(int player, int slot) {
    return Ov002_CountListableCards(player, 0x157a, Ov002_GetSlotCardId(player, slot));
}
int Ov002_AiCountInfernoRecklessSummonChoices(int player, int slot) {
    return Ov002_CountListableCards(player, 0x198e, Ov002_GetSlotCardId(player, slot));
}

int Ov002_AiScoreByHandLevel(int player, int index) {
    const Ov002CardWord *card = &gOv002_Duel.players[player & 1].hand[index];
    return Ov002_GetHandCardLevel(player, card->index * 2 + card->player);
}

int Ov002_AiScorePatricianTarget(int player, int index) {
    const Ov002Slot *slot = &gOv002_Duel.players[player & 1].slots[index];
    Ov002CardStats stats;
    int base = Ov002_GetSlotAttack(gOv002_Battle.player, gOv002_Battle.slot);
    Ov002_AiGetMonsterStats(player, index, &stats);
    if (slot->value) {
        int n = stats.defense + 1 - base;
        int extra = slot->card.id != 0x139c;
        if (n > 0)
            n = 0;
        return extra + (n + 1);
    }
    return (stats.attack - base) * 2;
}
