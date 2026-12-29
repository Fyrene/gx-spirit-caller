#include "../../../src/overlay002/Ov002_AiRepliesWithEmergencyProvisions.c"

#include "tests.h"

int test_Ov002_AiRepliesWithEmergencyProvisions(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithEmergencyProvisions((void *)card, (void *)other);
}
