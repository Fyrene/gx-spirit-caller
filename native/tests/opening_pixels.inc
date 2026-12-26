/* Pixel readback for the independent opening comparison. Only the
 * external handoff changes between the natural and paired runs. */
extern unsigned Script_GetFrame(void);
extern unsigned char host_io[8192];
/* Independent clock input only. The end-of-display samples may fall in
 * the middle of a multi-update frame. Main_RunLoop publishes a wait by
 * adding the raw interrupt count to playTime. */
static int read_waits(const char *path, unsigned *waits, unsigned *length) {
    FILE *f = fopen(path, "r");
    CHECK(f);
    unsigned display, script, pending, extra, frame, play, step;
    unsigned previous = 0, last = 0, n = 0;
    while (fscanf(f, "%u%u%u%u%u%u%u", &display, &script, &pending, &extra, &frame, &play, &step) == 7) {
        CHECK(!last || display == last + 1);
        if (last && play != previous) {
            unsigned count = play - previous;
            CHECK(n < 319 && count <= 60 && count == extra + 1);
            waits[n++] = count;
        }
        previous = play;
        last = display;
    }
    CHECK(feof(f) && !fclose(f) && n);
    *length = n + 1;
    return 0;
}

static int opening_pixels(const char *path, const char *out) {
    CHECK(pc_read_handoff(path) && pc_begin_duel(observer()));
    FILE *f = fopen(out, "wb");
    CHECK(f);
    static PcSurface main_image;
    static PcScreen sub, top;
    unsigned waits[320] = {0}, length = 320;
    const char *timing = getenv("GX_TEST_TIMING");
    if (timing)
        CHECK(!read_waits(timing, waits, &length));
    for (unsigned i = 1; i <= length; i++) {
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
        if (timing && i == length)
            break;
        unsigned play = gSave.playTime;
        unsigned count = timing ? waits[i-1] : 1;
        for (unsigned missed = 1; missed < count; ++missed)
            pc_vblank();
        CHECK(pc_finish_tick());
        CHECK(gSave.playTime - play == count && gSharedState.extraFrames == (int)count - 1);
        CHECK(Script_GetFrame() == state[1]);
    }
    CHECK(!fclose(f) && pc_end_duel());
    return 0;
}
