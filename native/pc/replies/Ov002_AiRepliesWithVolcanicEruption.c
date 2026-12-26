#include "../../../src/overlay002/Ov002_AiRepliesWithVolcanicEruption.c"

#include "tests.h"

int test_Ov002_AiRepliesWithVolcanicEruption(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithVolcanicEruption((void *)card);
}
