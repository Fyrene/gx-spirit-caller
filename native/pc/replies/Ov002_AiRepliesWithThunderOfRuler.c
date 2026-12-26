#include "../../../src/overlay002/Ov002_AiRepliesWithThunderOfRuler.c"

#include "tests.h"

int test_Ov002_AiRepliesWithThunderOfRuler(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithThunderOfRuler((void *)card);
}
