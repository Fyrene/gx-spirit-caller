#include "menu/menu.h"
extern unsigned short data_ov002_022ce088[];
static int check_menu_owner(void) {
    PcMenu *menu = pc_menu_state();
    PcSliderState *slider = pc_menu_slider(menu);
    PcMenu saved = *menu;
    PcSliderState old = *slider;
    int cards[] = {4, 5}, ids[] = {4007, 4009};
    *menu = (PcMenu){.mode = -75, .entries = cards, .ids = ids, .options = 2};
    menu->icons[127] = 0x55aa;
    REQUIRE(func_ov002_022abf88(menu, 1) == 4009 && !func_ov002_022abfc0(menu, 1) &&
            !func_ov002_022abff4(menu, 1));
    u16 previous = data_ov002_022ce088[5];
    data_ov002_022ce088[5] = 0x9901;
    REQUIRE(func_ov002_022ac028(menu, 1) == 0x99);
    data_ov002_022ce088[5] = previous;
    menu->mode = 5;
    menu->row = 2;
    PcMenuPoint point;
    func_ov002_022a2a40(&point, menu, 12);
    REQUIRE(point.x == 88 && point.y == 40);
    *slider = (PcSliderState){
        .x = 32, .y = 41, .mode = 3, .value = 8, .offset = 24, .max = 144, .selected = -1, .active = 1};
    for (int screen = 0; screen < 2; screen++) {
        if (screen) {
            slider->mode = 1;
            slider->position = 1;
            slider->end = 18;
        }
        void *manager = data_ov002_022d0f98;
        NNS_G2dInitOamManagerModule();
        REQUIRE(NNS_G2dGetNewOamManagerInstance(manager, 0, 128, 0, 2, screen));
        pc_draw_menu_slider(menu);
        NNS_G2dApplyOamManagerToHW(manager);
        const unsigned positions[] = {64, 32, 200};
        const unsigned tiles[] = {0x11200, 0x11600, 0x11a00};
        for (unsigned i = 0; i < 3; i++) {
            u16 words[3];
            memcpy(words, host_oam + 1024 * screen + 8 * i, sizeof words);
            REQUIRE(words[0] == (0x6400 | 44) && words[1] == (0x8000 | positions[i]));
            REQUIRE(words[2] == (0x5000 | (tiles[i] / 128)));
        }
        REQUIRE(menu->icons[127] == 0x55aa && menu->options == 2 && menu->ids == ids);
    }
    *slider = old;
    *menu = saved;
    puts("EUR x64 menu arrays, output coordinates and virtual slider drawing on two engines OK");
    return 0;
}
