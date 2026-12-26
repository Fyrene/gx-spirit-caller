#include "game/scene2d.h"
#include "duel_video.h"
#include <string.h>
extern unsigned char host_io[8192];
extern unsigned char data_ov002_022d0f2c[];

/* Single-threaded video loop. A callback replacement during dispatch
 * takes effect on the next blank. No pointer is stored at SharedState+4. */
static void (*handler)(void);
/* VBlank_HandleInterrupt counts every display interval, including those
 * elapsed while the game was still updating. Main_RunLoop consumes that
 * count once after the wait. The overlay caps catch-up independently. */
static unsigned elapsed;
void pc_reset_vblank_clock(void) { elapsed = 0; }
void pc_finish_vblank_wait(void) {
    gSharedState.extraFrames = (int)elapsed - 1;
    gSave.playTime += elapsed;
    ++gSharedState.frame;
    elapsed = 0;
}
void VBlank_SetCallback(void (*callback)(void)) { handler = callback; }
void VBlank_ClearCallback(void) { handler = NULL; }
void pc_vblank(void) {
    ++elapsed;
    if (handler)
        handler();
}

void func_ov002_0229a0a4(void) {
    /* BG2/BG3 affine transforms for both screens. The first word doubles
     * as the publication flag. The remaining words survive consumption. */
    for (int i = 0; i < 4; i++) {
        unsigned char *command = data_ov002_022d0f2c + 0x88 + 16 * i;
        unsigned first;
        memcpy(&first, command, 4);
        if (first) {
            memcpy(host_io + (i / 2) * 0x1000 + 0x20 + 16 * (i % 2), command, 16);
            memset(command, 0, 4);
        }
    }
}
