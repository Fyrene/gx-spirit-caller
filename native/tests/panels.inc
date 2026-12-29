#include "nitro/g2.h"
static int check_panels(void) {
    PcMenu menu = {0};
    unsigned char saved[32];
    memcpy(saved, host_io + 4096, 32);
    GXS_SetGraphicsMode(0);
    unsigned short ctrl[2] = {0x1e90, 0x1f90};
    memcpy(host_io + 4096 + 12, ctrl, 4);
    u16 *map = G2S_GetBG3ScrPtr();
    for (int h = 4; h <= 22; h++) {
        Ov002_DrawDialogFrame(&menu, h);
        CHECK(menu.f34 == h && !memcmp(menu.icons, map, 64) &&
              !memcmp(menu.icons + 64, map + 32 * (h - 1), 64));
        for (int i = 1; i < h - 1; i++)
            CHECK(!memcmp(menu.icons + 32, map + 32 * i, 64));
    }
    menu.mode = 32;
    Ov002_DrawDialogFrame(&menu, 7);
    CHECK(menu.f34 == 2 && !memcmp(menu.icons, map, 128));
    menu.mode = 11;
    Ov002_DrawDialogFrame(&menu, 0);
    CHECK(menu.f34 == 22);
    menu.mode = -1;
    Ov002_DrawDialogFrame(&menu, 0);
    CHECK(menu.f34 == 21);
    for (int i = 0; i < 18; i++) {
        PcMenuButton b;
        int offset = i >= 16 ? 0xac40 : 0xa040;
        Ov002_InitDialogButton(&b, 7, 5, i, offset, 21);
        CHECK(b.f0 && !b.state && b.kind == i && b.value == 21);
        u16 *tile = (i >= 16 ? G2S_GetBG2ScrPtr() : G2S_GetBG3ScrPtr()) + 167;
        *tile = 0xffff;
        Ov002_DrawDialogButton(&b);
        CHECK(i == 15 ? *tile == 0xffff : (*tile & 1023) == offset / 64);
    }
    menu.row = 4;
    for (int enabled = 0; enabled < 2; enabled++) {
        menu.bits = enabled ? ~0u : 0;
        u16 *dest = G2S_GetBG2ScrPtr() + 128;
        Ov002_DrawTypeChoices(&menu);
        CHECK(dest[6] == 0x2000 + 105 + (enabled ? 0 : 92));
        CHECK(dest[64 + 32 + 25] == 0x2000 + 105 + 79 + (enabled ? 0 : 92));
        Ov002_DrawAttributeChoices(&menu);
        CHECK(dest[7] == 0x2000 + 105 + (enabled ? 0 : 36));
        Ov002_DrawDieFaceChoices(&menu);
        CHECK(dest[7] == 0x2000 + 105 + (enabled ? 0 : 24));
    }
    for (int i = 0; i < 7; ++i) {
        menu.bits = 1u << i;
        memset(menu.icons, 0xff, sizeof menu.icons);
        Ov002_DrawPhaseChoices(&menu);
        for (int y = 0; y < 4; ++y) {
            for (int x = 0; x < 24; ++x)
                CHECK(menu.icons[y * 32 + x] == 0x42e1 + y * 24 + x);
            CHECK(menu.icons[y * 32 + 24] == 0xffff);
            for (int x = 0; x < 4; ++x)
                CHECK(map[(menu.row + y) * 32 + 4 + i * 4 + x] == 0x42e1 + y * 24 + i * 4 + x);
        }
    }
    GraphicsLoadRequest b = {.layer = 7, .file = File_Load("duel2d/type_icons.LZ5bg", 4, 0)};
    CHECK(!pc_graphics_load(&b, NULL));
    Memory_Free(b.file);
    memcpy(host_io + 4096, saved, 32);
    CHECK(!duel_live_bytes(0));
    puts("EUR menu: 19 frame heights, ritual/result/list, 18 buttons and three icon sets OK");
    return 0;
}
