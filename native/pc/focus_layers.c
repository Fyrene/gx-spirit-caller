/* Display setup in 022b5180. 04000060 is DISP3DCNT, not sound. */
#include "card_focus.h"
#include <nitro/g3.h>
#include <nitro/gx.h>
#include <stdint.h>
#include <string.h>
extern unsigned char host_io[8192];
extern int Vram_ResetBgBanks(void);

void pc_prepare_focus_layers(void) {
    Vram_ResetBgBanks();
    GX_SetBankForBG(0x60);
    GX_SetGraphicsMode(1, 0, 1);
    G3X_InitMtxStack();
    uint16_t control;
    memcpy(&control, host_io + 0x60, 2);
    control = (control & 0xcffd) | 0x10;
    memcpy(host_io + 0x60, &control, 2);
    G3X_SetClearColor(0, 31, 0x7fff, 63, 0);
    uint32_t viewport = 0xbfff0000;
    memcpy(host_io + 0x580, &viewport, 4);
    memset(host_io + 0x44c, 0, 4);
    for (unsigned i = 0; i < 2; i++) {
        unsigned char *bg = host_io + 12 + 2 * i;
        bg[0] &= 0x40;
        bg[1] = 14 + i;
    }
}
