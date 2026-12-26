#include "../../../src/overlay002/Ov002_AiUsesInsectImitation.c"

#include "tests.h"

int test_Ov002_AiUsesInsectImitation(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesInsectImitation((void *)card);
}
