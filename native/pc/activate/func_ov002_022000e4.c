/* Ov002_CanActivateWithHandAndSummonPermission: require Ov002_CanSpecialSummon(bit0),
 * then report the cf178 per-player count slot nonzero. */

struct Func022000e4F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func022000e4Self {
    unsigned short pad0;
    struct Func022000e4F2 f2;
};

extern int Ov002_CanSpecialSummon(int a);
extern char gOv002_HandCounts[];

int Ov002_CanActivateWithHandAndSummonPermission(struct Func022000e4Self *self, int unused1) {
    (void)unused1;
    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0)
        return 0;
    return *(int *)(gOv002_HandCounts + (self->f2.bit0 & 1) * 0x868) != 0;
}

#include "checks.h"

int check_Ov002_CanActivateWithHandAndSummonPermission(void *card, void *context)
{
    return Ov002_CanActivateWithHandAndSummonPermission(card, context != 0);
}
