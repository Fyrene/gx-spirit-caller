/* Layer_GetMap and Layer_GetTiles return addresses, not ARM words.
 * The video backend owns the two independent sprite banks. */
#include "nitro/g2.h"
#include <stddef.h>
extern unsigned char host_obj_tiles[2][0x40000];

void *func_0201d4b4(int layer)
{
    switch (layer) {
    case 0: return G2_GetBG0ScrPtr();
    case 1: return G2_GetBG1ScrPtr();
    case 2: return G2_GetBG2ScrPtr();
    case 3: return G2_GetBG3ScrPtr();
    case 5: return G2S_GetBG0ScrPtr();
    case 6: return G2S_GetBG1ScrPtr();
    case 7: return G2S_GetBG2ScrPtr();
    case 8: return G2S_GetBG3ScrPtr();
    default: return NULL;
    }
}

void *func_0201d530(int layer)
{
    switch (layer) {
    case 0: return G2_GetBG0CharPtr();
    case 1: return G2_GetBG1CharPtr();
    case 2: return G2_GetBG2CharPtr();
    case 3: return G2_GetBG3CharPtr();
    case 4: return host_obj_tiles[0];
    case 5: return Vram_GetBankBaseCD();
    case 6: return Vram_GetBankBaseE();
    case 7: return G2S_GetBG2CharPtr();
    case 8: return G2S_GetBG3CharPtr();
    case 9: return host_obj_tiles[1];
    default: return NULL;
    }
}
