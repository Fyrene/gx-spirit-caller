#pragma once
#include "stats.h"
#include "game/ov002_duel.h"
#include "game/ov002_battle.h"

typedef struct {
    int direct, result, source, target;
    int lose_source, lose_target, own_damage, opponent_damage;
} AttackChoice;
_Static_assert(sizeof(AttackChoice) == 32, "EUR battle evaluation");
extern AttackChoice data_ov002_022cd71c;
int Ov002_AiChooseAttackTarget(int, int, int, int);
int func_ov002_022848e0(int, int, int, AttackChoice *, int);
void func_ov002_02283c70(int, int, int, int, AttackChoice *);
int func_ov002_02283bc8(int, int, int);
int func_ov002_02283908(int, int, int);
int func_ov002_02284324(int, int, int, int);
int func_ov002_02284b3c(int, int);
