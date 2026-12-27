#include "game/ov015_core.h"
#include "cell_oam.h"

int Ov015_AddButtonSprite(TouchButton *button, Sprite **out, int *room) {
    int position[2];
    int cell;
    int count;

    position[0] = FX(button->x);
    position[1] = FX(button->y);
    cell = Ov015_IsButtonDown(button) == 1 ? 1 : 0;
    count = pc_cell_oams(*out, *room, button->cells[cell], position[0], position[1]);
    *out += count;
    *room -= count;
    return count;
}
