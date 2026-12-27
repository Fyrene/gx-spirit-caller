#include "field_draw.h"
#include "resources.h"
#include "nitro/gx_load.h"
#include <stdlib.h>

extern void *GraphicsFile_GetSpriteTiles(void *);
extern int data_ov002_022cd73c[];
extern const int data_ov002_022ca510[6];

/* 022b005c. The lower screen keeps the selected 1 KiB frame beside
 * the six static buttons. Seven clears the choice without an upload. */
void func_ov002_022b005c(void *buttons, int player, int phase) {
    int *state = buttons;
    if (state[0] != player) {
        state[4] = state[0] < 0 ? 128 : 256;
        state[0] = player;
        state[1] = 7;
    }
    if (state[1] == phase)
        return;
    state[1] = phase;
    if (phase == 7)
        return;
    const char *path =
        player == data_ov002_022cd73c[1] ? "/Duel2D/Phase_player.LZ5bg" : "/Duel2D/Phase_enemy.LZ5bg";
    unsigned char *file = duel_file_load(path, 4, 0);
    unsigned char *tiles = GraphicsFile_GetSpriteTiles(file);
    size_t bytes = duel_block_length(file), start = (size_t)(tiles - file);
    if (start > bytes || (unsigned)phase >= (bytes - start) / 1024)
        abort();
    GXS_LoadOBJ(tiles + 1024 * phase, 0x2c00, 1024);
    duel_free(file);
}
int func_ov002_022b00fc(int *buttons, int x, int y, int mask) {
    (void)buttons;
    unsigned field = pc_field_layout();
    unsigned half = field / 2;
    int base = (half != 0) ? 0 : 0x10;
    if ((field % 2) != 0) {
        if (x <= 0xe8) return -1;
    } else {
        if (x >= 0x18) return -1;
    }
    {
        int i;
        for (i = 0; i < 6; i++) {
            if (mask & (1 << i)) {
                if (y >= base && y < base + 0x14) return i;
            }
            base += data_ov002_022ca510[i];
        }
    }
    return -1;
}
