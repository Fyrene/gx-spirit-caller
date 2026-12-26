#include "../../../src/overlay002/Ov002_AiUsesThePuppetMagicOfDarkRuler.c"

#include "tests.h"

int test_Ov002_AiUsesThePuppetMagicOfDarkRuler(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesThePuppetMagicOfDarkRuler((void *)card);
}
