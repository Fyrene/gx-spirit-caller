static void record_letter(TextState *text, char *s, char *tiles, int x, int y, int size) {
    tiles[text->cursor] = *s;
    text->rest = s + 1;
    text->x = x + text->cursor + 1;
    text->y = y + size;
}

static int check_story_services(void) {
    int live = duel_live_bytes(0);
    for (int alignment = 4; alignment <= 32; alignment *= 2) {
        void *back = Task_PostLocked(33, -alignment, 0);
        void *front = Task_PostLocked(33, alignment, 0);
        REQUIRE(front != back && !((uintptr_t)front % alignment) && !((uintptr_t)back % alignment));
        REQUIRE(duel_live_bytes(0) == live + 66);
        Task_InvokeLocked(back);
        Task_InvokeLocked(front);
        REQUIRE(duel_live_bytes(0) == live);
    }
    int language = gSave.language;
    for (int lang = 1; lang <= 5; ++lang) {
        gSave.language = lang;
        pc_bind_card_tables(&data_ov011_021d4000.gameText);
        Ov000_InitScripts();
        REQUIRE(gOv000_Script.state.isDone && gOv000_ScriptTexts.offsets && gOv000_ScriptTexts.texts);
        GameText_Load(lang);
        REQUIRE(GameText_Get(1) && !data_ov011_021d4000.gameText.text);
        ScriptWork saved = *SCRIPT_WORK();
        char savedName[sizeof gSave.name], expected[256];
        int savedLanguage = gSave.nameLanguage;
        memcpy(savedName, gSave.name, sizeof savedName);
        strcpy(gSave.name, "Fyrene");
        gSave.nameLanguage = lang;
        SCRIPT_WORK()->ownCard = 5019;
        SCRIPT_WORK()->yourCard = 4568;
        SCRIPT_WORK()->yourPack = 1;
        CardData_Load(lang);
        PackText_LoadNames(lang);
        int length = snprintf(expected, sizeof expected, "Fyrene/%s/%s/%s/P",
            Card_GetName(5019), Card_GetName(4568), PackText_GetName(1));
        REQUIRE(length > 0 && length < (int)sizeof expected);
        CardData_Free();
        PackText_Free();
        char *expanded = Ov000_FillInNames("PLAYER_NAME()/OWNCARD()/YOURCARD()/YOURPACK()/P");
        REQUIRE(!strcmp(expanded, expected));
        Task_InvokeLocked(expanded);
        gSave.nameLanguage = 0;
        expanded = Ov000_FillInNames("PLAYER_NAME()");
        REQUIRE(!strcmp(expanded, GameText_Get(0x33)));
        Task_InvokeLocked(expanded);
        memcpy(gSave.name, savedName, sizeof savedName);
        gSave.nameLanguage = savedLanguage;
        *SCRIPT_WORK() = saved;
        PackText_LoadNames(lang);
        REQUIRE(PackText_GetName(1) && *PackText_GetName(1));
        PackText_LoadNames(-1);
        GameText_Free();
        Ov000_FreeScriptTexts();
        REQUIRE(!gOv000_ScriptTexts.offsets && !gOv000_ScriptTexts.texts);
        REQUIRE(duel_live_bytes(0) == live);
    }
    gSave.language = language;
    TextState t = {0};
    char tiles[32] = {0}, message[] = "AB";
    Text_SetDelay(&t, 2);
    Text_StartTyping(&t, message, tiles, 5, 1, 12, record_letter);
    REQUIRE(!Text_UpdateTyping(&t) && t.y == 13 && t.cursor == 1 && t.rest == message + 1);
    REQUIRE(!Text_UpdateTyping(&t) && !Text_UpdateTyping(&t) && t.cursor == 1);
    REQUIRE(!Text_UpdateTyping(&t) && t.y == 25 && t.cursor == 2 && !t.rest);
    REQUIRE(Text_UpdateTyping(&t) && !strcmp(tiles, message));
    REQUIRE(Layer_GetTiles(4) == host_obj_tiles[0] && Layer_GetTiles(9) == host_obj_tiles[1]);
    REQUIRE(!Layer_GetMap(4) && !Layer_GetMap(9) && Layer_GetMap(0) != Layer_GetMap(5));
    char path[128];
    Ov000_WriteBackgroundFilePath(0, 69, 0, EFFECT_NONE, path, 0);
    REQUIRE(File_Exists(path) && strstr(path, "b_bg69"));
    Ov000_WriteBackgroundFilePath(BLACK_VARIANT, 1, 0, EFFECT_NONE, path, 0);
    /* EUR has no bg2d directory. The original final check selects picture 1. */
    REQUIRE(!File_Exists(gOv000_BlackBackground));
    REQUIRE(File_Exists(path) && !strcmp(path, "BustupBG/b_bg01_a.LZ5bg"));
    Label label = {.tiles = 64, .engine = ENGINE_MAIN};
    REQUIRE(Ov000_GetLabelTiles(&label) == (char *)host_obj_tiles[0] + 64);
    label.engine = ENGINE_SUB;
    REQUIRE(Ov000_GetLabelTiles(&label) == (char *)host_obj_tiles[1] + 64);
    Text_LoadFonts(0x80);
    Text_SetLanguage(1);
    Text_InitArea(&t, 2, 2);
    Text_SetOwnColours(&t, 15, 5);
    char glyph[128] = {0};
    Text_DrawOwnWithOutline(&t, "A", glyph, 6, 2, 12);
    printf("mono ");
    for (unsigned i = 0; i < sizeof glyph; ++i)
        printf("%02x", (u8)glyph[i]);
    puts("");
    Text_FreeFonts();
    return 0;
}
