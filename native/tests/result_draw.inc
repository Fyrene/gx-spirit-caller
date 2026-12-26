static int result_sprite(int i, int x, int y, int palette, int tile) {
    u16 a[3];
    memcpy(a, host_oam + 1024 + 8 * i, 6);
    return (a[0] & 255) == y && (a[1] & 511) == x && a[2] == ((palette << 12) | (tile / 128));
}
static int check_result_draw(void) {
    extern int data_0219b2b8;
    int link = data_0219b2b8, friend_value = gSharedState.opponentFriend;
    Save saved = gSave;
    gSave.level = 1;
    gSave.experience = 358;
    gSave.wifiLevel = 99;
    gSave.wifiExperience = 700;
    gSave.points = 92;
    gSharedState.opponentFriend = -1;
    for (int kind = 0; kind < 3; kind++) {
        data_0219b2b8 = kind;
        for (int partner = 0; partner <= 16; partner++) {
            gSave.looks = partner << 20;
            if (partner)
                gSave.spiritStates[partner - 1] = (SavedSpirit){.level = 2, .points = 250};
            PcMenu menu = {.active = 1,
                           .mode = 11,
                           .index = 3,
                           .fade = 7,
                           .count = 10,
                           .scroll = 28,
                           .f3c = 1,
                           .f5c = 40};
            NNS_G2dInitOamManagerModule();
            CHECK(NNS_G2dGetNewOamManagerInstance(data_ov002_022d0f98, 0, 128, 0, 32, 1));
            func_ov002_022a2f58(&menu);
            CHECK(menu.index == 3);
            menu.fade = 8;
            func_ov002_022a2f58(&menu);
            CHECK(menu.index == 0);
            NNS_G2dApplyOamManagerToHW(data_ov002_022d0f98);
            CHECK(result_sprite(0, 102, 123, 8, 0x10900 + (kind == 2 ? 9 : 1) * 128));
            CHECK(result_sprite(1, kind == 2 ? 92 : 192, 123, 8, 0x10900 + (kind == 2 ? 9 : 4) * 128));
            CHECK(result_sprite(2, kind == 2 ? 192 : 182, 123, 8, 0x10900 + (kind == 2 ? 0 : 1) * 128));
            if (partner)
                CHECK(result_sprite(3, 102, 139, 8, 0x10900 + 384) &&
                      result_sprite(4, 192, 139, 8, 0x10900));
            int i = partner ? 5 : 3;
            CHECK(result_sprite(i, 192, 155, 9, 0x10a00) && result_sprite(i + 1, 182, 155, 9, 0x10d80));
            CHECK(result_sprite(i + 4, 224, 60, 11, 0x10480));
            CHECK(result_sprite(i + 5 + (partner ? 6 : 3), 108, 0, 7, 0x10500));
            NNS_G2dResetOamManagerBuffer(data_ov002_022d0f98);
        }
    }
    gSave = saved;
    gSharedState.opponentFriend = friend_value;
    data_0219b2b8 = link;
    puts("EUR result OAM: 3 link modes x 17 partner choices, school and Wi-Fi points OK");
    return 0;
}
