static int check_glyph(void) {
    char tiles[4 * 4 * 32];
    TextState t;
    char sample[] = "A";
    for (int i = 0; i < 4; ++i) {
        int size = 8 + 2 * i;
        const u8 *src = gTextSettings.widths[i] + 128 + 'A' * size * size / 2;
        Text_SetLanguage(1);
        for (int shift = 0; shift < 8; shift++) {
            for (int outline = 0; outline < 2; outline++) {
                Text_InitArea(&t, 4, 4);
                memset(tiles, 0xaa, sizeof tiles);
                if (outline)
                    Text_DrawWithOutline(&t, sample, tiles, shift + 1, 3, size);
                else
                    Text_Draw(&t, sample, tiles, shift + 1, 3, size);
                for (int y = 0; y < 32; y++)
                    for (int x = 0; x < 32; x++) {
                        int expected = 10;
                        int sx = x - shift - 1, sy = y - 3;
                        for (int dy = -outline; dy <= outline; dy++)
                            for (int dx = -outline; dx <= outline; dx++) {
                                int r = sy + dy, c = sx + dx;
                                if (r < 0 || c < 0 || r >= size || c >= size)
                                    continue;
                                unsigned value = src[(r * size + c) / 2] >> ((c & 1) * 4) & 15;
                                if (value >= 4)
                                    expected = 1;
                            }
                        if (sx >= 0 && sx < size && sy >= 0 && sy < size) {
                            int v = src[(sy * size + sx) / 2] >> ((sx & 1) * 4) & 15;
                            if (v)
                                expected = v;
                        }
                        unsigned offset = 32 * (y / 8 * 4 + x / 8) + 4 * (y % 8) + (x % 8) / 2;
                        int actual = ((u8)tiles[offset] >> ((x & 1) * 4)) & 15;
                        CHECK(actual == expected);
                    }
            }
        }
    }
    Text_SetLanguage(0);
    char pair[] = {(char)0x81, 0x41, 0};
    const u8 *cached = Text_GetFullWidthGlyph(0x8141, 12);
    CHECK(cached == Text_GetFullWidthGlyph(0x8141, 12));
    Text_InitArea(&t, 4, 4);
    memset(tiles, 0, sizeof tiles);
    Text_DrawWithOutline(&t, pair, tiles, 1, 1, 12);
    CHECK(Text_IsFinished(&t) && t.x == 13);
    size_t ink = 0;
    for (unsigned i = 0; i < sizeof tiles; i++)
        ink += tiles[i] != 0;
    CHECK(ink);
    puts("EUR glyphs: 64 tile comparisons, 65536 pixels, full-width cache OK");
    return 0;
}
