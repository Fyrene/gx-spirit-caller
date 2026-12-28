/* Each independent snapshot includes untouched bytes on both engines. */
extern void func_ov002_0229d820(void);
extern void func_ov002_0229e4e8(void);
extern unsigned char extended_obj[2][8192];
static int check_field_uploads(void) {
    const char *path = getenv("GX_FIELD_UPLOADS");
    if (!path)
        return 0;
    FILE *f = fopen(path, "rb");
    CHECK(f);
    static unsigned char previous[sizeof host_obj_tiles + sizeof extended_obj + 2048];
    static unsigned char expected[sizeof previous];
    unsigned char *regions[] = {host_obj_tiles[0], host_obj_tiles[1], host_palette,
                                host_palette + 0x600, extended_obj[0], extended_obj[1]};
    size_t sizes[] = {0x40000, 0x40000, 0x600, 512, 8192, 8192};
    size_t off = 0;
    for (int j = 0; j < 6; j++) {
        memcpy(previous + off, regions[j], sizes[j]);
        off += sizes[j];
    }
    CHECK(off == sizeof previous);
    int kind = data_ov002_022cf16c.selectionKind, lang = gSave.language;
    unsigned short first = data_ov002_022d1a9c[0];
    unsigned *entry = func_ov002_021afb90(0);
    unsigned saved = *entry;
    gSave.language = 1;
    data_ov002_022d1a9c[0] = 1;
    for (int i = 0; i < 10; i++) {
        memset(expected, 0xa5, sizeof expected);
        off = 0;
        for (int j = 0; j < 6; j++) {
            memset(regions[j], 0xa5, sizes[j]);
            if (j % 2)
                CHECK(fread(expected + off, 1, sizes[j], f) == sizes[j]);
            off += sizes[j];
        }
        PcFieldMenu field = {0};
        int words[18], reference[18];
        memset(words, 0x55, sizeof words);
        memcpy(reference, words, sizeof words);
        switch (i) {
        case 0: func_ov002_0229d820(); break;
        case 1: func_ov002_0229e4e8(); break;
        case 2:
            memset(&field, 0xff, sizeof field);
            func_ov002_022a5d28(&field);
            for (int k = 0; k < 2; k++) {
                const unsigned char *hand = (const unsigned char *)&field + 0x3e0 + k*0xcc;
                CHECK(read32(hand + 160) == (unsigned)k);
                for (int l = 41; l <= 46; l++)
                    CHECK(!read32(hand + 4*l));
            }
            CHECK(!field.timer && !field.angle && !field.marks.count && !field.marks.active &&
                  !field.marks.timer && !field.chainCount && !field.chainTimer);
            break;
        case 3:
            reference[1] = 7;
            func_ov002_022affe4(words);
            break;
        case 4:
            reference[11] = -1;
            for (int k = 0; k < 3; k++)
                reference[k + 1] = reference[k + 7] = -1;
            func_ov002_022ae7b4(words);
            break;
        case 5: case 6:
            data_ov002_022cf16c.selectionKind = i == 5;
            func_ov002_022a822c((char *)&field);
            break;
        case 7: func_ov002_022a8530((char *)&field); break;
        case 8: func_ov002_022a7e00(&field.marks, 0, 0, 0, 1); break;
        case 9: func_ov002_022a7e00(&field.marks, 1, 0, 0, 0); break;
        }
        CHECK(!memcmp(words, reference, sizeof words));
        CHECK(!duel_live_bytes(0) && !duel_live_bytes(2));
        off = 0;
        for (int j = 0; j < 6; j++) {
            for (size_t k = 0; k < sizes[j]; k++)
                if (regions[j][k] != expected[off+k]) {
                    fprintf(stderr, "field case %d region %d +%zx got %02x expected %02x\n",
                            i, j, k, regions[j][k], expected[off+k]);
                    return 1;
                }
            off += sizes[j];
        }
    }
    CHECK(fgetc(f) == EOF && !ferror(f));
    fclose(f);
    off = 0;
    for (int j = 0; j < 6; j++) {
        memcpy(regions[j], previous + off, sizes[j]);
        off += sizes[j];
    }
    *entry = saved;
    gSave.language = lang;
    data_ov002_022cf16c.selectionKind = kind;
    data_ov002_022d1a9c[0] = first;
    puts("EUR 29 OBJ uploads, both engines and adjacent memory OK");
    return 0;
}
