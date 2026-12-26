#include <nitro/mi.h>

#include "game/ov000_story.h"

void Ov000_ClearText(void) {
    StoryWindow *window = &data_ov000_021c75c4;
    int tiles = gOv000_Story.window.textTiles ? window->textTiles : TEXT_TILES;

    MIi_CpuClearFast(0, (char *)Layer_GetTiles(LAYER_DB_BG3) + tiles,
        32 * 6 * TILE_SIZE);
}
