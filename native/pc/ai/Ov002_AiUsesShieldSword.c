#include "../../../src/overlay002/Ov002_AiUsesShieldSword.c"

#include "tests.h"

int test_Ov002_AiUsesShieldSword(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesShieldSword((void *)card);
}
