#include "../../../src/overlay002/Ov002_AiUsesExchange.c"

#include "tests.h"

int test_Ov002_AiUsesExchange(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesExchange((void *)card);
}
