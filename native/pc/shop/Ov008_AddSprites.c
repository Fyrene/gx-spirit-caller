#include "game/ov008_core.h"

/* Adds the sprites of a cell to the lower screen: `cell` counts from the one that the animation
 * shows. PICTURE is in steps of 128 bytes. */
void Ov008_AddSprites(int x, int y, int set, int animation, int cell, int picture, int colours,
        int priority) {
    int position[2];
    SpriteSet *sprites = &gOv008_Shop.spriteSets[set];

    position[0] = FX(x);
    position[1] = FX(y);
    pc_submit_cell(ENGINE_SUB, sprites->sprites[animation], cell, position,
                   0, priority, TILES(picture), colours);
}
