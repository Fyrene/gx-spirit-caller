#include "../../../src/overlay002/Ov002_AiUsesXYZDragonCannon.c"

#include "tests.h"

int test_Ov002_AiUsesXYZDragonCannon(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesXYZDragonCannon((void *)card, 0);
}
