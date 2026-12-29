#include "game/ov002_duel.h"

struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 pad2:2; };

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanAttack(int a0, int a1, int a2);
extern int Ov002_CanAttackMonster(int a, int b, int c, int d, int e);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);
extern int Ov002_IsBattlePhaseAllowed(int player);
extern int Ov002_RunBattleStep(int a);
extern int Ov002_FindLastTurnAttacker(int arg0);
extern int Ov002_FindLastTurnDefender(int self);
extern void Ov002_StartSpecialSummon(int a, struct Record *b, int c, int d, u32 e);

int Ov002_RunLastTurn(void) {
    int player = gOv002_Duel.turnPlayer;
    int a, b, other;
    switch (gOv002_Duel.lastTurnState) {
    case 0:
        gOv002_Duel.savedPhase = gOv002_Duel.phase;
        gOv002_Duel.lastTurnState++;
        return 0;
    case 1:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CanSpecialSummon(player) && Ov002_CountListableCards(player, 0x151e, 0)) {
            Ov002_ShowPrompt(player, 0x11d);
            gOv002_Duel.lastTurnState++;
        } else {
            gOv002_Duel.lastTurnState = 8;
        }
        return 0;
    case 2:
        Ov002_OpenCardList(player, 6, 0x151e, 0);
        gOv002_Duel.lastTurnState++;
        return 0;
    case 3:
        Ov002_StartSpecialSummon(player, (struct Record *)Ov002_GetChosenListCard(), 1, 0, 0x151e0000);
        gOv002_Duel.lastTurnState++;
        return 0;
    case 4:
        if (Ov002_IsBattlePhaseAllowed(player)) {
            a = Ov002_FindLastTurnAttacker(player);
            other = 1 - player;
            b = Ov002_FindLastTurnDefender(other);
            if (a >= 0 && b >= 0 && Ov002_CanAttack(player, a, 1) && Ov002_CanAttackMonster(player, a, other, b, 1)) {
                gOv002_Duel.lastTurnState++;
                return 0;
            }
        }
        return 1;
    case 5:
        if (gOv002_Duel.savedPhase == 3) {
            gOv002_Duel.battleStep = 1;
            gOv002_Duel.battleStepState = 0;
        } else {
            gOv002_Duel.battleStep = 0;
            gOv002_Duel.battleStepState = 0;
        }
        gOv002_Duel.lastTurnState++;
        return 0;
    case 6:
        if (Ov002_RunBattleStep(player)) gOv002_Duel.lastTurnState++;
        return 0;
    case 7:
        if (gOv002_Duel.savedPhase != 3) {
            Ov002_QueueCommand((gOv002_Duel.savedPhase + 12) | (player ? 0x8000 : 0), 0, 0, 0);
        }
        gOv002_Duel.lastTurnState++;
        return 0;
    default:
        return 1;
    }
}
