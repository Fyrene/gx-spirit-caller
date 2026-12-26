#include "../../../src/overlay002/Ov002_AiUsesFiendsSanctuary.c"

#include "tests.h"

int test_Ov002_AiUsesFiendsSanctuary(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesFiendsSanctuary((void *)card);
}
