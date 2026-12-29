#include "../../../src/overlay002/Ov002_AiHasMonsterWithListChoices.c"

#include "tests.h"

int test_Ov002_AiHasMonsterWithListChoices(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiHasMonsterWithListChoices((void *)card);
}
