#include "menu.h"
#include "graphics.h"
#include "nitro/g2.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
extern char data_ov002_022cbc38[], data_ov002_022cbc54[], data_ov002_022cbc70[], data_ov002_022cbc88[];
extern char data_ov002_022cbca4[], data_ov002_022cbcc0[], data_ov002_022cbcdc[], data_ov002_022cbcf8[];
extern char data_ov002_022cbd14[], data_ov002_022cbd30[], data_ov002_022cbd4c[], data_ov002_022cbd68[];
static void upload(const char *path, int layer, int tile, int palette, int x, int y, u16 *output,
                   size_t cells) {
    BackgroundLoad b;
    GraphicsLoad_Init(&b);
    b.file = File_Load(path, 4, 0);
    b.layer = layer;
    b.tileOffset = tile;
    b.paletteOffset = palette;
    b.map = palette < 0 ? -1 : 0;
    b.x = x;
    b.y = y;
    if (palette >= 0) {
        b.useExtendedPalette = 1;
        b.extendedSlot = 7;
    }
    if (output) {
        if (!upload_text_map(&b, output, cells)) {
            fprintf(stderr, "Invalid duel menu map %s (%zu cells)\n", path, cells);
            abort();
        }
    } else
        GraphicsLoad_Run(&b);
    Task_Invoke(b.file);
}
void func_ov002_022a04b0(PcMenu *m, int height) {
    if (m->mode == 11) {
        m->f34 = 22;
        upload(data_ov002_022cbc54, 8, 0xdc40, 7 * 512, 0, 0, NULL, 0);
    } else if (m->mode < 0) {
        m->f34 = 21;
        upload(data_ov002_022cbc70, 8, 0x1040, 6 * 512, 0, 0, NULL, 0);
    } else {
        int ritual = m->mode == 32;
        upload(ritual ? data_ov002_022cbc38 : data_ov002_022cbc88, 8, 0xdc40, (ritual ? 2 : 3) * 512, 0,
               0, m->icons, 96);
        u16 *map = G2S_GetBG3ScrPtr();
        if (ritual) {
            m->f34 = 2;
            memcpy(map, m->icons, 128);
            return;
        }
        if (height > 32)
            abort();
        m->f34 = height;
        memcpy(map, m->icons, 64);
        int i = 1;
        for (; i < height - 1; i++)
            memcpy(map + 32 * i, m->icons + 32, 64);
        memcpy(map + 32 * i, m->icons + 64, 64);
    }
}
static void icons(PcMenu *m, const char *normal, const char *dim, int alternate, int types) {
    if ((unsigned)m->row > 18)
        abort();
    int tile = m->row * 26 + 1;
    u16 *map = G2S_GetBG2ScrPtr() + m->row * 32;
    memset(map, 0, (18 - m->row) * 64);
    upload(normal, 7, tile * 64, -1, 0, 0, NULL, 0);
    upload(dim, 7, (tile + alternate) * 64, -1, 0, 0, NULL, 0);
    for (int i = 0; i < (types ? 20 : 6); i++) {
        int bit = types ? i + 1 : i + 17;
        int value = (tile + ((m->bits >> bit) & 1 ? 0 : alternate)) | 0x2000;
        u16 *p = map + (types ? 6 + i / 10 * 64 + i % 10 * 2 : 7 + i * 3);
        p[0] = value;
        p[1] = value + 1;
        p[32] = value + 2;
        p[33] = value + 3;
        tile += 4;
    }
}
void func_ov002_022a07f4(PcMenu *m) { icons(m, data_ov002_022cbcdc, data_ov002_022cbcf8, 92, 1); }
void func_ov002_022a096c(PcMenu *m) { icons(m, data_ov002_022cbd14, data_ov002_022cbd30, 36, 0); }
void func_ov002_022a0ac4(PcMenu *m) { icons(m, data_ov002_022cbd4c, data_ov002_022cbd68, 24, 0); }
void func_ov002_022a0654(PcMenu *m) {
    if ((unsigned)m->row > 28)
        abort();
    upload(data_ov002_022cbca4, 8, 0xa040, 0x800, 4, m->row, NULL, 0);
    upload(data_ov002_022cbcc0, 8, 0xb840, 0x800, 0, 0, m->icons, 128);
    u16 *map = G2S_GetBG3ScrPtr();
    for (int i = 0; i < 7; i++)
        if (m->bits & (1u << i))
            for (int y = 0; y < 4; y++)
                for (int x = 0; x < 4; x++)
                    map[32 * (m->row + y) + 4 + 4 * i + x] = 0x42e1 + 4 * i + x + y * 24;
}

extern char data_ov002_022cbd84[], data_ov002_022cbda0[];
void func_ov002_022a0d10(PcMenu *m, int count) {
    upload(data_ov002_022cbd84, 8, 0xc440, 0x600, 0, 0, m->icons, 96);
    BackgroundLoad b;
    GraphicsLoad_Init(&b);
    b.file = File_Load(data_ov002_022cbda0, 4, 0);
    b.layer = 9;
    b.tileOffset = 0xc980;
    b.paletteOffset = -1;
    GraphicsLoad_Run(&b);
    Task_Invoke(b.file);
    if ((unsigned)m->row > 28 || count > 28 - m->row)
        abort();
    u16 *map = G2S_GetBG3ScrPtr() + 32 * (m->row + 2);
    memcpy(map, m->icons, 64);
    int i = 0;
    for (; i < count; i++)
        memcpy(map + (i + 1) * 32, m->icons + 32, 64);
    memcpy(map + (i + 1) * 32, m->icons + 64, 64);
}
