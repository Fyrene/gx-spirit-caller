#include "stats.h"
#include "game/ov002_duel.h"

void Ov002_AiCacheBattleStats(int player) {
    gOv002_AiState.player = player;
    for (int side = 0; side < 2; side++)
        for (int slot = 0; slot < 5; slot++)
            if (gOv002_Duel.players[side].slots[slot].card.id)
                Ov002_AiGetMonsterStats(side, slot, &gOv002_AiState_BattleStats.cards[side][slot]);
}
