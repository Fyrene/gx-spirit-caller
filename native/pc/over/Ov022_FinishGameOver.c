#include "game/ov022_core.h"

/* Last step: stops the sounds, frees the files and ends the calls of Ov022_VBlank. */
int Ov022_FinishGameOver(void) {
    GameOver *game = &gOv022_GameOver;

    Sound_FadeOut(SOUND_GROUP(0), 0);
    Sound_FadeOut(SOUND_GROUP(3), 0);
    if (gOv022_GameOver.animationFile != 0) {
        Task_Invoke(game->animationFile);
        game->animationFile = 0;
    }
    if (game->cellFile != 0) {
        Task_Invoke(game->cellFile);
        game->cellFile = 0;
    }
    VBlank_ClearCallback();
    /* Both pools survive the overlay on PC. Release them before the logo
     * scene creates its own pair, including on interrupted playback. */
    SpriteList_Free(ENGINE_MAIN);
    SpriteList_Free(ENGINE_SUB);
    return 1;
}
