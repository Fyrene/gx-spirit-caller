#include "../../../src/overlay002/Ov002_AiUsesAmazonArcher.c"

#include "tests.h"

int test_Ov002_AiUsesAmazonArcher(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesAmazonArcher((void *)card);
}
