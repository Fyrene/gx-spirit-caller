extern u8 gOv002_DuelSpriteOamManager[];
extern int gRandSeed;
extern int Link_GetSignalStrength(void);
static int begin_hud(void) {
    NNS_G2dInitOamManagerModule();
    CHECK(NNS_G2dGetNewOamManagerInstance(gOv002_DuelSpriteOamManager, 0, 128, 0, 32, 0));
    return 0;
}
static int check_life_draw(void) {
    CHECK(!Link_GetSignalStrength());
    int old = gOv002_DuelInfo[1], type = gSharedState.duelType;
    u32 turn = gOv002_Duel.turnCount, seed = gRandSeed;
    gOv002_DuelInfo[1] = 0;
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
    Ov002_DrawDuelStatus(&hud);
    NNS_G2dApplyOamManagerToHW(gOv002_DuelSpriteOamManager);
    CHECK((u32)gRandSeed == seed);
    CHECK(read32(host_oam) == 0x8050a430);
    CHECK(host_oam[4] == 0x3c && host_oam[5] == 2 && host_oam[3 * 8 + 4] == 0xdc);
    CHECK(host_oam[7 * 8 + 4] == 0xec && host_io[0x52] == 16 && !host_io[0x53]);
    for (int ended = 0; ended <= 100; ended++) {
        CHECK(!begin_hud());
        gOv002_Duel.turnCount = ended;
        hud.slide[0] = ended & 1 ? 129 : 128;
        Ov002_DrawPortraitsAndTurn(&hud);
        NNS_G2dApplyOamManagerToHW(gOv002_DuelSpriteOamManager);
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
        Ov002_DrawDuelStatus(&hud);
        NNS_G2dApplyOamManagerToHW(gOv002_DuelSpriteOamManager);
        int calls[] = {0, 2, 4, 0, 2, 0};
        for (int i = 0; i < calls[mode]; i++)
            expected = expected * 1103515245u + 12345u;
        CHECK((u32)gRandSeed == expected);
        if (mode == 1)
            CHECK(host_oam[1] == 0xa7);
    }
    hud.countdown = 2;
    for (int tick = 2; tick <= 66; tick += 2) {
        CHECK(!begin_hud());
        Ov002_DrawResultBanner(&hud);
        NNS_G2dApplyOamManagerToHW(gOv002_DuelSpriteOamManager);
        CHECK(hud.countdown == tick + 2 && host_io[0x40] == 255 && host_io[0x41] == 1);
        if (tick < 48)
            CHECK(host_io[0x44] == 124 && host_io[0x45] == 68);
        else {
            int half = tick >= 64 ? 32 : (tick - 48) * 2;
            CHECK(host_io[0x44] == 96 + half && host_io[0x45] == 96 - half && host_io[0x54] == 12);
        }
        CHECK(host_oam[0] == (u8)(68 - (tick < 32 ? (32 - tick) * 124 / 32 : 0)));
    }
    gOv002_DuelInfo[1] = old;
    gSharedState.duelType = type;
    gOv002_Duel.turnCount = turn;
    gRandSeed = (int)seed;
    puts("EUR life HUD: both sides, 101 turn counters, six change modes, 33 window states OK");
    return 0;
}
static int check_hud_turn(void) {
    extern int Ov002_IsAdjustedLinkBalancePositive(void), Ov002_IsWaitingForPlayer(int);
    extern u32 gOv002_LinkState;
    extern int gOv002_PlayerTypes[], gOv002_CommandQueue[];
    int old = gOv002_DuelInfo[1];
    Ov002Duel *duel = &gOv002_Duel;
    Ov002Duel saved = *duel;
    u32 flags = gOv002_LinkState;
    CHECK(!gOv002_CommandQueue[0x80c / 4] && !gOv002_CommandQueue[0x808 / 4]);
    for (int side = 0; side < 2; side++) {
        int previous = gOv002_PlayerTypes[side];
        gOv002_DuelInfo[1] = side ^ 1;
        duel->turnPlayer = side;
        gOv002_PlayerTypes[side] = 2;
        for (int linked = 0; linked <= 1; linked++) {
            duel->linked = linked;
            for (int counter = -8; counter < 8; counter++) {
                gOv002_LinkState = ((unsigned)counter & 15) << 15;
                CHECK(Ov002_IsAdjustedLinkBalancePositive() == (counter + linked > 0));
                CHECK(Ov002_IsWaitingForPlayer(side) == (counter + linked > 0));
                gOv002_LinkState |= 1;
                CHECK(!Ov002_IsWaitingForPlayer(side));
            }
        }
        gOv002_PlayerTypes[side] = 1;
        duel->idle = 1;
        duel->turnStep = 3;
        CHECK(Ov002_IsWaitingForPlayer(side));
        duel->idle = 0;
        CHECK(!Ov002_IsWaitingForPlayer(side));
        gOv002_PlayerTypes[side] = previous;
    }
    gOv002_DuelInfo[1] = old;
    gOv002_LinkState = flags;
    *duel = saved;
    return 0;
}
