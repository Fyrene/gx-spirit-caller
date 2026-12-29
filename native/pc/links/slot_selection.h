#pragma once
#include "fits/fits.h"

void Ov002_StartSlotSelection(int player, int card, PcFit *filter);
void Ov002_StartKind10SlotSelection(int player, int card, PcFit *filter);
PcFit *pc_slot_filter(int reference);
void Ov002_AiPickFilteredEffectTarget(int player, int card, PcFit *filter);
int Ov002_AiIsPreviousOpposingLinkTarget(int player, int slot);
