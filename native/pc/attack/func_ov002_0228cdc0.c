#include "stats.h"
extern unsigned int Ov002_Random(unsigned int x);
extern int Ov002_CanAttack(int a0, int a1, int a2);
extern int Ov002_AiIsPriorityCard(int id, int flag);
extern int Ov002_AiPickMaskedMonsterByStats(int player, unsigned int mask, int attack, int defense);
extern int Ov002_AiPickBackRowTarget(int player, unsigned int mask);
#include "game/ov002_duel.h"
int Ov002_AiPickPriorityOrStrongSlot(int player, unsigned int mask, int flag) {
    int list[11];
    Ov002CardStats info;
    int i, shift, temp, slot;
    int count = 0;
    const Ov002Slot *entry;
    unsigned int valid;

    i = 0;

    for (; i <= 10; i++) {
        if (mask & (1u << (i + (player << 4)))) {
            list[count] = i;
            count++;
        }
    }
    for (shift = count - 1; shift > 0; shift--) {
        int random = Ov002_Random(shift + 1);
        temp = list[shift];
        list[shift] = list[random];
        list[random] = temp;
    }
    for (i = 0; i < count; i++) {
        slot = list[i];
        entry = &gOv002_Duel.players[player & 1].slots[slot];
        if ((entry->flags >> 8) & 1) {
            if (Ov002_AiIsPriorityCard(entry->card.id, flag))
                return slot;
        }
    }
    if (gOv002_Duel.phase == 3 && gOv002_Duel.turnPlayer == player) {
        valid = 0;

        for (i = 0; i <= 10; i++) {
            if (mask & (1u << (i + (player << 4)))) {
                if (Ov002_CanAttack(player, i, 1))
                    valid |= 1u << (i + (player << 4));
            }
        }
        slot = Ov002_AiPickMaskedMonsterByStats(player, valid, 1, 0);
        if (slot >= 0) {
            Ov002_AiGetMonsterStats(player, slot, &info);
            if (info.attack >= gOv002_Duel.players[(1 - player) & 1].lifePoints)
                return slot;
        }
    }
    slot = Ov002_AiPickMaskedMonsterByStats(player, mask, 1, 1);
    if (slot >= 0)
        return slot;
    return Ov002_AiPickBackRowTarget(player, mask);
}
