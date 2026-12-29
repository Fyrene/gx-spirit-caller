#include "ai.h"
#include "../attack/choice.h"

int Ov002_AiChooseAttacker(int self, int arg1) {
    Ov002_AiCacheBattleStats(self);
    return Ov002_AiSelectAttack(self, arg1);
}
