#pragma once
#include "../target_filter.h"

/* Only the 32-bit reference travels through Ov002Duel. */
enum { PC_ATTACK_TARGET = 0x0225b2e8, PC_ATTACK_TRIBUTE = 0x0225bcf4 };
TargetFilter pc_battle_target_filter(int kind, int reference);
