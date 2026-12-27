#include "game/ov015_core.h"

/* Animation 0 is the frame. Rows are 16 pixels high, and at first the whole screen is the area. */
void Ov015_InitCursor(Cursor *cursor, AnimationBank *bank, CellAnimation *animation) {
    cursor->bank = bank;
    cursor->animation = animation;
    CellAnimation_SetActive(animation, 1);
    cursor->row = 0;
    cursor->rowHeight = 16;
    cursor->state = CURSOR_STILL;
    cursor->area.left = 0;
    cursor->area.top = 0;
    cursor->area.right = 256;
    cursor->area.bottom = 192;
    cursor->min = 0;
    cursor->max = 192 / cursor->rowHeight - 1;
}
