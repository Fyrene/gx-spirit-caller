#pragma once
#include "menu.h"
/* The five EUR scratch words addressed by wrapped reward rows. */
extern uint32_t pc_reward_stack_words[5];
void Ov002_MarkDuelBonusSeen(int);
void Ov002_UpdateDuelResults(PcMenu *);
int Ov002_GetResultAmount(PcMenu *, int);
void Ov002_UpdateDialog(PcMenu *);
