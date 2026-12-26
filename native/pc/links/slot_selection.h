#pragma once
#include "fits/fits.h"

void Ov002_StartSlotSelection(int player, int card, PcFit *filter);
void func_ov002_022593a8(int player, int card, PcFit *filter);
PcFit *pc_slot_filter(int reference);
void func_ov002_0228fa1c(int player, int card, PcFit *filter);
int func_ov002_0228dc90(int player, int slot);
