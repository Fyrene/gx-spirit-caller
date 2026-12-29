/* Each independent snapshot includes untouched bytes on both engines. */
extern void Ov002_LoadHandArrows(void);
extern void Ov002_LoadPileSprites(void);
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
    int kind = gOv002_Duel.selectionKind, lang = gSave.language;
    unsigned short first = gOv002_ActionMenu[0];
    unsigned *entry = Ov002_GetListCard(0);
    unsigned saved = *entry;
    gSave.language = 1;
    gOv002_ActionMenu[0] = 1;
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
        case 0: Ov002_LoadHandArrows(); break;
        case 1: Ov002_LoadPileSprites(); break;
        case 2:
            memset(&field, 0xff, sizeof field);
            Ov002_InitBoardView(&field);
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
            Ov002_InitPhaseBar(words);
            break;
        case 4:
            reference[11] = -1;
            for (int k = 0; k < 3; k++)
                reference[k + 1] = reference[k + 7] = -1;
            Ov002_InitActionMenu(words);
            break;
        case 5: case 6:
            gOv002_Duel.selectionKind = i == 5;
            Ov002_LoadSelectionCursor((char *)&field);
            break;
        case 7: Ov002_LoadOpponentWaitIcon((char *)&field); break;
        case 8: Ov002_MarkTributeOrFusionMaterial(&field.marks, 0, 0, 0, 1); break;
        case 9: Ov002_MarkTributeOrFusionMaterial(&field.marks, 1, 0, 0, 0); break;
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
    gOv002_Duel.selectionKind = kind;
    gOv002_ActionMenu[0] = first;
    puts("EUR 29 OBJ uploads, both engines and adjacent memory OK");
    return 0;
}
