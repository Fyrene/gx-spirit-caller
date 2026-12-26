struct Self {
    unsigned short id;
    unsigned short b0 : 1;
};
extern char data_ov002_022ce288[];
extern char data_ov002_022cf17c[];
extern int func_ov002_0220dd34(void *a, int b);

int Ov002_CanActivateAccumulatedFortune(struct Self *self, int b)
{
    if (*(int *)(data_ov002_022ce288 + 0x484) + 1 < 4)
        return 0;
    if (func_ov002_0220dd34(self, b)) {
        return *(unsigned int *)(data_ov002_022cf17c + (self->b0 & 1) * 0x868) >= 2;
    }
    return 0;
}

#include "checks.h"

int check_Ov002_CanActivateAccumulatedFortune(void *card, void *context)
{
    return Ov002_CanActivateAccumulatedFortune(card, context != 0);
}
