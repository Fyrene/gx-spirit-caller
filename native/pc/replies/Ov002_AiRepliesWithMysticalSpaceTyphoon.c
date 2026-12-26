#include "../../../src/overlay002/Ov002_AiRepliesWithMysticalSpaceTyphoon.c"

#include "tests.h"

int test_Ov002_AiRepliesWithMysticalSpaceTyphoon(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithMysticalSpaceTyphoon((void *)card);
}
