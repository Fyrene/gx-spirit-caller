#include "../../../src/overlay002/Ov002_AiShouldUseBurnCard.c"

#include "tests.h"

int test_Ov002_AiShouldUseBurnCard(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldUseBurnCard((void *)card);
}
