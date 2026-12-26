#include "../../../src/overlay002/Ov002_AiUsesMonsterReincarnation.c"

#include "tests.h"

int test_Ov002_AiUsesMonsterReincarnation(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesMonsterReincarnation((void *)card);
}
