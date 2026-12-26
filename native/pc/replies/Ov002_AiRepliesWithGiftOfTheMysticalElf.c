#include "../../../src/overlay002/Ov002_AiRepliesWithGiftOfTheMysticalElf.c"

#include "tests.h"

int test_Ov002_AiRepliesWithGiftOfTheMysticalElf(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiRepliesWithGiftOfTheMysticalElf((void *)card);
}
