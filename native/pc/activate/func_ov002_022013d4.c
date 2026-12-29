#include "game/ov002_duel_bytes.h"
#include "../../../src/overlay002/ov002_core.h"

struct Self022013d4 {
    u16 f0;
    u16 b0 : 1;
};

extern int Card_IsMonster(int id);

int Ov002_CanActivateWithAnyMonsterInHand(struct Self022013d4 *self, int unused1) {
    (void)unused1;
    int player = self->b0 & 1;
    int row = player * 0x868;
    unsigned int count = *(unsigned int *)(gOv002_HandCounts + row);
    unsigned int i;

    for (i = 0; i < count; i++) {
        Ov002CardWord *entry = (Ov002CardWord *)(gOv002_Duel + row + 0x120 + i * 4);
        if (Card_IsMonster(entry->id) != 0) {
            return 1;
        }
        player = self->b0 & 1;
        row = player * 0x868;
        count = *(unsigned int *)(gOv002_Duel + row + 0xc);
    }
    return 0;
}

#include "checks.h"

int check_Ov002_CanActivateWithAnyMonsterInHand(void *card, void *context)
{
    return Ov002_CanActivateWithAnyMonsterInHand(card, context != 0);
}
