#include "../../../src/overlay002/Ov002_AiHasOwnControlledMonsterTarget.c"

#include "tests.h"

int test_Ov002_AiHasOwnControlledMonsterTarget(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiHasOwnControlledMonsterTarget((void *)card, (void *)other);
}
