#include "../../../src/overlay002/Ov002_AiCanEvadeTargetBySetting.c"

#include "tests.h"

int test_Ov002_AiCanEvadeTargetBySetting(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiCanEvadeTargetBySetting((void *)card, (void *)other);
}
