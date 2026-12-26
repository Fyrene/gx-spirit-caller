typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short rest : 15;
} S022961a0;

extern int Ov002_CountInDeck(int, int);

int Ov002_AiUsesThunderDragon(S022961a0 *p) {
    return Ov002_CountInDeck(p->bit0, p->w0);
}

#include "tests.h"

int test_Ov002_AiUsesThunderDragon(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesThunderDragon((void *)card);
}
