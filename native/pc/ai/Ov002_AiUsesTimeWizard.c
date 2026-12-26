#include "../../../src/overlay002/Ov002_AiUsesTimeWizard.c"

#include "tests.h"

int test_Ov002_AiUsesTimeWizard(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesTimeWizard((void *)card);
}
