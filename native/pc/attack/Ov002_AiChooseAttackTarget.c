#include "choice.h"

int Ov002_AiChooseAttackTarget(int player, int slot, int mode, int flag) {
    Ov002_AiCacheBattleStats(player);
    return Ov002_AiEvaluateAttackTargets(player, slot, mode, &gOv002_AiState_AttackPrediction, flag);
}
