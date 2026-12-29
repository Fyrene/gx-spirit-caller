#include <stddef.h>

int Ov002_StartBattlePhase(int);
int Ov002_ChooseAttacker(int);
int Ov002_ChooseAttackTarget(int);
int Ov002_PayMonsterAttackCost(int);
int Ov002_PaySpellAttackCosts(int);
int Ov002_ResolveAttackDeclaration(int);
int Ov002_StartDamageStep(int);
int Ov002_ResolveDamageCalculation(int);
int Ov002_ResolveBattleDamage(int);
int Ov002_TriggerAfterDamageEffects(int);
int Ov002_ResolveBattleDestruction(int);
int Ov002_FinishAttack(int);
int Ov002_EndBattlePhase(int);
int Ov002_ClearFairyBoxLinks(void);

static int clear_fairy_box(int player)
{
    (void)player;
    return Ov002_ClearFairyBoxLinks();
}

int (*gOv002_BattleSteps[])(int) = {
    Ov002_StartBattlePhase,
    Ov002_ChooseAttacker,
    Ov002_ChooseAttackTarget,
    Ov002_PayMonsterAttackCost,
    Ov002_PaySpellAttackCosts,
    Ov002_ResolveAttackDeclaration,
    Ov002_StartDamageStep,
    Ov002_ResolveDamageCalculation,
    Ov002_ResolveBattleDamage,
    Ov002_TriggerAfterDamageEffects,
    Ov002_ResolveBattleDestruction,
    Ov002_FinishAttack,
    Ov002_EndBattlePhase,
    clear_fairy_box,
    NULL
};

int Ov002_AiRunOpeningPlays(void);
int Ov002_AiRunPreBattleSummons(void);
int Ov002_AiRunBattlePreparation(void);
int Ov002_AiRunBattlePhase(void);
int Ov002_AiRunSummonOrSetStep(void);
int Ov002_AiRunLateSummonsAndPositions(void);
int Ov002_AiRunClosingPlays(void);

int (*gOv002_AiTurnSteps[])(void) = {
    Ov002_AiRunOpeningPlays,
    Ov002_AiRunPreBattleSummons,
    Ov002_AiRunBattlePreparation,
    Ov002_AiRunBattlePhase,
    Ov002_AiRunSummonOrSetStep,
    Ov002_AiRunBattlePreparation,
    Ov002_AiRunBattlePhase,
    Ov002_AiRunLateSummonsAndPositions,
    Ov002_AiRunClosingPlays,
    NULL
};
