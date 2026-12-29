/* Ov002_FitsSlotCardAttachedToMonster: first param unused. If the Ov002Slot id at
 * row(a1)+a2*20+0x30 is 0, return 0. Otherwise scan every player (0-1)
 * x slot (0-4) Ov002Slot; for each occupied one, call
 * Ov002_HasAttachmentFromSlot(a1,a2,player,slot) and return 1 on the first
 * nonzero result, else 0 once exhausted.
 */
#include "../../../src/overlay002/ov002_core.h"

extern char gOv002_Duel[];
extern int Ov002_HasAttachmentFromSlot(int a1, int a2, int player, int slot);

int Ov002_FitsSlotCardAttachedToMonster(void *card, int a1, int a2) {
    (void)card;
    int player;
    int slot;
    char *p;
    Ov002CardWord *s0;

    s0 = (Ov002CardWord *)((char *)gOv002_Duel
        + (a1 & 1) * 0x868 + a2 * 20 + 0x30);
    if (s0->id == 0) {
        return 0;
    }

    for (player = 0; player < 2; player++) {
        p = (char *)gOv002_Duel + (player & 1) * 0x868 + 0x30;
        for (slot = 0; slot <= 4; slot++, p += 20) {
            if (((Ov002CardWord *)p)->id != 0) {
                if (Ov002_HasAttachmentFromSlot(a1, a2, player, slot) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

#include "fits.h"

int fit_func_ov002_021ef41c(void *card, int side, int slot)
{
    return Ov002_FitsSlotCardAttachedToMonster(card, side, slot);
}
