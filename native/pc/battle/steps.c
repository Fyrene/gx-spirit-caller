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

int func_ov002_02297b34(void);
int func_ov002_02299388(void);
int func_ov002_02299984(void);
int func_ov002_02299b5c(void);
int func_ov002_0229968c(void);
int func_ov002_02299a98(void);
int func_ov002_022989bc(void);

int (*data_ov002_022cb9dc[])(void) = {
    func_ov002_02297b34,
    func_ov002_02299388,
    func_ov002_02299984,
    func_ov002_02299b5c,
    func_ov002_0229968c,
    func_ov002_02299984,
    func_ov002_02299b5c,
    func_ov002_02299a98,
    func_ov002_022989bc,
    NULL
};
