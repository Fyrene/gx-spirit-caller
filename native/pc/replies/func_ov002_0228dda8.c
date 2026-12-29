#include "game/ov002_duel.h"
extern int Ov002_GetStandbyLifePointCost(int id);

int Ov002_AiScoreByStandbyCost(int player, int slot) {
    return Ov002_GetStandbyLifePointCost(gOv002_Duel.players[player & 1].slots[slot].card.id);
}
