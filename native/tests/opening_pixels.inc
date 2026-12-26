/* Pixel readback for the independent opening comparison. Only the
 * external handoff changes between the natural and paired runs. */
extern unsigned Script_GetFrame(void);
extern unsigned char host_io[8192];
static int opening_pixels(const char *path, const char *out) {
    CHECK(pc_read_handoff(path) && pc_begin_duel(observer()));
    FILE *f = fopen(out, "wb");
    CHECK(f);
    static PcSurface main_image;
    static PcScreen sub, top;
    for (unsigned i = 1; i <= 320; i++) {
        size_t bad = 0;
        CHECK(!pc_duel_step(0, 0, 0, 0));
        CHECK(pc_present_duel(&main_image, &sub, &bad));
        for (int y = 0; y < 192; y++)
            for (int x = 0; x < 256; x++)
                top.pixel[y][x] = main_image.pixel[y][x].rgb555;
        unsigned swap = host_io[0x305] & 128;
        unsigned state[] = {i, Script_GetFrame(), data_ov002_022cf16c.players[0].handCount,
                            data_ov002_022cf16c.players[1].handCount};
        CHECK(fwrite(state, sizeof state, 1, f) == 1);
        CHECK(fwrite(swap ? &top : &sub, sizeof top, 1, f) == 1);
        CHECK(fwrite(swap ? &sub : &top, sizeof top, 1, f) == 1);
        CHECK(pc_finish_tick());
    }
    CHECK(!fclose(f) && pc_end_duel());
    return 0;
}
