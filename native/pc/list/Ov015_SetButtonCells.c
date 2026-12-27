#include "game/ov015_core.h"
#include "cell_oam.h"
#include <stdlib.h>

void Ov015_SetButtonCells(TouchButton *button, const AnimationBank *bank, const u16 *cells) {
    int i;

    for (i = 0; i < 2; i++) {
        if (!pc_bank_cell(bank, cells[i], &button->cells[i])) abort();
    }
}
