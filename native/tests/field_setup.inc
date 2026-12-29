#include "field_setup.h"
static int check_field_setup(void) {
    extern unsigned char host_io[8192];
    extern char gOv002_AttackIconPath[], gOv002_ActionMenuCursorPath[], gOv002_PhaseBaseGraphicsPath[];
    int local = gOv002_DuelInfo[1];
    for (int side = 0; side < 2; side++) {
        PcFieldMenu field;
        memset(&field, 0xff, sizeof field);
        PcLifeHud life;
        memset(&life, 0xa5, sizeof life);
        PcFieldSequence sequence = {1, 2, 3, 4};
        int buttons[18] = {0}, phase[5] = {0};
        gOv002_DuelInfo[1] = side;
        Ov002_InitDuelStatus((char *)&life);
        CHECK(life.enabled == 1 && life.first == -1 && life.second == 7 && life.unused == 7 &&
              life.mode == -1);
        Ov002_InitDuelBanners(&sequence);
        CHECK(!sequence.state && !sequence.index && !sequence.step && sequence.timer == 4);
        Ov002_InitBoardView(&field);
        CHECK(field.cursor == (0x8000 | 22 | side) && !field.timer && !field.angle &&
              !field.marks.count);
        for (int i = 0; i < 8; i++) {
            unsigned char *slot = (unsigned char *)&field.piles[i / 4][i % 4];
            unsigned short bits;
            memcpy(&bits, slot + 40, 2);
            CHECK(!slot[0] && !slot[42] && !slot[43] && (bits & 63) == ((i / 4) | ((12 + i % 4) << 1)));
        }
        CHECK(!mark_tiles(gOv002_AttackIconPath, 0x9480));
        Ov002_InitPhaseBar(phase);
        CHECK(phase[1] == 7 && !mark_tiles(gOv002_PhaseBaseGraphicsPath, 0x1400));
        Ov002_InitCardInfoGraphics(NULL);
        CHECK((read32(host_io + 0x1008) & 0xffbf) == 0x1c83 && !read32(host_io + 0x1010));
        Ov002_InitActionMenu(buttons);
        CHECK(buttons[11] == -1 && !mark_tiles(gOv002_ActionMenuCursorPath, 0x5880));
        for (int i = 0; i < 3; i++)
            CHECK(buttons[i + 1] == -1 && buttons[i + 7] == -1);
        CHECK(!memcmp(host_palette + 0x6e0, pc_text_palette(), 32));
        PcMenu menu = {.active = 1, .options = 1};
        int untouched = 42;
        menu.entries = menu.ids = menu.scratch = &untouched;
        for (int j = 0; j < 3; j++)
            menu.buttons[j].f0 = menu.buttons[j].state = 1;
        Ov002_InitDialogGraphics(&menu);
        CHECK(!menu.active && !menu.options && !menu.entries && !menu.ids);
        CHECK(menu.scratch == &untouched && untouched == 42);
        for (int j = 0; j < 3; j++)
            CHECK(!menu.buttons[j].f0 && !menu.buttons[j].state);
        CHECK(!memcmp(host_palette + 0x400, pc_text_palette(), 32));
        CHECK(!duel_live_bytes(0) && !duel_live_bytes(2));
    }
    gOv002_DuelInfo[1] = local;
    puts("EUR field initialization: both sides, eight piles, layer 5, controls and life OK");
    return 0;
}
