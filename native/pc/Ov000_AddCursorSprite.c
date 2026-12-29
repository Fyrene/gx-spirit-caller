/* Adds one of the cursors of the menu to the sprites. With frame -1 its animation runs. */
#include <nnsys/g2d.h>

#include "game/ov000_story.h"
#include "cell_set.h"

void Ov000_AddCursorSprite(int cursor, int frame, int priority, int order, Point *position,
    int mode) {
    CellAnimation *sprite = gOv000_Story_Cursors[cursor];

    if (frame != -1) {
        CellAnimation_SetFrame(sprite, (u16)frame);
    }
    int xy[2] = {position->x, position->y};
    pc_submit_cell_mode(ENGINE_MAIN, sprite, 0, xy, order, priority, 0x1c400, 0x1a0, mode);
    if (frame == -1) {
        CellAnimation_SetActive(sprite, 1);
        NNS_G2dTickCellAnimation(sprite, FX(1));
    }
}
