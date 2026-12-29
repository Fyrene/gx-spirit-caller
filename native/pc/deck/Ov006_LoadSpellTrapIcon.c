#include "game/ov006_tables.h"

/* For one of the rows, in place of the type of a monster; icon 0 clears it. */
int Ov006_LoadSpellTrapIcon(ListPage *page, int icon, int row) {
    (void)page;
    GraphicsLoadRequest load;

    if (icon != 0) {
        char *file;

        const char *path = pc_deck_icon_path(PC_SPELL_TRAP, icon);
        if (!path) return 0;
        file = File_Load(path, 4, 0);
        GraphicsLoad_Init(&load);
        load.file = file;
        load.layer = LAYER_DB_BG3;
        load.map = -1;
        load.tileOffset = ((row << 2) + TILE_TYPES) * TILE_SIZE;
        load.paletteOffset = (row + PALETTE_TYPES) * PALETTE_SIZE;
        GraphicsLoad_Run(&load);
        Memory_Free(file);
    } else {
        MIi_CpuClearFast(0, (char *)G2S_GetBG3CharPtr() + (((row << 2) + TILE_TYPES) * TILE_SIZE),
            4 * TILE_SIZE);
    }
    return 1;
}
