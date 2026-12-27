#include "game/ov015_core.h"
#include "cell_oam.h"
#include <stdlib.h>

void Ov015_SetScrollBarCells(RangeScrollBar *bar, const AnimationBank *bank, const u16 *cells) {
    int i;

    for (i = 0; i < BAR_CELLS; i++) {
        if (!pc_bank_cell(bank, cells[i], &bar->cells[i])) abort();
    }
}
