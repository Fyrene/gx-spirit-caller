#pragma once
#include "game/ov002_core.h"
#include <stddef.h>
_Static_assert(sizeof(Ov002CardStats) == 44 && offsetof(Ov002CardStats, attack) == 20 &&
               offsetof(Ov002CardStats, defense) == 24, "EUR stat records");
extern int data_ov002_022cd524;
/* Target 5 denotes a direct attack. The EUR reader copies the record
 * immediately after that side's five monster slots before clearing the
 * defender. On side 0 this is the first record of side 1. */
typedef struct {
    Ov002CardStats cards[2][5];
    Ov002CardStats trailing;
} AttackStatsBank;
_Static_assert(sizeof(AttackStatsBank) == 484, "EUR range through the attack choice");
extern AttackStatsBank data_ov002_022cd538;
static inline const Ov002CardStats *pc_battle_stats(int player, int slot)
{
    if (slot == 5)
        return player ? &data_ov002_022cd538.trailing : &data_ov002_022cd538.cards[1][0];
    return &data_ov002_022cd538.cards[player][slot];
}
void Ov002_ComputeCardStats(int, int, Ov002CardStats *);
void func_ov002_0227aee0(int, int, Ov002CardStats *);
void func_ov002_0227af30(int, int, Ov002CardStats *);
void func_ov002_0227b090(int, int, Ov002CardStats *);
void func_ov002_0228387c(int);
int func_ov002_0228c584(int, unsigned, int, int);
int func_ov002_0228cdc0(int, unsigned, int);
int func_ov002_0228d0ac(int, unsigned, int);
