#include "../../../src/overlay002/Ov002_AiUsesStopDefense.c"

#include "tests.h"

int test_Ov002_AiUsesStopDefense(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesStopDefense((void *)card);
}
