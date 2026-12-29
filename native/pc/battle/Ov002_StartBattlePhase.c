#include "game/ov002_duel.h"

extern int Ov002_IsBattlePhaseSkipped(int player);
extern void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern int Ov002_GetCurrentTurnEffectValue(int arg0, int arg1, int arg2);
extern void Ov002_QueueUpdateEffectNodeToClear(int arg0, int arg1, int unused2, int unused3);
extern int Ov002_TryTriggerEffect(int arg0, int arg1, int arg2);

int Ov002_StartBattlePhase(int player) {
    int result;
    switch (gOv002_Duel.battleStepState) {
    case 0:
        if (Ov002_IsBattlePhaseSkipped(player)) {
            Ov002_QueueRemoveSlotEffect(player, 0xb, 0x16a1, 1);
            Ov002_ShowPrompt(player, 0x136);
            gOv002_Duel.battleStep = 13;
            gOv002_Duel.battleStepState = 0;
            gOv002_Duel.endAfterBattle = 1;
            return 0;
        }
        Ov002_QueueCommand((u16)((player ? 0x8000 : 0) | 0x18), 1, 0, 0);
        Ov002_QueueCommand((u16)((player ? 0x8000 : 0) | 0xf), 0, 0, 0);
        gOv002_Duel.battleStepState++;
        /* fall through */
    case 1:
        result = Ov002_GetCurrentTurnEffectValue(player, 0xb, 0x1a7a);
        if (result >= 0) {
            Ov002_QueueUpdateEffectNodeToClear(player, 0xb, 0x1a7a, result);
            Ov002_TryTriggerEffect((((unsigned)player << 31) & 0x80000000) | 0x0a501a7a, 0, result);
            return 0;
        }
        break;
    }
    return 1;
}
