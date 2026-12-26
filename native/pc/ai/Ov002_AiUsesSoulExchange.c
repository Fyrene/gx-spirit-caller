#include "../../../src/overlay002/Ov002_AiUsesSoulExchange.c"

#include "tests.h"

int test_Ov002_AiUsesSoulExchange(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesSoulExchange((void *)card, 0);
}
