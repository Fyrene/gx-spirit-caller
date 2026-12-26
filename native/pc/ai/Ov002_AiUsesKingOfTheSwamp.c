#include "../../../src/overlay002/Ov002_AiUsesKingOfTheSwamp.c"

#include "tests.h"

int test_Ov002_AiUsesKingOfTheSwamp(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesKingOfTheSwamp((void *)card);
}
