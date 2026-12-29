#include "../../../src/overlay002/Ov002_AiRepliesWithInfernoRecklessSummon.c"

#include "tests.h"

int test_Ov002_AiRepliesWithInfernoRecklessSummon(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithInfernoRecklessSummon((void *)card);
}
