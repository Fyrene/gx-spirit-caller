#pragma once
#include "standby.h"

void Ov002_AiPickTarget(int player, int kind, TargetFilter filter);
int Ov002_AiPickHandCardByScore(int, TargetFilter, int (*score)(int,int));
int Ov002_AiPickHandCardByStats(int, TargetFilter, int, int);
int Ov002_AiCountInfernoRecklessSummonChoices(int, int);
int Ov002_AiCountMachineDuplicationChoices(int, int);
