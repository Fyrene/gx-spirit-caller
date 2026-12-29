#include "slot_pair.h"

/* Ov002_CanActivateSendSelfWithCapture: forward self->b0 + a 5-bit sub-field (bits1-5 of
 * self->f_2) to Ov002_GetCaptureSource; 0xffff result short-circuits to 0. */
struct Ov002Self3 {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short field5 : 5;
    unsigned short pad : 10;
};

extern int Ov002_CanActivateSendSelfToLevelUp(struct Ov002Self3 *self, int arg1);

int Ov002_CanActivateSendSelfWithCapture(struct Ov002Self3 *self, int arg1) {
    int r = Ov002_GetCaptureSource(self->b0, self->field5);
    if (r == 0xffff)
        return 0;
    return Ov002_CanActivateSendSelfToLevelUp(self, arg1);
}

#include "checks.h"

int check_Ov002_CanActivateSendSelfWithCapture(void *card, void *context)
{
    return Ov002_CanActivateSendSelfWithCapture(card, context != 0);
}
