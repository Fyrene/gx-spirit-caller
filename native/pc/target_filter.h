#pragma once
#include "standby.h"
_Noreturn void pc_unknown_target_filter(int kind, int reference);
void pc_request_target_filter(TargetFilter filter);
TargetFilter pc_target_filter(int selectionKind,int reference);
int func_ov002_02267f40(int player,int area,int index);
int func_ov002_02267f90(int player,int area,int index);
