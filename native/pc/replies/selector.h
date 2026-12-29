#pragma once
#include "battle/ai.h"
extern const PcAiEntry gOv002_AiChainReplyRules[93], gOv002_AiEventReplyCards[202];
int Ov002_AiTryReplyCard(int side, const PcAiEntry *record, PcAiCard *other);
