/* Initial command, guard or first yield. Cases below with additional
 * stages feed replies at the same boundary as the request manager. */
static int check_resolver_steps(void) {
    static const struct { u16 id, mode, result, command; } cases[] = {
        {0x14f6,2,127,0}, {0x16db,0,127,0}, {0x131e,0,0,0x36},
        {0x1325,0,0,0}, {0x1a6b,0,0,0}, {0x10ef,0,0,0},
        {0x1354,1,127,0x2a}, {0x1356,0,127,0}, {0x106d,2,127,0},
        {0x13b4,1,127,0}, {0x1a99,0,127,0}, {0x182e,1,0,0},
        {0x1684,3,0,0x36}, {0x1380,0,0,0}, {0x13b1,1,0,0x36},
        {0x17ee,1,0,0x3a}, {0x1482,3,0,0x36}, {0x14d4,0,0,0x36},
        {0x128e,1,0,0x3c}, {0x16cb,1,0,0x36}, {0x1737,1,127,0},
        {0x1835,1,0,0}, {0x1839,1,127,0x55}, {0x19bf,1,127,0},
        {0x1a1d,1,0,0x3a}, {0x1a65,1,0,0x26}, {0x1a92,1,0,0},
        {0x1aef,3,0,0x3d}, {0x1b5a,0,127,0x55}, {0x1543,2,0,0}
    };
    extern int data_ov002_022cd744[];
    PcCommandQueue *q = &data_ov002_022ce950;
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    for (unsigned side = 0; side < 2; ++side) {
        int saved = data_ov002_022cd744[side];
        data_ov002_022cd744[side] = 1;
        for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
            unsigned id = cases[i].id;
            memset(d, 0, sizeof *d);
            memset(events, 0, sizeof *events);
            events->result = 128;
            *q = (PcCommandQueue){.active = 1};
            d->turnPlayer = side;
            PcTrigger *t = events->entries;
            *t = (PcTrigger){.id = id, .side = side, .slot = 2, .index = 6 + side,
                             .mode = cases[i].mode};
            Ov002Slot *s = &d->players[side].slots[2];
            *s = (Ov002Slot){.card = {.id = id, .index = 3, .player = side}, .active = 1};
            for (unsigned p = 0; p < 2; ++p) {
                d->players[p].lifePoints = 7999;
                d->players[p].deckCount = 1;
                d->players[p].deck[0].id = 5019;
            }
            if (id == 0x131e) *s = (Ov002Slot){0};
            if (id == 0x1354) s->flags = 1u << 5;
            if (id == 0x1380) d->flags = 1;
            if (id == 0x17ee || id == 0x1aef) {
                t->target_base = 1;
                t->target_slots[0] = 0x300 | side;
            }
            if (id == 0x1482) t->target_slots[0] = 3;
            if (id == 0x128e) s->card.id = 0x1817;
            if (id == 0x1835 || id == 0x1a92) ++s->card.index;
            if (id == 0x1a1d) s->counter = 79;
            if (id == 0x1543)
                for (unsigned j = 0; j < 5; ++j)
                    d->players[side].slots[j].card.id = 5019;
            const PcEffect *e = func_ov002_02257464(t);
            REQUIRE(e && e->resolve != Resolve_None);
            int result = pc_resolve_effect(t, NULL);
            unsigned owner = id == 0x1684 ? 0 : side ^ (id == 0x13b1 || id == 0x1a65);
            unsigned expected = cases[i].command ? cases[i].command | (owner << 15) : 0;
            unsigned actual = q->count ? q->entries[0].number : 0;
            if (actual != expected || result != cases[i].result)
                fprintf(stderr, "effect %x side %u result %d command %x expected %x\n",
                        id, side, result, actual, expected);
            REQUIRE(actual == expected && result == cases[i].result);
            if (id == 0x1482) REQUIRE(q->entries[0].flags == 900);
            if (id == 0x1a1d) REQUIRE(q->entries[0].id == 7);
            if (id == 0x1a65) REQUIRE(q->entries[0].kind == 4000);
            if (id == 0x17ee)
                REQUIRE(q->count == 2 && q->entries[0].id == (side ? 0 : 8) &&
                        q->entries[0].flags == (side ? 8 : 0));
            if (id == 0x17ee) {
                t->target_base = 3;
                t->target_slots[0] = 0x100;
                t->target_slots[1] = 0x201;
                t->target_slots[2] = 0x400;
                REQUIRE(!pc_resolve_effect(t, NULL) && q->count == 4 &&
                        q->entries[2].id == 18 && q->entries[2].flags == 4);
                t->id = 0x1aa9;
                t->mode = 0;
                REQUIRE(!pc_resolve_effect(t, NULL) && q->count == 6 &&
                        q->entries[4].id == 0 && q->entries[4].flags == 22);
            }
            if (id == 0x14f6 || id == 0x1737)
                REQUIRE(d->requestActive && d->requestKind == 22 && d->requestPlayer == (int)side);
            events->result = result;
            if (id == 0x1737) {
                d->requestActive = 0;
                d->replyValues[0] = 4;
                REQUIRE(!pc_resolve_effect(t, NULL) && q->count == 1 &&
                        q->entries[0].kind == 0x302 && q->entries[0].flags == 800);
            }
            if (id == 0x106d) {
                events->result = pc_resolve_effect(t, NULL);
                REQUIRE(events->result == 126 && q->count == 1 && q->entries[0].kind == 1);
                REQUIRE(!pc_resolve_effect(t, NULL) && q->count == 2 &&
                        q->entries[1].number == ((side << 15) | 0x54));
            }
            if (id == 0x16db) {
                const int steps[] = {120, 127, 120, 0};
                for (unsigned j = 0; j < 4; ++j) {
                    events->result = pc_resolve_effect(t, NULL);
                    REQUIRE(events->result == steps[j]);
                }
            }
        }
        data_ov002_022cd744[side] = saved;
    }
    puts("EUR resolver steps: 30 effects, both sides, grave walk, die roll and shuffle OK");
    return 0;
}
