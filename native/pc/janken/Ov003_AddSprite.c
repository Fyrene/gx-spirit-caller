#include "game/ov003_core.h"
#include "cell_set.h"

void Ov003_AddSprite(Janken *janken, int engine, CellAnimation *sprite, int frame, int x, int y,
    int order, int priority, int pictureOffset, int paletteOffset) {
    int position[2];

    (void)janken;
    position[0] = x * 4096;
    position[1] = y * 4096;
    if (frame != -1) {
        CellAnimation_SetFrame(sprite, frame);
    }
    pc_submit_cell(engine, sprite, 0, position, order, priority, pictureOffset, paletteOffset);
    if (frame == -1) {
        CellAnimation_SetActive(sprite, 1);
        NNS_G2dTickCellAnimation(sprite, ONE_FRAME);
    }
}
