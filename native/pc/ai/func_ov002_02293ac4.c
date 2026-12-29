#include "../../../src/overlay002/Ov002_AiCanBeatAttackerInDefense.c"

#include "tests.h"

int test_Ov002_AiCanBeatAttackerInDefense(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiCanBeatAttackerInDefense((void *)card);
}
