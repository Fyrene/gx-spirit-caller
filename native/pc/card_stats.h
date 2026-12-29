#pragma once
#include "game/ov002_core.h"

void Ov002_ComputeCardStats(int, int, Ov002CardStats *);
void Ov002_ComputeFaceUpCardStats(int, int, Ov002CardStats *);
void Ov002_AiEstimateCardStats(int, int, Ov002CardStats *);
void Ov002_AiGetMonsterStats(int, int, Ov002CardStats *);
