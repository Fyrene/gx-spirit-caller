#include <nitro/g2.h>
static int check_field_status(void) {
    extern unsigned char data_ov002_022d0f2c[];
    extern char data_ov002_022d1410[], data_ov002_022d11bc[];
    extern void func_ov002_022ab3e4(int *);
    int *mode = (int *)(data_ov002_022d0f2c + 0xd0), oldmode = *mode;
    PcMenu *menu = (void *)data_ov002_022d11bc;
    PcFieldMenu *board = (void *)data_ov002_022d1410;
    u16 previous = board->cursor;
    int oldmask = menu->choice;
    u8 *opts = (u8 *)&gSave + sizeof gSave.playTime, old = *opts;
    int state[21] = {0};
    u16 ctrl, cfg = 0x1c83;
    memcpy(&ctrl, host_io + 0x1008, 2);
    memcpy(host_io + 0x1008, &cfg, 2);
    u16 *map = G2S_GetBG0ScrPtr();
    u8 seen[1460] = {0};
    unsigned count = 0, scrolls = 0;
    *mode = 2;
    board->cursor = 10;
    for (int id = 3999; id < 7040; id++) {
        unsigned index = Card_GetIndex(id);
        if (seen[index])
            continue;
        seen[index] = 1;
        *opts = (old & ~24) | ((count % 4) << 3);
        menu->choice = id;
        func_ov002_022ab3e4(state);
        u16 *row = map + ((count & 2) ? 704 : 0);
        CHECK((u16)state[0] == id && row[0] == 1 && row[32] == 63);
        CHECK(state[7] > 0 && state[7] <= 32);
        if (state[4] > state[7] && scrolls < 8) {
            for (int i = 0; i < (state[7] + 1) * 8; i++)
                func_ov002_022ab3e4(state);
            CHECK(state[6] == 1 && row[0] == 2 && row[32] == 64);
            scrolls++;
        }
        count++;
    }
    CHECK(count == 1460 && scrolls == 8);
    *mode = 0;
    for (int i = 0; i < 8; i++) {
        board->cursor = 24 + i;
        func_ov002_022ab3e4(state);
        CHECK(state[0] < 0 && !state[4] && !state[5] && !state[6]);
    }
    board->cursor = previous;
    menu->choice = oldmask;
    *mode = oldmode;
    *opts = old;
    memcpy(host_io + 0x1008, &ctrl, 2);
    puts("EUR field status: 1460 card names and icons, 8 scrolls and 8 pile labels OK");
    return 0;
}
