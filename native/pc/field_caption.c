#include "font.h"
#include "field_draw.h"
#include "dialog_text.h"
#include <nitro/g2.h>
#include <string.h>

extern char *Card_GetName(int);
extern char gOv002_CardTypeIconPath[];
extern void *GraphicsFile_GetBackgroundTiles(void *);
extern void Vram_LoadSubBg0Tiles(void *, int, unsigned);
extern int gOv002_DuelInfo[];
extern int Ov002_GetPileCount(int, int);

/* EUR 022aaf38. File_Load returns the same native handle as the
 * attribute and icon loaders, including when allocated above 4 GB. */
void Ov002_LoadCardTypeIcon(void *arg, int type) {
    int *cache = arg;
    if (!type || cache[2] == type)
        return;
    cache[2] = type;
    void *file = File_Load(gOv002_CardTypeIconPath, 4, 0);
    char *tiles = GraphicsFile_GetBackgroundTiles(file);
    Vram_LoadSubBg0Tiles(tiles + (type - 1) * 256, 0x1f40, 256);
    Memory_Free(file);
}
static u16 *caption_map(void) { return G2S_GetBG0ScrPtr() + ((pc_field_layout() & 2) ? 22 * 32 : 0); }
static void caption_tiles(int offset) {
    u16 *dst = caption_map();
    for (int y = 0; y < 2; y++)
        for (int x = 0; x < 32; x++)
            *dst++ = offset + 1 + 62 * y + x;
}
static void draw_caption(int *self, char *text, int colour) {
    char *base = Vram_GetBankBaseCD();
    Text_InitArea(&gTextState, 62, 2);
    memset(base + 64, 0, 0x1f00);
    if (colour >= 0)
        Text_SetOwnColours(&gTextState, colour, 0);
    Text_Draw8bppWithPalette(&gTextState, text, base + 64, 1, 3, 12);
    caption_tiles(0);
    self[4] = colour < 0 ? 0 : (gTextState.x + 7) / 8;
    self[5] = self[6] = 0;
}
/* EUR 022ab0a4. The low half is a card number, never a string address. */
void Ov002_DrawCardInfoName(int *self, unsigned value) {
    if (value && value != (unsigned)self[0]) {
        self[0] = value;
        draw_caption(self, Card_GetName(value & 65535), 15 - (int)(value >> 16));
    } else if (value) {
        self[5] = (self[5] + 1) % (self[4] * 8 + 96);
        int offset = self[5] / 8 - self[7], limit = self[4] - self[7];
        if (offset <= limit)
            limit = offset;
        if (limit <= 0)
            limit = 0;
        if (self[6] == limit)
            return;
        self[6] = limit;
        caption_tiles(limit);
    } else {
        self[0] = 0;
        memset(caption_map(), 0, 128);
    }
}
/* EUR 022ab294 */
typedef struct {
    unsigned short player : 1, type : 5, sub : 8, rest : 2;
} Input;
void Ov002_DrawPileInfo(int *self, Input *input) {
    int other = input->player == (gOv002_DuelInfo[1] ^ 1);
    int index = (input->type - 12) * 2 + other;
    int key = index + 10 + ((Ov002_GetPileCount(input->player, input->type) & 255) << 8);
    if (*self == -key)
        return;
    *self = -key;
    draw_caption(self, DialogText_Get(index + 0x246), -1);
}
