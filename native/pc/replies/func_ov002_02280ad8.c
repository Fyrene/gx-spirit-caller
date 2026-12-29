#include "game/ov002_duel.h"
#include "attack/stats.h"

int Ov002_AiGetHighestPositionStat(int player) {
    Ov002Slot *slots = gOv002_Duel.players[player & 1].slots;
    int max = 0;
    for (int i = 0; i < 5; ++i) {
        if (slots[i].card.id) {
            Ov002CardStats stats;
            Ov002_AiGetMonsterStats(player, i, &stats);
            if (slots[i].value != 0) {
                int value = stats.defense;
                if (max <= value)
                    max = value;
            } else {
                int value = stats.attack;
                if (max <= value)
                    max = value;
            }
        }
    }
    return max;
}
