#include "../../../src/overlay002/Ov002_AiRepliesWithSkillDrain.c"

#include "tests.h"

int test_Ov002_AiRepliesWithSkillDrain(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithSkillDrain((void *)card);
}
