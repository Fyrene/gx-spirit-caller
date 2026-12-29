#include "game/ov008_core.h"

/* Loads the two sets of sprites. */
void Ov008_LoadSprites(void) {
    SpriteFiles buttonFiles = gOv008_ButtonFiles;
    SpriteFiles rarityFiles = gOv008_RarityFiles;
    SpriteSet *set = &gOv008_Shop.spriteSets[SPRITES_BUTTONS];

    Sprite_DoNothing();
    pc_load_cell_set(&set->animations, &set->cells, set->sprites,
        sizeof set->sprites / sizeof set->sprites[0], TILES(BUTTONS_PICTURE),
        BUTTONS_COLOURS, ENGINE_SUB, &buttonFiles, 1, EXTENDED_PALETTE_SIZE, set->loaded);
    set = &gOv008_Shop.spriteSets[SPRITES_RARITY];
    Sprite_DoNothing();
    pc_load_cell_set(&set->animations, &set->cells, set->sprites,
        sizeof set->sprites / sizeof set->sprites[0], TILES(RARITY_PICTURE),
        RARITY_COLOURS, ENGINE_SUB, &rarityFiles, 0, PALETTE_SIZE, set->loaded);
}
