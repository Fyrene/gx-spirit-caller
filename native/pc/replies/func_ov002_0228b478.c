#include "../../../src/overlay002/Ov002_AiRepliesWithSerialSpell.c"

#include "tests.h"

int test_Ov002_AiRepliesWithSerialSpell(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithSerialSpell((void *)card, (void *)other);
}
