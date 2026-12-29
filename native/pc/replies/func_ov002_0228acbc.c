#include "../../../src/overlay002/Ov002_AiFitsFirstOpposingLinkTarget.c"

#include "tests.h"

int test_Ov002_AiFitsFirstOpposingLinkTarget(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiFitsFirstOpposingLinkTarget((void *)card, (void *)other);
}
