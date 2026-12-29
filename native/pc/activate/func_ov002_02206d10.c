#include <stdlib.h>

typedef unsigned short u16;
struct S02206d10F2 { u16 bit0 : 1; u16 f1_5 : 5; u16 f6_11 : 6; u16 pad : 4; };
struct S02206d10 { u16 f0; struct S02206d10F2 f2; };

extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct S02206d10 *self, int);
extern int Ov002_CountFaceUpCardsOf(int player, int id);

int Ov002_CanActivateSummonWithNamedAlly(struct S02206d10 *self, int arg1) {
    int c;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0)
        return 0;
    if (self->f2.f6_11 != 0x23) {
        unsigned short f0 = self->f0;
        if (f0 == 0x15b6)
            goto case1;
        if (f0 == 0x167e)
            goto case2;
        if (f0 == 0x169e)
            c = 0x1532;
        else abort(); /* Only three cards register this check. */
        goto cont;
    case1:
        c = 0x157f;
        goto cont;
    case2:
        c = 0x129e;
    cont:
        if (Ov002_CountFaceUpCardsOf(self->f2.bit0, c) == 0)
            return 0;
    }
    return 1;
}

#include "checks.h"

int check_Ov002_CanActivateSummonWithNamedAlly(void *card, void *context)
{
    return Ov002_CanActivateSummonWithNamedAlly(card, context != 0);
}
