#include "../../../src/overlay002/Ov002_AiChooseListCardAtLeastLevelFive.c"

#include "tests.h"

int test_Ov002_AiChooseListCardAtLeastLevelFive(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiChooseListCardAtLeastLevelFive((void *)card);
}
