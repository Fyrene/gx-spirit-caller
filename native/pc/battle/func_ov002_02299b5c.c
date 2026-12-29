#include "ai.h"
#include "game/ov002_duel.h"

extern int gOv002_AiState[];

extern int Ov002_CanStillEnterBattlePhase(int x);
extern int Ov002_CanFinishAttacking(int x);
extern void Ov002_RecordEvent(int a, unsigned int b);
extern int Ov002_RunBattleStep(int a);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
int Ov002_AiRunBattlePhase(void)
{
    int a = gOv002_Duel.turnPlayer;
    switch (gOv002_AiState[2]) {
    case 0:
        if (!Ov002_CanStillEnterBattlePhase(a)) return 1;
        if (Ov002_CanFinishAttacking(a)) {
            if (!Ov002_AiChooseAttacker(a, 0)) return 1;
        }
        if (Ov002_AiTryBattleCards(a, 1)) return 0;
        gOv002_Duel.battleStep = 0;
        gOv002_Duel.battleStepState = 0;
        gOv002_AiState[2]++;
        break;
    case 1:
        Ov002_RecordEvent(3, 0);
        gOv002_AiState[2]++;
        break;
    case 2:
        if (Ov002_RunBattleStep(a)) {
            if (gOv002_Duel.endAfterBattle) return 1;
            gOv002_AiState[2]++;
        }
        break;
    case 3:
        Ov002_QueueCommand((a ? 0x8000 : 0) | 0x10, 0, 0, 0);
        return 1;
    }
    return 0;
}
