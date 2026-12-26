#include "../../../src/overlay002/Ov002_AiRepliesWithOjamaTrio.c"

#include "tests.h"

int test_Ov002_AiRepliesWithOjamaTrio(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithOjamaTrio((void *)card, (void *)other);
}
