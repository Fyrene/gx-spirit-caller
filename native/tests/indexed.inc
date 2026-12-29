static int check_indexed(void) {
    u8 tiles[1024];
    TextState t;
    for (int forced = 0; forced < 2; forced++)
        for (int f = 0; f < 4; f++)
            for (int offset = 0; offset < 8; offset++) {
                int size = 8 + 2 * f;
                const u8 *src = gTextSettings.widths[f] + 128 + 'A' * size * size / 2;
                Text_SetLanguage(1);
                Text_InitArea(&t, 4, 4);
                Text_SetOwnColours(&t, 5, 1);
                memset(tiles, 0xa1, sizeof tiles);
                char text[] = "A";
                (forced ? Text_DrawMixed8bppWithPalette : Text_Draw8bppWithPalette)(&t, text, (char *)tiles, offset, 4, size);
                CHECK(Text_IsFinished(&t));
                for (unsigned k = 0; k < sizeof tiles; k++) {
                    int x = k % 8 + (k / 64 % 4) * 8;
                    int y = (k / 8) % 8 + (k / 256) * 8;
                    unsigned expected = 0xa1;
                    if (x >= offset && x < offset + size && y >= 4 && y < 4 + size) {
                        unsigned pixel = (y - 4) * size + x - offset;
                        unsigned n = src[pixel / 2] >> (pixel % 2 * 4) & 15;
                        if (n)
                            expected = 0x50 | n;
                    }
                    CHECK(tiles[k] == expected);
                }
            }
    Text_InitArea(&t, 4, 4);
    char coloured[] = "@3A";
    memset(tiles, 0, sizeof tiles);
    Text_Draw8bppWithPalette(&t, coloured, (char *)tiles, 2, 2, 12);
    int ink = 0;
    for (unsigned i = 0; i < sizeof tiles; i++)
        if (tiles[i]) {
            CHECK((tiles[i] >> 4) == 12);
            ink++;
        }
    CHECK(ink && t.colour == 12);
    puts("EUR 8bpp text: 65536 indexed pixels and in-line bank changes OK");
    return 0;
}
