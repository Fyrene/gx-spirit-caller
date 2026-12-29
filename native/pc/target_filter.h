#pragma once
#include "standby.h"
_Noreturn void pc_unknown_target_filter(int kind, int reference);
void pc_request_target_filter(TargetFilter filter);
TargetFilter pc_target_filter(int selectionKind,int reference);
int Ov002_FilterStandbyTribute(int player,int area,int index);
int Ov002_FilterStandbySpellCounter(int player,int area,int index);
