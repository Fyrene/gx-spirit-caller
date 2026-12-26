/* Exercise the actual lookup and command sink. Guard cases intentionally
 * retain the previous index after the physical card has been replaced. */
static int check_resolver_batch(void) {
    PcCommandQueue *q = &data_ov002_022ce950;
    Ov002Duel *d = &data_ov002_022cf16c;
    static const struct { u16 id, mode, command, payload; } cases[] = {
        {0xfe0,2,0x27,0}, {0x1174,1,0x24,3000}, {0x130b,2,0x1c,1},
        {0x1841,2,0x55,1}, {0x10ac,3,0x36,0x202}, {0x1599,3,0x54,0x4567},
        {0xff9,1,0x2a,2}, {0x1048,1,0x54,0x4567}, {0x120e,1,0x3a,2},
        {0x12b4,1,0,0}, {0x1367,1,0,0}, {0x13ad,1,0x2a,2},
        {0x1532,1,0x56,2}, {0x1539,1,0,0}, {0x1628,1,0,0},
        {0x16bd,1,0x55,1}, {0x16d0,1,0,0}, {0x1257,0,0x36,0x10b},
        {0x12ce,0,0x36,0x10b}, {0x12f4,0,0,0}, {0x1302,0,0,0},
        {0x1316,0,0x22,23}, {0x131f,0,0x55,1}, {0x1368,0,0,0},
        {0x1407,0,0x36,0x110b}, {0x14b0,0,0,0}, {0x153c,0,0x36,0x110b},
        {0x162f,0,0x3c,2}, {0x166c,0,0x2a,2}, {0x18d5,0,0x36,0x310b},
        {0x1976,0,0x56,1}
    };
    for (unsigned side = 0; side < 2; ++side) {
        for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
            memset(d, 0, sizeof *d);
            memset(&data_ov002_022ce288, 0, sizeof data_ov002_022ce288);
            *q = (PcCommandQueue){.active = 1};
            d->turnPlayer = side;
            d->randomSeed = 0x01234567;
            unsigned id = cases[i].id;
            PcTrigger t = {.side = side, .slot = 2, .id = id, .mode = cases[i].mode,
                           .index = 6 + side};
            Ov002Slot *s = &d->players[side].slots[2];
            *s = (Ov002Slot){.card = {.id = id, .index = 3, .player = side}, .active = 1};
            if (id == 0x162f) {
                s->card.id = 0x1817;
                s->counter = 2;
            }
            if (id == 0x166c) t.flag2 = 1;
            if (id == 0x12ce) t.target_slots[0] = side;
            if (id == 0x1599 || id == 0x1841) t.target_slots[2] = 1;
            if (id == 0x1532) t.target_slots[2] = 2;
            if (id == 0x1367 || id == 0x1368 || id == 0x1539 || id == 0x12b4)
                ++s->card.index;
            if (id == 0x16bd) d->players[1-side].handCount = 6;
            if (id == 0x16d0) t.value = 9;
            if (id != 0x1628 && id != 0x12f4) {
                for (unsigned p = 0; p < 2; ++p) {
                    d->players[p].deckCount = 2;
                    d->players[p].deck[0].id = 5019;
                    d->players[p].deck[1].id = 4568;
                }
            }
            const PcEffect *e = func_ov002_02257464(&t);
            REQUIRE(e && e->resolve != Resolve_None);
            REQUIRE(!pc_resolve_effect(&t, NULL));
            unsigned owner = side;
            if (id == 0x1257 || id == 0x1407 || id == 0x153c) owner = 0;
            if (id == 0x1532 || id == 0x16bd || id == 0x18d5) owner ^= 1;
            unsigned command = cases[i].command;
            if (!command) {
                REQUIRE(!q->count && !d->requestActive);
                continue;
            }
            if (!q->count || q->entries[0].number != (command | (owner << 15)) ||
                q->entries[0].kind != cases[i].payload)
                fprintf(stderr, "resolver %x side %u count %u head %x %x\n", id, side,
                        q->count, q->entries[0].number, q->entries[0].kind);
            REQUIRE(q->count && q->entries[0].number == (command | (owner << 15)) &&
                    q->entries[0].kind == cases[i].payload);
            if (command == 0x36) REQUIRE(q->entries[0].id == id);
            if (command == 0x54) REQUIRE(q->entries[0].id == 0x123);
            if (command == 0x3a) REQUIRE(q->entries[0].id == 2);
            if (id == 0x162f) {
                REQUIRE(q->entries[0].id == (u16)-2);
            }
            if (id == 0x131f) {
                REQUIRE(q->count == 2 && q->entries[1].number == (0x24 | ((1-side) << 15)) &&
                        q->entries[1].kind == 1000);
            }
            if (id == 0x1976)
                REQUIRE(q->count == 2 && q->entries[1].number == (0x56 | ((1-side) << 15)));
        }
    }
    puts("EUR resolver batch: 31 resolutions for both sides OK");
    return 0;
}
