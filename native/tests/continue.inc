/* Test-only samples after the game step and before display completion. */
static int trace_board(Ov002Duel *, int);
extern void trace_flip_events(unsigned out[4]);

static int in_grave(const Ov002Player *p, int id) {
    int count = 0;
    for (unsigned i = 0; i < p->graveCount; ++i)
        count += p->grave[i].id == (unsigned)id;
    return count;
}

static int play_flip_turns(Ov002Duel *d, const char *path) {
    FILE *stream = fopen(path, "r");
    CHECK(stream);
    int tick = 15000, next, placed = 0, revealed = 0, flip = 0, picked = 0, removed = 0;
    int departed = 0;
    unsigned keys;
    while (fscanf(stream, "%d %u", &next, &keys) == 2) {
        CHECK(next > tick && next <= 30000 && keys <= 1023);
        while (tick < next) {
            unsigned pad = ++tick == next ? keys : 0;
            CHECK(!pc_duel_step(pad, 0, 0, 0));
            CHECK(!trace_board(d, tick));
            Ov002Slot *self = &d->players[0].slots[2];
            Ov002Slot *foe = &d->players[1].slots[2];
            int grave = in_grave(&d->players[0], 4507);
            int target = in_grave(&d->players[1], 4768);
            unsigned e[4];
            trace_flip_events(e);
            if (getenv("GX_FLIP_TRACE"))
                fprintf(stderr, "flip %d %u %u %u %u %u %u %d %d %u %u %u %u %u\n", tick,
                        self->card.id, self->active, foe->card.id, foe->active,
                        foe[1].card.id, foe[1].active, grave, target, e[0], e[1], e[2], e[3], pad);
            if (!placed && self->card.id == 4507 && !self->active)
                placed = tick;
            if (placed && !revealed && d->turnCount == 19 && d->phase == 3 &&
                self->card.id == 4507 && self->active)
                revealed = tick;
            if (revealed && !flip && ((e[2] & 65535) == 4507 || (e[3] & 65535) == 4507))
                flip = tick;
            if (flip && !picked && d->selectionKind == 8 && d->selectionActive &&
                foe->card.id == 4768 && !grave && !target)
                picked = tick;
            /* The target is removed by the chain. Battle destruction
             * sends 4507 to its own grave only after the link closes. */
            if (picked && !removed && target && !foe->card.id && !grave)
                removed = tick;
            if (removed && !departed && grave && target && !e[0] && !e[1])
                departed = tick;
            CHECK(pc_finish_tick());
        }
    }
    CHECK(feof(stream) && !fclose(stream));
    fprintf(stderr, "4507 set %d revealed %d trigger %d selection %d removal %d\n",
            placed, revealed, flip, picked, removed);
    CHECK(placed && revealed > placed && flip >= revealed && picked > flip && removed > picked);
    CHECK(departed > removed && in_grave(&d->players[0], 4507) == 1 &&
          in_grave(&d->players[1], 4768) == 1);
    fprintf(stderr, "4507 grave %d\n", departed);
    CHECK(tick == 30000 && d->turnCount == 20 && d->players[0].lifePoints == 7100 &&
          d->players[1].lifePoints == 7800 && d->players[1].slots[3].card.id == 4058);
    return 0;
}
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
    case 3185: case 8414: case 8689: case 9035: case 9123:
    case 11400: case 12300: case 12700: case 13900: case 14400: case 15000:
    case 27400: case 28700: case 29200: case 29400: case 29600: case 30000: {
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
    const char *path_after = getenv("GX_AFTER_DICE");
    if (path_after) {
        CHECK(tick == 9600);
        keys = fopen(path_after, "r");
        CHECK(keys);
        int third_target = 0, discard = 0, recovery = 0;
        while (fscanf(keys, "%d %u", &next, &buttons) == 2) {
            CHECK(next > tick && next <= 15000 && buttons <= 1023);
            while (tick < next) {
                unsigned pad = ++tick == next ? buttons : 0;
                int done = pc_duel_step(pad, 0, 0, 0);
                CHECK(!done && !trace_board(duel, tick));
                if (!third_target && duel->turnCount == 8 && duel->phase == 3 &&
                    duel->selectedAction == 11 && duel->selectedId == 4060)
                    third_target = tick;
                if (third_target && !discard && duel->turnCount == 8 &&
                    duel->selectionKind == 9 && duel->selectionActive)
                    discard = tick;
                if (discard && !recovery && duel->turnCount == 9 &&
                    duel->selectedId == 4346 && duel->players[1].lifePoints == 7800)
                    recovery = tick;
                if (pad || tick % 100 == 0 || done)
                    fprintf(stderr, "after %d %u turn %u phase %u sel %d/%d action %d id %d hand %u LP %u/%u\n",
                            tick, pad, duel->turnCount, duel->phase, duel->selectionKind,
                            duel->selectionActive, duel->selectedAction, duel->selectedId,
                            duel->players[0].handCount, duel->players[0].lifePoints,
                            duel->players[1].lifePoints);
                CHECK(pc_finish_tick());
            }
        }
        CHECK(feof(keys) && !fclose(keys));
        CHECK(tick == 15000 && third_target && discard > third_target && recovery > discard);
        CHECK(duel->turnCount == 10 && duel->phase == 0 && duel->selectionActive &&
              duel->selectionKind == 1 && duel->players[0].handCount == 6 &&
              duel->players[0].lifePoints == 8000 && duel->players[1].lifePoints == 7800);
        printf("third target %d discard prompt %d recovery %d\n", third_target, discard, recovery);
        if (getenv("GX_FLIP_KEYS"))
            CHECK(!play_flip_turns(duel, getenv("GX_FLIP_KEYS")));
    }
    return 0;
}
