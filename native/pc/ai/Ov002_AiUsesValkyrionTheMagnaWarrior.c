#include "../../../src/overlay002/Ov002_AiUsesValkyrionTheMagnaWarrior.legacy_sp3.c"

#include "tests.h"

int test_Ov002_AiUsesValkyrionTheMagnaWarrior(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesValkyrionTheMagnaWarrior((void *)card);
}
