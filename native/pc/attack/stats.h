#pragma once
#include "card_stats.h"
#include <stddef.h>
_Static_assert(sizeof(Ov002CardStats) == 44 && offsetof(Ov002CardStats, attack) == 20 &&
               offsetof(Ov002CardStats, defense) == 24, "EUR stat records");
#include "game/ov002_ai_state.h"
/* Target 5 denotes a direct attack. The EUR reader copies the record
 * immediately after that side's five monster slots before clearing the
 * defender. On side 0 this is the first record of side 1. */
typedef struct {
    Ov002CardStats cards[2][5];
    Ov002CardStats trailing;
} AttackStatsBank;
_Static_assert(sizeof(AttackStatsBank) == 484, "EUR range through the attack choice");
extern AttackStatsBank gOv002_AiState_BattleStats;
static inline const Ov002CardStats *pc_battle_stats(int player, int slot)
{
    if (slot == 5)
        return player ? &gOv002_AiState_BattleStats.trailing : &gOv002_AiState_BattleStats.cards[1][0];
    return &gOv002_AiState_BattleStats.cards[player][slot];
}
void Ov002_AiCacheBattleStats(int);
int Ov002_AiPickMaskedMonsterByStats(int, unsigned, int, int);
int Ov002_AiPickPriorityOrStrongSlot(int, unsigned, int);
int Ov002_AiPickExpendableSlot(int, unsigned, int);
