#include <nitro/gx_load.h>
#include <stdlib.h>
#include "game/ov022_core.h"

#define MUSIC_GAME_OVER 0x2e        /* JG_GAMEOVER1, a stream of sound_data.sdat */

/* Second step: loads the backgrounds and the letters and makes both screens black. */
int Ov022_LoadGameOverGraphics(void) {
    GameOver *game = &gOv022_GameOver;
    int i;

    Ov022_LoadBackground(FILE_UPPER_BG, LAYER_BG0, 1, gOv022_GameOver.colours[UPPER]);
    Ov022_LoadBackground(FILE_LOWER_BG, LAYER_DB_BG0, 1, gOv022_GameOver.colours[LOWER]);
    PcSpriteData picture = pc_sprite_picture(data_ov022_021ab9a0[FILE_NCGR]);
    PcSpriteData colours = pc_sprite_colors(data_ov022_021ab9a0[FILE_NCLR]);
    GX_LoadOBJ(picture.data, 0, picture.bytes);
    PcScriptSprite main = {0};
    func_02029c80(&main, colours.data, 0, colours.bytes);
    Task_InvokeLocked(picture.file);
    Task_InvokeLocked(colours.file);
    Copy32(OBJ_PALETTE(0), game->letterColours, PALETTE_SIZE);

    game->animationFile = pc_sprite_sequences(data_ov022_021ab9a0[FILE_NANR]).file;
    PcSpriteData cells = pc_sprite_cells(data_ov022_021ab9a0[FILE_NCER]);
    game->cellFile = cells.file;
    for (i = 0; i < MESSAGE_LETTERS; i++) {
        int letter = gOv022_Messages[gSave.language].letters[i];
        if (letter != SPACE) {
            if (!pc_cell_parts(cells, (u16)letter, &game->cells[i])) abort();
        }
    }

    gOv022_GameOver.fadeLength = FRAMES(20);
    gOv022_GameOver.timer = FRAMES(20);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    Sound_PlayMusic(MUSIC_GAME_OVER, 1, 0, -1);
    return 1;
}
