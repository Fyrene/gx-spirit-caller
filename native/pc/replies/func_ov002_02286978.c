#include "../../../src/overlay002/Ov002_AiIsOpponentsEndPhase.c"

#include "tests.h"

int test_Ov002_AiIsOpponentsEndPhase(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiIsOpponentsEndPhase((void *)card);
}
