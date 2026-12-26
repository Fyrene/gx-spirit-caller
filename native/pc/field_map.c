/* EUR 022aab4c. The map output used to overlap an int in the ARM
 * request. Keep its capacity with the host pointer instead. */
#include "graphics.h"
#include "field_draw.h"
#include <nitro/g2.h>
#include <stdio.h>
#include <stdlib.h>

extern void *data_ov002_022cc154[49];
extern char data_ov002_022cc3d8[], data_ov002_022cc3f8[];

void func_ov002_022aab4c(char *self, int value) {
    (void)self;
    u16 buf[24 * 32];
    BackgroundLoad d;
    char name[32];
    u16 *pixels = G2S_GetBG0ScrPtr();
    GraphicsLoad_Init(&d);
    int len;
    if (!value) {
        value = gSharedState.unkb84 % 49;
        len =
            snprintf(name, sizeof name, data_ov002_022cc3d8, (const char *)data_ov002_022cc154[value]);
    } else
        len = snprintf(name, sizeof name, data_ov002_022cc3f8, value);
    if ((unsigned)len >= sizeof name)
        abort();
    d.file = File_Load(name, 4, 0);
    d.layer = 5;
    d.tileOffset = 0x9fc0;
    d.useExtendedPalette = 1;
    d.extendedSlot = 0;
    d.paletteOffset = 0xe00;
    if (!upload_text_map(&d, buf, 24 * 32)) {
        fprintf(stderr, "Unsupported field map %s\n", name);
        abort();
    }
    Task_Invoke(d.file);
    int page = -(int)pc_field_layout();
    int dx = page % 2 * 3, dy = page / 2 * 2;
    for (int row = 6; row < 20; ++row)
        for (int col = 9; col < 26; ++col)
            pixels[dx + col + (row + dy) * 32] = buf[row * 32 + col];
}
