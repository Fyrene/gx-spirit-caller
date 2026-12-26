#include "game/ov014_core.h"
#include "cell_set.h"

/* Adds the sprites of the character in the middle of the upper screen. For one frame after a
 * change there are none, because the new colours are not there yet. */
int Ov014_AddPlayerSprites(CharaMakePlayer *player) {
    int position[2];

    position[0] = FX(128);
    position[1] = FX(96);
    if (player->changed != 0) {
        player->changed = 0;
    } else {
        /* The hair has two cells, one in front of everything and one behind. */
        pc_submit_cell(ENGINE_MAIN, player->parts[PART_HAIR].sprite, 0, position, 0, 0, 0, 0);
        pc_submit_cell(ENGINE_MAIN, player->parts[PART_HAIR].sprite, 1, position, 0, 3, 0, 0);
        pc_submit_cell(ENGINE_MAIN, player->parts[PART_FACE].sprite, 0, position, 0, 1,
            FACE_PICTURE_OFFSET, PART_FACE * EXTENDED_PALETTE_SIZE);
        pc_submit_cell(ENGINE_MAIN, player->parts[PART_CLOTHES].sprite, 0, position, 0, 2,
            CLOTHES_PICTURE_OFFSET, PART_CLOTHES * EXTENDED_PALETTE_SIZE);
        pc_submit_cell(ENGINE_MAIN, player->parts[PART_DISK].sprite, 0, position, 0, 1,
            DISK_PICTURE_OFFSET, PART_DISK * EXTENDED_PALETTE_SIZE);
    }
    return 1;
}
