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
            upper.pixel[y][x] = (PcTexel){31, 31};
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
    memcpy(host_io, saved, sizeof saved);
    memcpy(host_palette, colors, sizeof colors);
    puts("WIN0/WIN1 overlap, wrap, exclusive edges and independent master brightness OK");
    return 0;
}
