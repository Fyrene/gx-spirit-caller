#include "game/ov022_core.h"

GameOver gOv022_GameOver;
/* EUR table 021ab9a0. The third entry is empty. */
char *gOv022_GameOverFilePaths[FILES] = {
    [FILE_UPPER_BG] = "/Gameover/game_over_ue.LZ5bg",
    [FILE_LOWER_BG] = "/Gameover/game_over_shita.LZ5bg",
    [FILE_NCGR] = "/Gameover/game_over01.LZncgr",
    [FILE_NCLR] = "/Gameover/game_over01.LZnclr",
    [FILE_NANR] = "/Gameover/game_over01.LZnanr",
    [FILE_NCER] = "/Gameover/game_over01.LZncer"
};

/* One contiguous Message table. EUR has a second symbol at byte 26,
 * the length of entry zero, not a separate array. */
const Message gOv022_Messages[LANGUAGES] = {
    {{0, 1, 2, 3, SPACE, 4, 5, 6, 7, SPACE, SPACE, SPACE, SPACE}, 9},
    {{0, 1, 2, 3, SPACE, 4, 5, 6, 7, SPACE, SPACE, SPACE, SPACE}, 9},
    {{0, 1, 2, 3, SPACE, 4, 5, 6, 7, SPACE, SPACE, SPACE, SPACE}, 9},
    {{0, 1, 2, 3, SPACE, 4, 5, 6, 7, SPACE, SPACE, SPACE, SPACE}, 9},
    {{8, 9, 10, 11, SPACE, 12, 13, 14, 15, 16, 17, 18, SPACE}, 12},
    {{19, 20, 21, SPACE, 22, 23, 24, SPACE, 25, 26, 27, 28, 29}, 13},
};
