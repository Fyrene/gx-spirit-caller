#include "card_stats.h"
#include "game/ov002_duel.h"

int Ov002_AiGetBestMonsterStat(int a, int player, int skip, int attack, int defense) {
    int i;
    int max;
    const Ov002Slot *cursor;
    _Alignas(16) Ov002CardStats buf;
    cursor = gOv002_Duel.players[player & 1].slots;
    max = -1;
    for (i = 0; i < 5; i++, ++cursor) {
        if (i != skip && cursor->card.id != 0) {
            int v = 0;
            if (a == player)
                Ov002_ComputeFaceUpCardStats(player, i, &buf);
            else
                Ov002_AiEstimateCardStats(player, i, &buf);
            if (attack != 0) {
                v = buf.attack;
                if (v < 0) v = 0;
            }
            if (defense != 0) {
                if (v <= buf.defense) v = buf.defense;
            }
            if (v > max) max = v;
        }
    }
    return max;
}
