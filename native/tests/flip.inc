#include <stdio.h>
#include "battle/flip.h"
static int check_flip(Ov002Duel *duel) {
    Ov002Duel saved = *duel;
    for (int side = 0; side < 2; side++) {
        memset(duel, 0, sizeof *duel);
        Ov002Player *owner = &duel->players[side];
        Ov002Slot *slot = &owner->slots[3];
        slot->card = (Ov002CardWord){.id = 0x1533, .index = 49, .player = 1 - side};
        VERIFY(Ov002_AiShouldFlipBeforeTribute(side, 3) == 1);
        slot->active = 1;
        VERIFY(!Ov002_AiShouldFlipBeforeTribute(side, 3));
        slot->active = 0;
        slot->card.id = 0x11f5;
        owner->handCount = 5;
        VERIFY(Ov002_AiShouldFlipBeforeTribute(side, 3) == 1);
        owner->handCount = 6;
        VERIFY(!Ov002_AiShouldFlipBeforeTribute(side, 3));
        slot->card.id = 0x1086;
        VERIFY(!Ov002_AiShouldFlipBeforeTribute(side, 3));
        Ov002Slot *target = &duel->players[1 - side].slots[6];
        target->card.id = 4000;
        VERIFY(Ov002_AiShouldFlipBeforeTribute(side, 3) == 1);
        target->flags = 4;
        VERIFY(!Ov002_AiShouldFlipBeforeTribute(side, 3));
        slot->card.id = 0x14fd;
        VERIFY(Ov002_AiShouldFlipBeforeTribute(side, 3) == 2);
    }
    *duel = saved;
    puts("Flip checks: both players, hand limit, target restrictions and kind 2 OK");
    return 0;
}
