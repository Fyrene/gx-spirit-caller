extern u16 FX_Atan2Idx(int, int);
static int check_arrow(void) {
    CHECK(FX_Atan2Idx(1, 2) == 4836 && FX_Atan2Idx(-1, 2) == 65536 - 4836);
    CHECK(FX_Atan2Idx(1, -1) == 0x6000 && FX_Atan2Idx(0, -1) == 0x8000);
    PcFieldMenu menu = {0};
    int old = data_ov002_022cd73c[1];
    data_ov002_022cd73c[1] = 0;
    Ov002Slot saved[2][5];
    for (int i = 0; i < 2; i++) {
        memcpy(saved[i], data_ov002_022cf16c.players[i].slots, sizeof saved[i]);
        memset(data_ov002_022cf16c.players[i].slots, 0, sizeof saved[i]);
    }
    for (int side = 0; side < 2; side++) {
        menu.player = side;
        menu.slot = 2;
        menu.unk630 = side ^ 1;
        menu.unk634 = 2;
        menu.cursor = (side ^ 1) | (2 << 1);
        BoardPoint start, end;
        func_ov002_022a6e04(&start, (char *)&menu, side, 2, 0);
        func_ov002_022a6e04(&end, (char *)&menu, side ^ 1, 2, 0);
        CHECK(start.x == end.x && start.y != end.y);
        for (int t = 0; t <= 256; t += 64) {
            menu.phase = t == 0 ? 3 : 4;
            menu.ticks = t;
            NNS_G2dInitOamManagerModule();
            CHECK(NNS_G2dGetNewOamManagerInstance(data_ov002_022d0f98, 0, 128, 0, 32, 1));
            func_ov002_022a9144(&menu);
            NNS_G2dApplyOamManagerToHW(data_ov002_022d0f98);
            const u8 *obj = host_oam + 1024;
            CHECK(obj[4] == 0x31 && obj[5] == 0x15);
            CHECK((read32(obj) >> 16 & 511) == (unsigned)(start.x - 16 - side));
            int y = start.y - 16 - side;
            if (t > 128) {
                y += (end.y - start.y) * (t - 128) / 128;
                CHECK(obj[12] == 0x39 && obj[13] == 0x15 && obj[8] == start.y - 16 - side);
            }
            CHECK(obj[0] == y);
        }
        menu.ticks = 256;
        menu.unk634 = 0;
        func_ov002_022a6e04(&end, (char *)&menu, side ^ 1, 0, 0);
        CHECK(start.x != end.x && start.y != end.y);
        data_ov002_022cf16c.players[side].slots[1].card.id = 4007;
        menu.second = 2;
        NNS_G2dInitOamManagerModule();
        CHECK(NNS_G2dGetNewOamManagerInstance(data_ov002_022d0f98, 0, 128, 0, 32, 1));
        func_ov002_022a9144(&menu);
        NNS_G2dApplyOamManagerToHW(data_ov002_022d0f98);
        const u8 *obj = host_oam + 1024;
        CHECK((read32(obj) >> 16 & 511) == (unsigned)(end.x - 16 - (end.x > start.x)));
        CHECK(obj[0] == end.y - 16 - (end.y > start.y));
        CHECK(obj[20] == 0x29 && obj[21] == 0x15);
        CHECK(obj[14] || obj[15]);
        data_ov002_022cf16c.players[side].slots[1].card.id = 0;
    }
    for (int i = 0; i < 2; i++)
        memcpy(data_ov002_022cf16c.players[i].slots, saved[i], sizeof saved[i]);
    data_ov002_022cd73c[1] = old;
    return 0;
}
