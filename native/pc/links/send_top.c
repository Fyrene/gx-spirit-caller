#include "dispatch.h"

extern int Ov002_CountInGrave(int side, u32 id);
extern void Ov002_SendDeckTopToGrave(int side, int count, int reason);

/* EUR 02212c64. The second resolver argument is unused. The low bit
 * of the location halfword selects the owner, not the active player. */
int Ov002_ResolveMillOpponentDeck(PcTrigger *self) {
    int r = 1;
    switch (self->id) {
    case 0x11d8:
        r = 5;
        break;
    case 0x1744:
        r = 2;
        break;
    case 0x19d0:
        r = Ov002_CountInGrave(self->side, self->id);
        break;
    }
    Ov002_SendDeckTopToGrave(1 - self->side, r, 1);
    return 0;
}
