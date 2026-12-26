#include "../../../src/overlay002/Ov002_AiUsesBusterRancher.c"

#include "tests.h"

int test_Ov002_AiUsesBusterRancher(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesBusterRancher((void *)card, 0);
}
