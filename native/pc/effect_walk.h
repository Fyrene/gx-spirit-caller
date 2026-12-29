#pragma once
#include "duel.h"

/* 021b42e4 receives both pointers and scalar contexts on DS. The native
 * callback must agree on context width, even when its argument is unused. */
typedef int (*PcEffectVisitor)(Ov002Node *, void *);
Ov002Node *Ov002_FindSlotNodeWhere(u32 side, u32 slot, PcEffectVisitor visit, void *context);
int Ov002_KeepLowestSteelScorpionValue(Ov002Node *node, void *context);
int Ov002_GetLowestSteelScorpionValue(int side, int slot);
