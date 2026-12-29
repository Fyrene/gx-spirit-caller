#include "menu/actions.h"
static int check_actions(void) {
    extern unsigned char gOv002_DuelScene[];
    extern char gOv002_BoardView[];
    unsigned char *options = (u8 *)&gSave + sizeof gSave.playTime;
    unsigned char saved = *options;
    int *state = (int *)(gOv002_DuelScene + 0xd0), old = *state;
    PcFieldMenu *field = (PcFieldMenu *)gOv002_BoardView;
    u16 cursor = field->cursor;
    field->cursor = 0;
    int side = gOv002_DuelInfo[1];
    gOv002_DuelInfo[1] = 0;
    PcActions s = {.keys = {-1, -1, -1}, .entries = {0, 1, 2}, .count = 3, .selected = 1, .pressed = 1};
    for (int layout = 0; layout < 4; layout++) {
        *options = (saved & ~24) | (layout << 3);
        s.preference = layout;
        NNS_G2dInitOamManagerModule();
        CHECK(NNS_G2dGetNewOamManagerInstance(gOv002_BoardOamManager, 0, 128, 0, 32, 1));
        Ov002_DrawActionMenu(&s);
        NNS_G2dApplyOamManagerToHW(gOv002_BoardOamManager);
        u16 attr[8];
        memcpy(attr, host_oam + 1024, sizeof attr);
        CHECK((attr[0] & 255) == 171 - 16 * (layout / 2) && (attr[1] & 511) == 231 * (layout & 1));
        CHECK((attr[4] & 255) == 150 - 16 * (layout / 2));
        CHECK(attr[2] == 0x2400 + 0x6f80 / 128 + (layout == 2) * 8);
        CHECK(attr[6] == 0x2400 + 0x7780 / 128 + (layout == 3) * 8);
    }
    CHECK(s.age[0] == 4 && s.age[1] == 4 && s.age[2] == 4);
    s.active = 1;
    s.delay = 1;
    s.shrink = 8;
    *state = 1;
    for (int i = 0; i < 9; i++) {
        NNS_G2dResetOamManagerBuffer(gOv002_BoardOamManager);
        Ov002_DrawActionMenu(&s);
        CHECK(s.delay == 0 && s.width > 0 && s.shrink == (i < 8 ? 7 - i : 0));
        for (int j = 0; j < 3; j++)
            CHECK(s.keys[j] == j && !s.age[j]);
    }
    for (int i = 3; i < 11; i++) {
        s.age[2] = 10;
        CHECK(Ov002_AcquireActionButtonTiles(&s, i) == 0x5080);
        CHECK(s.keys[2] == i && !s.age[2]);
        CHECK(Ov002_AcquireActionButtonTiles(&s, i) == 0x5080);
    }
    *state = 0;
    NNS_G2dResetOamManagerBuffer(gOv002_BoardOamManager);
    Ov002_DrawActionMenu(&s);
    NNS_G2dApplyOamManagerToHW(gOv002_BoardOamManager);
    for (int i = 0; i < 3; i++) {
        u16 tile;
        memcpy(&tile, host_oam + 1024 + 8 * i + 4, 2);
        CHECK(tile == 0x6000 + 0x3b00 / 128 + i);
    }
    *state = old;
    *options = saved;
    field->cursor = cursor;
    gOv002_DuelInfo[1] = side;
    puts("EUR action strip: 4 layouts, 11 assets, 9 zoom frames and compact mode OK");
    return 0;
}
