#include "../../../src/overlay002/Ov002_AiUsesSpiritualEnergySettleMachine.c"

#include "tests.h"

int test_Ov002_AiUsesSpiritualEnergySettleMachine(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesSpiritualEnergySettleMachine((void *)card);
}
