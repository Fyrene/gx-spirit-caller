#include "../../../src/overlay002/Ov002_AiHasNewOpposingSetAtEnd.c"

#include "tests.h"

int test_Ov002_AiHasNewOpposingSetAtEnd(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiHasNewOpposingSetAtEnd((void *)card);
}
