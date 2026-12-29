#pragma once
#include "stats.h"
#include "game/ov002_duel.h"
#include "game/ov002_battle.h"

typedef struct {
    int direct, result, source, target;
    int lose_source, lose_target, own_damage, opponent_damage;
} AttackChoice;
_Static_assert(sizeof(AttackChoice) == 32, "EUR battle evaluation");
extern AttackChoice gOv002_AiState_AttackPrediction;
int Ov002_AiChooseAttackTarget(int, int, int, int);
int Ov002_AiEvaluateAttackTargets(int, int, int, AttackChoice *, int);
void Ov002_AiPredictAttack(int, int, int, int, AttackChoice *);
int Ov002_AiGetHighestCachedAttackExcept(int, int, int);
int Ov002_AiPredictRemovalByEffect(int, int, int);
int Ov002_AiShouldAttemptAttack(int, int, int, int);
int Ov002_AiSelectAttack(int, int);
