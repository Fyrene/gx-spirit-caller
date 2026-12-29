#include "../../../src/overlay002/Ov002_AiLacksMatchingPlayerEffect.c"

#include "tests.h"

int test_Ov002_AiLacksMatchingPlayerEffect(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiLacksMatchingPlayerEffect((void *)card);
}
