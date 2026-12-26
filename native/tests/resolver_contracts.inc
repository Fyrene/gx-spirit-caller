/* Probe only through the catalog. Missing/changed targets must not
 * generate commands even for the routines that ignore the output pair. */
static int check_resolver_contracts(void) {
    static const struct { u16 id, mode, result, first; } cases[] = {
        {0x1612,1,0,0}, {0x1494,1,127,0}, {0x130a,0,0,0x34}, {0x151c,0,0,0},
        {0x175f,0,0,0}, {0x169c,0,0,0x36}, {0x1153,3,127,0}, {0x1282,1,0,0x2a},
        {0x1a34,0,0,0x26}, {0x12a3,1,0,0}, {0x11f5,1,127,0}, {0x12c5,0,127,0},
        {0x171c,0,0,0x26}, {0x14f7,0,0,0}, {0x1669,0,0,0}, {0x10e6,0,0,0},
        {0x11b1,1,0,0x55}, {0x137b,0,0,0x52}, {0x16de,1,0,0}, {0x12e7,0,0,0},
        {0x1996,1,127,0}, {0x1119,3,0,0x36}, {0x12a9,1,0,0x34}, {0x1352,0,0,0x24},
        {0x16c6,1,0,0x22}, {0x1415,2,0,0}, {0x16a1,0,0,0x36}, {0x159f,0,0,0x36},
        {0x12c4,0,0,0x1b}, {0x1548,0,0,0x55}, {0x140f,0,0,0},
        {0x1913,3,0,0}, {0x1493,0,0,0x36}, {0x14b9,3,0,0}, {0x13bd,1,0,0x36}
    };
    extern int data_ov002_022cd744[];
    Ov002Duel *d = &data_ov002_022cf16c;
    PcCommandQueue *q = &data_ov002_022ce950;
    for (unsigned side = 0; side < 2; ++side) {
        int saved = data_ov002_022cd744[side];
        data_ov002_022cd744[side] = 1;
        unsigned other = side ^ 1;
        for (unsigned i = 0; i < sizeof cases / sizeof *cases; ++i) {
            unsigned id = cases[i].id;
            memset(d, 0, sizeof *d);
            memset(&data_ov002_022ce288, 0, sizeof data_ov002_022ce288);
            data_ov002_022ce288.result = 128;
            *q = (PcCommandQueue){.active = 1};
            d->turnPlayer = side;
            d->turnCount = 9;
            PcTrigger *t = data_ov002_022ce288.entries;
            *t = (PcTrigger){.id = id, .side = side, .slot = 2, .index = 6 + side, .mode = cases[i].mode};
            const PcEffect *e = func_ov002_02257464(t);
            REQUIRE(e && e->resolve != Resolve_None);
            if (id == 0x130a || id == 0x1119 || id == 0x12a9 || id == 0x12c4) {
                Ov002Slot *s = &d->players[other].slots[2];
                *s = (Ov002Slot){.card = {.id = 5019, .player = other, .index = 4}, .active = 1};
                t->target_count = 1;
                t->target_slots[0] = other | 4 | ((6 + other) << 5);
                REQUIRE(!pc_resolve_effect(t, NULL) && !q->count);
                s->card.index = 3;
            }
            if (id == 0x11b1 || id == 0x1548) {
                Ov002Player *p = &d->players[id == 0x1548 ? side : other];
                p->deckCount = 2;
                p->deck[0].id = 5019;
                p->deck[1].id = 4568;
            }
            int result = pc_resolve_effect(t, NULL);
            unsigned first = q->count ? q->entries[0].number & 0x7fff : 0;
            if (result != cases[i].result || first != cases[i].first)
                fprintf(stderr, "contract %x side %u result %d head %x count %u\n",
                        id, side, result, first, q->count);
            REQUIRE(result == cases[i].result && first == cases[i].first);
            if (!first) REQUIRE(!q->count);
            if (id == 0x1494) REQUIRE(d->requestActive && d->requestKind == 22);
            if (id == 0x1a34 || id == 0x171c) {
                unsigned lp = id == 0x1a34 ? 3000 : 0;
                REQUIRE(q->count == 2 && q->entries[0].kind == lp && q->entries[1].kind == lp &&
                        q->entries[0].number == (0x26 | (side << 15)) &&
                        q->entries[1].number == (0x26 | (other << 15)));
            }
            if (id == 0x137b)
                REQUIRE(q->count == 2 && q->entries[1].number == 10 && q->entries[1].kind == 60);
            if (id == 0x12c4)
                REQUIRE(q->count == 2 && q->entries[0].number == (0x1b | (other << 15)) &&
                        q->entries[1].number == (0x1c | (side << 15)));
            if (id == 0x1548)
                REQUIRE(q->count == 3 && q->entries[1].number == (0x55 | (side << 15)) &&
                        q->entries[2].kind == 0x410b && q->entries[2].id == id);
            if (first == 0x36 && id != 0x1119) {
                unsigned who = id == 0x16a1 || id == 0x13bd ? other : side;
                unsigned duration = id == 0x13bd ? 17 : id == 0x1493 ? 4 : 5;
                REQUIRE(q->entries[0].number == (0x36 | (who << 15)) &&
                        q->entries[0].kind == ((duration << 8) | 11) && q->entries[0].id == id);
            }
        }
        data_ov002_022cd744[side] = saved;
    }
    puts("EUR resolver contracts: 35 effects, both sides, stale targets, LP and phase durations OK");
    return 0;
}
