#include "../../../src/overlay002/Ov002_AiShouldClearBothMonsterRows.c"

#include "tests.h"

int test_Ov002_AiShouldClearBothMonsterRows(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiShouldClearBothMonsterRows((void *)card);
}
