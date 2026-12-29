typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff500;

extern int Ov002_GetCardListArgument(S021ff500 *);
extern int Ov002_CountListableCards(int, unsigned short, int);

int Ov002_CanActivateWithListableCard(S021ff500 *p, int unused1) {
    (void)unused1;
    int xorbit = p->bit0 ^ p->bit14;
    int callresult = Ov002_GetCardListArgument(p);
    return Ov002_CountListableCards(xorbit, p->w0, callresult) != 0;
}

#include "checks.h"

int check_Ov002_CanActivateWithListableCard(void *card, void *context)
{
    return Ov002_CanActivateWithListableCard(card, context != 0);
}
