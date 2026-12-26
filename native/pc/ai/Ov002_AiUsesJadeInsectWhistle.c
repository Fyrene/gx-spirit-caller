#include "../../../src/overlay002/Ov002_AiUsesJadeInsectWhistle.c"

#include "tests.h"

int test_Ov002_AiUsesJadeInsectWhistle(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesJadeInsectWhistle((void *)card);
}
