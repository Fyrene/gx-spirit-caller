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
    Ov002_DrawDialogText(&menu, (uintptr_t)sample);
    CHECK(menu.row == 3 && G2S_GetBG2ScrPtr()[35] == 1);
    unsigned char *base = G2S_GetBG2CharPtr();
    unsigned char tiles[0x7500];
    for (int id = 0x246; id <= 0x252; id++) {
        Ov002_DrawDialogText(&menu, id);
        int row = menu.row;
        memcpy(tiles, base + 64, sizeof tiles);
        Ov002_DrawDialogText(&menu, (uintptr_t)DialogText_Get(id));
        CHECK(row == menu.row && row >= 3 && !memcmp(tiles, base + 64, sizeof tiles));
    }
    menu.mode = -1;
    Ov002_DrawDialogText(&menu, 0x246);
    CHECK(G2S_GetBG2ScrPtr()[35] == 2);
    PcListState prev = gOv002_CardList;
    gOv002_CardList = (PcListState){.count = 2};
    unsigned *a = Ov002_GetListCard(0), *b = Ov002_GetListCard(1);
    unsigned sa = *a, sb = *b;
    *a = 0x246;
    *b = 0x247;
    menu.mode = 3;
    menu.count = 2;
    menu.row = 4;
    int lines = Ov002_MeasureLongestReply(&menu);
    CHECK(lines >= 0 && lines < 16);
    Ov002_DrawReplyFrame(&menu, lines);
    CHECK(!memcmp(menu.icons, G2S_GetBG3ScrPtr() + 6 * 32, 64));
    CHECK(!memcmp(menu.icons + 64, G2S_GetBG3ScrPtr() + (7 + lines) * 32, 64));
    Ov002_DrawDialogChoice(&menu, 0);
    CHECK(G2S_GetBG2ScrPtr()[6 * 32 + 4] == 105);
    *b |= 1u << 14;
    Ov002_DrawDialogChoice(&menu, 1);
    CHECK(G2S_GetBG2ScrPtr()[6 * 32 + 4] == 105);
    menu.mode = 12;
    Ov002_DrawDialogChoice(&menu, 3);
    CHECK(G2S_GetBG2ScrPtr()[4 * 32 + 46] == 0x2281);
    CHECK(G2S_GetBG2ScrPtr()[4 * 32 + 79] == 0x2284);
    menu.mode = 5;
    Ov002_DrawDialogChoice(&menu, 1);
    CHECK(G2S_GetBG2ScrPtr()[8 * 32 + 3] == 289);
    menu.mode = 6;
    Ov002_DrawDialogChoice(&menu, 1);
    CHECK(G2S_GetBG2ScrPtr()[6 * 32 + 3] == 177);
    CHECK(!check_menu_list());
    CHECK(!check_result());
    CHECK(!check_open_menu());
    CHECK(!check_menu_update());
    CHECK(!check_actions());
    *a = sa;
    *b = sb;
    gOv002_CardList = prev;
    memcpy(host_io + 4096, old, 32);
    puts("EUR headings: 13 French message IDs vs pointers, list and choice panel OK");
    return 0;
}
