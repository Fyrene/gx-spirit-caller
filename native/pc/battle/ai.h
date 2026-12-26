#pragma once
#include <stddef.h>
#include "game/ov002_card_tables.h"
#include "game/ov002_duel.h"

/* These arrays are compiled for the host, never overlaid on EUR bytes. */
_Static_assert(sizeof(CardFunctionEntry) == 16 &&
               offsetof(CardFunctionEntry, function) == 8, "x64 card table");
int func_ov002_02297158(int player, const CardFunctionEntry *record);
int func_ov002_02285dd0(int player, int flag);
int func_ov002_02297c80(int player, int flag);
