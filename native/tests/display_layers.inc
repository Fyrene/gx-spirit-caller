static int check_display_layers(void) {
    extern unsigned char host_io[8192], host_palette[2048];
    unsigned char saved[8192], colors[2048];
    static PcSurface upper;
    static PcScreen lower;
    memcpy(saved, host_io, sizeof saved);
    memcpy(colors, host_palette, sizeof colors);
    memset(host_io, 0, sizeof saved);
    memset(host_palette, 0, sizeof colors);
    /* Mode 3 BG3 indexed bitmap and mode 5 BG2 direct bitmap. */
    extern unsigned char host_vram[0xa4000];
    unsigned char *main = host_vram + 0x4000, *sub = host_vram + 0x84000;
    unsigned char a[4], b[4];
    memcpy(a, main, 4);
    memcpy(b, sub, 4);
    host_io[0] = 3;
    host_io[1] = 8;
    host_io[14] = 128;
    host_io[15] = host_io[0x31] = 1;
    host_palette[2] = 31;
    main[0] = 1;
    main[1] = 0;
    host_io[4096] = 5;
    host_io[4097] = 4;
    host_io[4096 + 12] = 132;
    host_io[4096 + 13] = host_io[4096 + 0x21] = 1;
    sub[0] = sub[2] = 7;
    sub[1] = 128;
    sub[3] = 0;
    CHECK(pc_scan_main(&upper) && pc_scan_sub(&lower));
    CHECK(upper.pixel[0][0].rgb555 == 31 && !upper.pixel[0][1].rgb555 && !upper.pixel[0][128].rgb555);
    CHECK(lower.pixel[0][0] == 7 && !lower.pixel[0][1]);
    host_io[15] |= 32;
    CHECK(pc_scan_main(&upper) && upper.pixel[0][128].rgb555 == 31);
    memcpy(main, a, 4);
    memcpy(sub, b, 4);
    memset(host_io, 0, sizeof saved);
    memset(host_palette, 0, sizeof colors);
    /* Red geometry, green backdrop. Window 1 wraps, window 0 wins overlaps. */
    for (int y = 0; y < 192; y++)
        for (int x = 0; x < 256; x++)
            upper.pixel[y][x] = pc_rgb555(31, 31);
    host_palette[1] = 1;
    host_io[0] = 8;
    host_io[1] = 0x61;
    host_io[0x40] = 6;
    host_io[0x41] = 3;
    host_io[0x42] = 10;
    host_io[0x43] = 252;
    host_io[0x44] = host_io[0x46] = 3;
    host_io[0x45] = host_io[0x47] = 1;
    host_io[0x49] = 1;
    host_io[0x6c] = 8;
    host_io[0x6d] = 0x80;
    host_io[4096 + 0x6c] = 16;
    host_io[4096 + 0x6d] = 0x40;
    CHECK(pc_scan_main(&upper) && pc_scan_sub(&lower));
    CHECK(upper.pixel[1][2].rgb555 == 16 && upper.pixel[1][3].rgb555 == 128);
    CHECK(upper.pixel[2][5].rgb555 == 128 && upper.pixel[2][6].rgb555 == 16);
    CHECK(upper.pixel[3][0].rgb555 == 128 && upper.pixel[1][252].rgb555 == 16);
    CHECK(lower.pixel[0][0] == 32767 && lower.pixel[191][255] == 32767);
    /* WIN0 takes precedence, OBJ window texels reveal a normal sprite.
     * Index zero stays transparent at either mapping boundary. */
    extern unsigned char host_oam[2048], host_obj_tiles[2][0x40000];
    unsigned char oam_copy[2048], tile_copy[2][160];
    memcpy(oam_copy, host_oam, sizeof oam_copy);
    memset(host_io, 0, sizeof saved);
    memset(host_palette, 0, sizeof colors);
    memset(host_oam, 0, sizeof oam_copy);
    for (int e = 0; e < 2; e++) {
        unsigned char *io = host_io + 4096 * e;
        unsigned char *oam = host_oam + 1024 * e;
        unsigned char *tiles = host_obj_tiles[e];
        memcpy(tile_copy[e], tiles, 160);
        memset(tiles, 0, 160);
        for (int i = 2; i < 128; i++) oam[8*i+1] = 2;
        io[0] = 16;
        io[1] = 0xb0;
        io[2] = e ? 32 : 0;
        io[0x40] = io[0x44] = 1;
        io[0x4b] = 16;
        oam[1] = 8;
        oam[4] = 1;
        tiles[e ? 128 : 32] = 0x11;
        tiles[0] = tiles[1] = 0x22;
        host_palette[e*1024+516] = 9 + e;
    }
    CHECK(pc_scan_main(&upper) && pc_scan_sub(&lower));
    CHECK(!upper.pixel[0][0].rgb555 && upper.pixel[0][1].rgb555 == 9 && !upper.pixel[0][2].rgb555);
    CHECK(!lower.pixel[0][0] && lower.pixel[0][1] == 10 && !lower.pixel[0][2]);
    /* Direct color: main uses 128-wide 2D, sub uses 1D with 128-byte units.
     * Alpha 7 blends equally with the backdrop, zero disables the sprite. */
    for (int e = 0; e < 2; ++e) {
        unsigned char *io = host_io + 4096 * e, *oam = host_oam + 1024 * e;
        unsigned char *p = host_obj_tiles[e] + (e ? 128 : 16);
        memset(io, 0, 4096);
        io[0] = e ? 64 : 16;
        io[1] = 16;
        io[0x51] = 32;
        host_palette[1024*e] = 2;
        oam[1] = 12;
        oam[5] = e ? 240 : 112;
        oam[9] = 2;
        p[0] = 30;
        p[1] = 128;
        p[2] = 31;
        p[3] = 0;
    }
    CHECK(pc_scan_main(&upper) && pc_scan_sub(&lower));
    CHECK(upper.pixel[0][0].rgb555 == 16 && upper.pixel[0][1].rgb555 == 2);
    CHECK(lower.pixel[0][0] == 30 && lower.pixel[0][1] == 2);
    host_oam[5] = host_oam[1029] = 0;
    CHECK(pc_scan_main(&upper) && pc_scan_sub(&lower));
    CHECK(upper.pixel[0][0].rgb555 == 2 && lower.pixel[0][0] == 2);
    memcpy(host_oam, oam_copy, sizeof oam_copy);
    for (int i = 0; i < 2; i++) memcpy(host_obj_tiles[i], tile_copy[i], 160);
    /* A translucent 3D sample over a selected backdrop uses its own
     * coefficient. Alpha zero leaves the backdrop visible. */
    memset(host_io, 0, sizeof saved);
    host_io[0] = 8;
    host_io[1] = 1;
    host_io[0x51] = 32;
    host_palette[0] = 0xf4;
    host_palette[1] = 0x72;
    upper.pixel[0][0] = pc_rgb555(0x842, 18);
    upper.pixel[0][1] = pc_rgb555(0x842, 0);
    upper.pixel[0][2] = pc_rgb555(0x842, 31);
    CHECK(pc_scan_main(&upper));
    CHECK(upper.pixel[0][0].rgb555 == 0x3149 && upper.pixel[0][1].rgb555 == 0x72f4 &&
          upper.pixel[0][2].rgb555 == 0x842);
    host_palette[0] = 0xb3;
    host_palette[1] = 0x6a;
    upper.pixel[0][0] = pc_rgb555(0x842, 18);
    upper.pixel[0][1] = (PcTexel){0x842, 18, 0};
    CHECK(pc_scan_main(&upper));
    CHECK(upper.pixel[0][0].rgb555 == 0x3149 && upper.pixel[0][1].rgb555 == 0x2d28);
    host_io[0x51] = 0;
    upper.pixel[0][0] = pc_rgb555(0x842, 18);
    CHECK(pc_scan_main(&upper) && upper.pixel[0][0].rgb555 == 0x842);
    memcpy(host_io, saved, sizeof saved);
    memcpy(host_palette, colors, sizeof colors);
    puts("WIN0/WIN1/OBJ overlap, 32/128 byte OBJ windows and independent brightness OK");
    return 0;
}
