/* The EUR local turn table, including the terminal null entry. */
#include "duel.h"
extern int Ov002_StartTurn(void);
extern int Ov002_RunDrawPhase(void);
extern int Ov002_RunStandbyPhase(void);
extern int Ov002_RunMainAndBattlePhases(void);
extern int Ov002_RunEndPhase(void);
extern int Ov002_FinishTurn(void);

TurnAction gOv002_TurnSteps[] = {
    Ov002_StartTurn, Ov002_RunDrawPhase, Ov002_RunStandbyPhase,
    Ov002_RunMainAndBattlePhases, Ov002_RunEndPhase, Ov002_FinishTurn, 0
};
