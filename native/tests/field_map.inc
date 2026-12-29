extern void *gOv002_FieldFileNames[49];
static int check_field_map(void) {
    extern u8 host_io[8192], host_vram[0xa4000], host_sub_bg_ext[0x8000];
    u8 *options = (u8 *)&gSave + sizeof gSave.playTime;
    u8 saved = *options;
    u32 old = gSharedState.unkb84;
    u16 ctrl;
    memcpy(&ctrl, host_io + 0x1008, 2);
    u16 mode = BG_256_COLOURS;
    memcpy(host_io + 0x1008, &mode, 2);
    for (int i = 0; i <= 50; ++i) {
        int layout = i % 4;
        *options = (saved & ~24) | (layout << 3);
        gSharedState.unkb84 = i;
        int value = i == 50 ? 4336 : 0;
        char name[64];
        if (value)
            snprintf(name, sizeof name, "/duel2d/field/Fmagic_%4d.LZ5bg", value);
        else
            snprintf(name, sizeof name, "/duel2d/field/Feald%sc.LZ5bg",
                     (char *)gOv002_FieldFileNames[i % 49]);
        u8 *file = File_Load(name, 4, 0);
        CHECK(file);
        u32 pal, colors;
        memcpy(&pal, file + 20, 4);
        memcpy(&colors, file + 24, 4);
        CHECK(pal + 16 + 28 + 1536 <= card_length(file) && colors <= 256);
        u8 *bg = file + 16 + pal;
        u32 bytes;
        memcpy(&bytes, bg + 24, 4);
        CHECK(bytes && pal + 16 + 28 + 1536 + bytes <= card_length(file));
        memset(host_vram + 0x80000, 0xff, 2048);
        Ov002_LoadFieldSpellBackground(NULL, value);
        CHECK(!memcmp(host_sub_bg_ext + 0xe00, file + 28, colors * 2));
        CHECK(!memcmp(host_vram + 0x89fc0, bg + 28 + 1536, bytes));
        for (int index = 0; index < 1024; index++) {
            int row = index / 32 + layout / 2 * 2, col = index % 32 + layout % 2 * 3;
            u16 actual, expected = 0xffff;
            memcpy(&actual, host_vram + 0x80000 + 2 * index, 2);
            if (row >= 6 && row < 20 && col >= 9 && col < 26) {
                memcpy(&expected, bg + 28 + 2 * (row * 32 + col), 2);
                expected += 0x7000 + 0x9fc0 / 64;
            }
            CHECK(actual == expected);
        }
        Memory_Free(file);
    }
    *options = saved;
    gSharedState.unkb84 = old;
    memcpy(host_io + 0x1008, &ctrl, 2);
    return 0;
}
