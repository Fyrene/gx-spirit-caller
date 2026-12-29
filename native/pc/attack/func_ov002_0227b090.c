#include "stats.h"

void Ov002_AiGetMonsterStats(int player, int slot, Ov002CardStats *out) {
    if (gOv002_AiState.player == player)
        Ov002_ComputeFaceUpCardStats(player, slot, out);
    else
        Ov002_AiEstimateCardStats(player, slot, out);
}
