typedef unsigned short u16;
typedef unsigned int u32;

u32 Ov002_AiRepliesWithNonFusionArea(void *a, u16 *p)
{
    (void)a;
    switch (*p) {
    case 0x12e5:
    case 0x1303:
    case 0x149c:
    case 0x18fe:
    case 0x1920:
    case 0x1921:
    case 0x1a5c:
    case 0x1a7e:
    case 0x1a7f:
        return 1;
    default:
        return 0;
    }
}


#include "tests.h"

int test_Ov002_AiRepliesWithNonFusionArea(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiRepliesWithNonFusionArea((void *)card, (void *)other);
}
