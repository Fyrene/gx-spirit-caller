extern u8 data_ov002_022d0f7c[];
extern int data_02102aa0;
extern int Link_GetSignalStrength(void);
static int begin_hud(void) {
    NNS_G2dInitOamManagerModule();
    CHECK(NNS_G2dGetNewOamManagerInstance(data_ov002_022d0f7c, 0, 128, 0, 32, 0));
    return 0;
}
static int check_life_draw(void) {
    CHECK(!Link_GetSignalStrength());
    int old = data_ov002_022cd73c[1], type = gSharedState.duelType;
    u32 turn = data_ov002_022cf16c.turnCount, seed = data_02102aa0;
    data_ov002_022cd73c[1] = 0;
    gSharedState.duelType = 0;
    PcLifeHud hud = {.enabled = 1,
                     .visible = 1,
                     .progress = 4,
                     .first = 0,
                     .slide = {128},
                     .life = {8000, 7500},
                     .change = {-500, 250},
                     .scale = 128};
    CHECK(!begin_hud());
    func_ov002_022b50a4(&hud);
    NNS_G2dApplyOamManagerToHW(data_ov002_022d0f7c);
    CHECK((u32)data_02102aa0 == seed);
    CHECK(read32(host_oam) == 0x8050a430);
    CHECK(host_oam[4] == 0x3c && host_oam[5] == 2 && host_oam[3 * 8 + 4] == 0xdc);
    CHECK(host_oam[7 * 8 + 4] == 0xec && host_io[0x52] == 16 && !host_io[0x53]);
    for (int ended = 0; ended <= 100; ended++) {
        CHECK(!begin_hud());
        data_ov002_022cf16c.turnCount = ended;
        hud.slide[0] = ended & 1 ? 129 : 128;
        func_ov002_022b4588(&hud);
        NNS_G2dApplyOamManagerToHW(data_ov002_022d0f7c);
        int shown = ended < 99 ? ended + 1 : 99;
        CHECK(host_oam[20] == 0x20 + 2 * (shown % 10));
        if (shown >= 10)
            CHECK(host_oam[28] == 0x20 + 2 * (shown / 10));
        CHECK(read32(host_palette + 0x3fc) == ((ended & 1) ? 0x459e3519u : 0x7a6e69c9u));
    }
    hud.scale = 200;
    u32 expected = seed;
    for (int mode = 0; mode <= 5; mode++) {
        hud.mode = mode;
        CHECK(!begin_hud());
        func_ov002_022b50a4(&hud);
        NNS_G2dApplyOamManagerToHW(data_ov002_022d0f7c);
        int calls[] = {0, 2, 4, 0, 2, 0};
        for (int i = 0; i < calls[mode]; i++)
            expected = expected * 1103515245u + 12345u;
        CHECK((u32)data_02102aa0 == expected);
        if (mode == 1)
            CHECK(host_oam[1] == 0xa7);
    }
    hud.countdown = 2;
    for (int tick = 2; tick <= 66; tick += 2) {
        CHECK(!begin_hud());
        func_ov002_022b4df0(&hud);
        NNS_G2dApplyOamManagerToHW(data_ov002_022d0f7c);
        CHECK(hud.countdown == tick + 2 && host_io[0x40] == 255 && host_io[0x41] == 1);
        if (tick < 48)
            CHECK(host_io[0x44] == 124 && host_io[0x45] == 68);
        else {
            int half = tick >= 64 ? 32 : (tick - 48) * 2;
            CHECK(host_io[0x44] == 96 + half && host_io[0x45] == 96 - half && host_io[0x54] == 12);
        }
        CHECK(host_oam[0] == (u8)(68 - (tick < 32 ? (32 - tick) * 124 / 32 : 0)));
    }
    data_ov002_022cd73c[1] = old;
    gSharedState.duelType = type;
    data_ov002_022cf16c.turnCount = turn;
    data_02102aa0 = (int)seed;
    puts("EUR life HUD: both sides, 101 turn counters, six change modes, 33 window states OK");
    return 0;
}
static int check_hud_turn(void) {
    extern int func_ov002_021b1cf0(void), func_ov002_021ca6f8(int);
    extern u32 data_ov002_022cdc68;
    extern int data_ov002_022cd744[], data_ov002_022ce950[];
    int old = data_ov002_022cd73c[1];
    Ov002Duel *duel = &data_ov002_022cf16c;
    Ov002Duel saved = *duel;
    u32 flags = data_ov002_022cdc68;
    CHECK(!data_ov002_022ce950[0x80c / 4] && !data_ov002_022ce950[0x808 / 4]);
    for (int side = 0; side < 2; side++) {
        int previous = data_ov002_022cd744[side];
        data_ov002_022cd73c[1] = side ^ 1;
        duel->turnPlayer = side;
        data_ov002_022cd744[side] = 2;
        for (int linked = 0; linked <= 1; linked++) {
            duel->linked = linked;
            for (int counter = -8; counter < 8; counter++) {
                data_ov002_022cdc68 = ((unsigned)counter & 15) << 15;
                CHECK(func_ov002_021b1cf0() == (counter + linked > 0));
                CHECK(func_ov002_021ca6f8(side) == (counter + linked > 0));
                data_ov002_022cdc68 |= 1;
                CHECK(!func_ov002_021ca6f8(side));
            }
        }
        data_ov002_022cd744[side] = 1;
        duel->idle = 1;
        duel->turnStep = 3;
        CHECK(func_ov002_021ca6f8(side));
        duel->idle = 0;
        CHECK(!func_ov002_021ca6f8(side));
        data_ov002_022cd744[side] = previous;
    }
    data_ov002_022cd73c[1] = old;
    data_ov002_022cdc68 = flags;
    *duel = saved;
    return 0;
}
