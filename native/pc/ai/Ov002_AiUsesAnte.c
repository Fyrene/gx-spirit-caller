#include "../../../src/overlay002/Ov002_AiUsesAnte.c"

#include "tests.h"

int test_Ov002_AiUsesAnte(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesAnte((void *)card);
}
