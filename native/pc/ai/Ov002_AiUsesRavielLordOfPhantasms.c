#include "../../../src/overlay002/Ov002_AiUsesRavielLordOfPhantasms.c"

#include "tests.h"

int test_Ov002_AiUsesRavielLordOfPhantasms(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesRavielLordOfPhantasms((void *)card);
}
