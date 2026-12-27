#include "shop/game/ov008_core.h"
#include <stdio.h>
void trace_shop(int tick) {
    fprintf(stderr, "shop %d step %u price %u points %u stock %u timer %u\n",
            tick, gOv008_Shop.step, gOv008_CopiesPage.total, gSave.points,
            gOv008_Shop.packs[0].stock, gOv008_OpeningPage.timer);
}
