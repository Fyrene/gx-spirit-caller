#include "../../../src/overlay002/Ov002_AiNeedsAttackProtection.c"

#include "tests.h"

int test_Ov002_AiNeedsAttackProtection(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiNeedsAttackProtection((void *)card);
}
