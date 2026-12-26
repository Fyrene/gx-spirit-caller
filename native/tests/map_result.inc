/* Continue the West encounter through the result, using pad inputs only. */
static int play_map_result(Ov002Duel *d, const char *path) {
    FILE *stream = fopen(path, "r");
    CHECK(stream);
    int tick = 30000, next, finished = 0;
    unsigned keys;
    const char *late = getenv("GX_RESULT_LATE");
    while (!finished && fscanf(stream, "%d %u", &next, &keys) == 2) {
        if (late && !strcmp(late, "1") && next == 40000) {
            CHECK(keys == 2);
            next += 5;
        }
        CHECK(next > tick && next <= 60000 && keys <= 1023);
        while (!finished && tick < next) {
            unsigned pad = ++tick == next ? keys : 0;
            finished = pc_duel_step(pad, 0, 0, 0);
            if (pad || finished || getenv("GX_RESULT_TRACE"))
                fprintf(stderr, "result %d %u turn %u phase %u sel %d/%d id %d LP %u/%u step %d winner %d\n",
                        tick, pad, d->turnCount, d->phase, d->selectionKind, d->selectionActive,
                        d->selectedId, d->players[0].lifePoints, d->players[1].lifePoints,
                        d->duelStep, d->winner);
            CHECK(pc_finish_tick());
        }
    }
    CHECK(!fclose(stream));
    CHECK(finished && d->duelStep == 3 && d->winner == 2 && !d->players[0].lifePoints);
    CHECK(d->turnCount == 29 && d->players[1].lifePoints == 8400);
    extern int SysWork_GetTime(void);
    int before = SysWork_GetTime();
    for (unsigned frame = 1; frame <= 16; ++frame) {
        CHECK(!pc_result_ready() && pc_duel_step(0, 0, 0, 0));
        if (frame < 16)
            CHECK(!pc_result_ready() && pc_finish_tick());
    }
    CHECK(pc_result_ready() &&
          !memcmp((unsigned char *)&gSharedState + offsetof(SharedState, random),
                  data_ov002_022cd73c, 556));
    CHECK(SysWork_GetTime() == (before > 197 ? 255 : before + 58));
    fprintf(stderr, "map result handoff %d clock %d time %d to %d\n",
            tick + 16, gSharedState.frame, before, SysWork_GetTime());
    return 0;
}
