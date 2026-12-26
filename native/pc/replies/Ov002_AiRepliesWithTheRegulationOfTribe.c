#include "../../../src/overlay002/Ov002_AiRepliesWithTheRegulationOfTribe.c"

#include "tests.h"

int test_Ov002_AiRepliesWithTheRegulationOfTribe(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithTheRegulationOfTribe((void *)card);
}
