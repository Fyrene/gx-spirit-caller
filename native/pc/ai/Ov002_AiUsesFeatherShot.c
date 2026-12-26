#include "../../../src/overlay002/Ov002_AiUsesFeatherShot.c"

#include "tests.h"

int test_Ov002_AiUsesFeatherShot(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesFeatherShot((void *)card);
}
