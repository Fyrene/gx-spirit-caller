#include "../../../src/overlay002/Ov002_AiIsFirstTargetOrBroadThreat.c"

#include "tests.h"

int test_Ov002_AiIsFirstTargetOrBroadThreat(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiIsFirstTargetOrBroadThreat((void *)card, (void *)other);
}
