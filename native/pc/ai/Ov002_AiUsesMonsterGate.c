#include "../../../src/overlay002/Ov002_AiUsesMonsterGate.c"

#include "tests.h"

int test_Ov002_AiUsesMonsterGate(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMonsterGate((void *)card);
}
