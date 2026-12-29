#include "../../../src/overlay002/Ov002_AiShouldCounterOutsideAttackEvents.c"

#include "tests.h"

int test_Ov002_AiShouldCounterOutsideAttackEvents(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiShouldCounterOutsideAttackEvents((void *)card, (void *)other);
}
