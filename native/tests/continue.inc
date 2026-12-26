/* Test-only samples after the game step and before display completion. */
static int trace_board(Ov002Duel *d, int tick) {
    const char *prefix = getenv("GX_BOARD_TRACE");
    if (!prefix)
        return 0;
    fprintf(stderr, "board %d %u %u %u %d %d %d %d %u %d %d %d %d %u\n", tick,
            gSharedState.frame, d->turnCount, d->phase, d->selectionKind, d->selectionActive,
            d->selectedAction, d->selectedId, d->players[0].handCount, d->players[0].lifePoints,
            d->players[1].lifePoints, d->requestActive, d->requestKind, d->replyValues[0]);
    /* Every display must be submitted, including the one before a sample.
     * The display visible during this update was published at the last blank. */
    static PcSurface upper;
    static PcScreen lower;
    size_t bad;
    CHECK(pc_present_duel(&upper, &lower, &bad));
    switch (tick) {
    case 354: case 584: case 1234: case 1493: case 2500: case 2715:
    case 3185: case 8414: case 8689: case 9035: case 9123: {
        char name[256];
        int length = snprintf(name, sizeof name, "%s-%d.raw", prefix, tick);
        CHECK(length > 0 && (size_t)length < sizeof name);
        FILE *file = fopen(name, "wb");
        CHECK(file && fwrite(pc_visible_display(), sizeof(PcDisplay), 1, file) == 1 && !fclose(file));
        break;
    }
    }
    return 0;
}

/* Continue after the first battle with the same pad interface as the window. */
static int continue_campaign(Ov002Duel *duel, const char *path) {
    FILE *keys = fopen(path, "r");
    CHECK(keys);
    int tick = 3200, next;
    unsigned buttons;
    int request = 0, reply = 0, damage = 0, resume = 0;
    while (fscanf(keys, "%d %u", &next, &buttons) == 2) {
        CHECK(next > tick && next <= 40000 && buttons <= 1023);
        while (tick < next) {
            ++tick;
            unsigned pad = tick == next ? buttons : 0;
            int done = pc_duel_step(pad, 0, 0, 0);
            CHECK(!trace_board(duel, tick));
            if (duel->requestActive && duel->requestKind == 22 && !request)
                request = tick;
            if (request && !reply && data_ov002_022ce288.result == 0x7f &&
                !duel->requestActive && duel->replyValues[0]) {
                reply = tick;
                CHECK(duel->replyValues[0] == 5);
                fprintf(stderr, "dice reply %u at %d\n", duel->replyValues[0], tick);
            }
            if (!damage && duel->players[1].lifePoints == 7200)
                damage = tick;
            if (damage && !resume && duel->selectionActive && duel->selectionKind == 3)
                resume = tick;
            if (pad || tick % 100 == 0 || done)
                fprintf(stderr, "pad %d %u turn %u phase %u sel %d/%d action %d id %d hand %u LP %u/%u\n",
                        tick, pad, duel->turnCount, duel->phase, duel->selectionKind,
                        duel->selectionActive, duel->selectedAction, duel->selectedId,
                        duel->players[0].handCount, duel->players[0].lifePoints,
                        duel->players[1].lifePoints);
            CHECK(pc_finish_tick());
            CHECK(!done);
        }
    }
    CHECK(feof(keys) && !fclose(keys));
    printf("dice request %d reply %d damage %d resume %d\n", request, reply, damage, resume);
    CHECK(request && request < reply && reply < damage && damage < resume);
    CHECK(duel->turnCount == 6 && duel->players[0].lifePoints == 8000 &&
          duel->players[1].lifePoints == 7200 && duel->selectedId == 4815);
    return 0;
}
