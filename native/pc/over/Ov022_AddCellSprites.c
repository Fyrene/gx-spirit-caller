#include "game/ov022_core.h"

/* Appends the sprites of one cell to a list and returns their number. */
int Ov022_AddCellSprites(SpriteManager *manager, Sprite **out, PcCellParts cell, int x, int y) {
    /* AnimateGameOver installs the affine index on each generated OAM. */
    int count = pc_cell_oams(*out, NNS_G2dGetOamManagerOamCapacity(manager),
                             cell, x * 4096, y * 4096);
    *out += count;
    return count;
}
