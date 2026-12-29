static int check_result(void) {
    PcMenu menu = {0};
    int ids[] = {0x835, 0x836, 0x6c6, 0x6c7, 0x8b6};
    char streamed[5][1024];
    for (int i = 0; i < 5; i++) {
        char *s = GameText_Get(ids[i]);
        CHECK(*s && strlen(s) < sizeof streamed[i]);
        strcpy(streamed[i], s);
    }
    u32 old = gSave.looks;
    gSave.looks |= 1 << 20;
    Ov002_InitDuelResults(&menu);
    CHECK(menu.f5c > 0 && menu.f5c == Text_GetWidth(streamed[0], 12));
    CHECK(!memcmp(host_palette + 0x700, host_palette + 0x420, 64));
    CHECK(!memcmp(host_palette + 0x6e0, gTextPalette, 32));
    u8 bytes[0x1500];
    memcpy(bytes, host_obj_tiles[1] + 0x10500, sizeof bytes);
    memset(host_obj_tiles[1] + 0x10500, 0, sizeof bytes);
    int before = duel_live_bytes(0);
    for (int n = 0; n < 2; n++) {
        GameText_Load(3);
        for (int i = 0; i < 5; i++)
            CHECK(!strcmp(GameText_Get(ids[i]), streamed[i]));
    }
    Ov002_InitDuelResults(&menu);
    CHECK(!memcmp(bytes, host_obj_tiles[1] + 0x10500, sizeof bytes));
    GameText_Free();
    CHECK(before == duel_live_bytes(0));
    gSave.looks = old;
    puts("EUR duel result: 5 GAME strings, digits and labels streamed vs resident OK");
    return 0;
}
