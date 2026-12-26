#include "../../../src/overlay002/Ov002_AiUsesArchfiendsOath.c"

#include "tests.h"

int test_Ov002_AiUsesArchfiendsOath(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesArchfiendsOath((void *)card, 0);
}
