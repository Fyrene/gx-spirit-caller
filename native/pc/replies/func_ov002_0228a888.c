#include "../../../src/overlay002/Ov002_AiRepliesToOpposingLink.c"

#include "tests.h"

int test_Ov002_AiRepliesToOpposingLink(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesToOpposingLink((void *)card, (void *)other);
}
