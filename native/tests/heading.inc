#include "dialog_text.h"
#include "card_list.h"
#include "actions.inc"
#include "menu_open.inc"
#include "menu_result.inc"
#include "menu_list.inc"
static int check_heading(void) {
    PcMenu menu = {0};
    u8 old[32];
    memcpy(old, host_io + 4096, 32);
    GXS_SetGraphicsMode(0);
    u16 cfg[2] = {0x1e90, 0x1f90};
    memcpy(host_io + 4096 + 12, cfg, 4);
    char plain[32];
    pc_menu_plain_text(plain, sizeof plain, "@1A@5B@9C");
    CHECK(!strcmp(plain, "ABC"));
    char sample[] = "@3A";
    func_ov002_022a0e60(&menu, (uintptr_t)sample);
    CHECK(menu.row == 3 && G2S_GetBG2ScrPtr()[35] == 1);
    unsigned char *base = G2S_GetBG2CharPtr();
    unsigned char tiles[0x7500];
    for (int id = 0x246; id <= 0x252; id++) {
        func_ov002_022a0e60(&menu, id);
        int row = menu.row;
        memcpy(tiles, base + 64, sizeof tiles);
        func_ov002_022a0e60(&menu, (uintptr_t)DialogText_Get(id));
        CHECK(row == menu.row && row >= 3 && !memcmp(tiles, base + 64, sizeof tiles));
    }
    menu.mode = -1;
    func_ov002_022a0e60(&menu, 0x246);
    CHECK(G2S_GetBG2ScrPtr()[35] == 2);
    PcListState prev = data_ov002_022cdc78;
    data_ov002_022cdc78 = (PcListState){.count = 2};
    unsigned *a = func_ov002_021afb90(0), *b = func_ov002_021afb90(1);
    unsigned sa = *a, sb = *b;
    *a = 0x246;
    *b = 0x247;
    menu.mode = 3;
    menu.count = 2;
    menu.row = 4;
    int lines = func_ov002_022a0c1c(&menu);
    CHECK(lines >= 0 && lines < 16);
    func_ov002_022a0d10(&menu, lines);
    CHECK(!memcmp(menu.icons, G2S_GetBG3ScrPtr() + 6 * 32, 64));
    CHECK(!memcmp(menu.icons + 64, G2S_GetBG3ScrPtr() + (7 + lines) * 32, 64));
    func_ov002_022a10fc(&menu, 0);
    CHECK(G2S_GetBG2ScrPtr()[6 * 32 + 4] == 105);
    *b |= 1u << 14;
    func_ov002_022a10fc(&menu, 1);
    CHECK(G2S_GetBG2ScrPtr()[6 * 32 + 4] == 105);
    menu.mode = 12;
    func_ov002_022a10fc(&menu, 3);
    CHECK(G2S_GetBG2ScrPtr()[4 * 32 + 46] == 0x2281);
    CHECK(G2S_GetBG2ScrPtr()[4 * 32 + 79] == 0x2284);
    menu.mode = 5;
    func_ov002_022a10fc(&menu, 1);
    CHECK(G2S_GetBG2ScrPtr()[8 * 32 + 3] == 289);
    menu.mode = 6;
    func_ov002_022a10fc(&menu, 1);
    CHECK(G2S_GetBG2ScrPtr()[6 * 32 + 3] == 177);
    CHECK(!check_menu_list());
    CHECK(!check_result());
    CHECK(!check_open_menu());
    CHECK(!check_menu_update());
    CHECK(!check_actions());
    *a = sa;
    *b = sb;
    data_ov002_022cdc78 = prev;
    memcpy(host_io + 4096, old, 32);
    puts("EUR headings: 13 French message IDs vs pointers, list and choice panel OK");
    return 0;
}
