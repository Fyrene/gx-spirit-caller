#include "../../../src/overlay002/Ov002_AiRepliesToOpposingCard.c"

#include "tests.h"

int test_Ov002_AiRepliesToOpposingCard(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesToOpposingCard((void *)card, (void *)other);
}
