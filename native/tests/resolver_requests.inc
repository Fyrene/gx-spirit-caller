/* Exercise the catalog through the original selection and command providers. */
static int check_resolver_requests(void) {
    static const struct { u16 id, mode; } cases[] = {
        {0x1537,0}, {0x195d,0}, {0x15ff,0}, {0x1509,0}, {0x1a13,0},
        {0x13ee,0}, {0x1928,0}, {0x1840,0}, {0x10d6,2}, {0x1102,0},
        {0x1863,3}, {0x150d,1}, {0x158f,1}, {0x15b9,1}, {0x15c6,0},
        {0x15d9,1}, {0x13ad,2}, {0x1a1b,1}, {0x191e,3}, {0x172f,2},
        {0x17ab,0}, {0x17cc,2}, {0x17fc,0}, {0x186f,3}, {0x18bf,1},
        {0x1967,1}, {0x19bb,3}, {0x1a96,3}, {0x1a94,2}, {0x1afd,3}
    };
    extern int data_ov002_022cd744[];
    PcCommandQueue *q = &data_ov002_022ce950;
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    for (unsigned side = 0; side < 2; ++side) {
        int saved = data_ov002_022cd744[side];
        data_ov002_022cd744[side] = 1;
        unsigned other = side ^ 1;
        for (unsigned i = 0; i < sizeof cases / sizeof *cases; ++i) {
            unsigned id = cases[i].id;
            memset(d, 0, sizeof *d);
            memset(events, 0, sizeof *events);
            events->result = 128;
            *q = (PcCommandQueue){.active = 1};
            d->turnPlayer = side;
            PcTrigger *t = events->entries;
            *t = (PcTrigger){.id = id, .side = side, .slot = 2, .index = 6 + side,
                             .mode = cases[i].mode, .value = 6 + side};
            Ov002Player *own = &d->players[side], *opp = &d->players[other];
            Ov002CardWord card = {.id = 5019, .index = 3, .player = side};
            if (id == 0x195d) own->slots[2].card = card;
            if (id == 0x150d) t->rest[1] = side;
            if (id == 0x1a13 || id == 0x191e || id == 0x15c6)
                for (unsigned j = 0; j < 5; ++j) own->slots[j].card.id = 5019;
            if (id == 0x10d6) {
                own->graveCount = 1;
                own->grave[0] = card;
                d->records[t->index].id = card.id;
            }
            if (id == 0x15b9) {
                opp->deckCount = 1;
                opp->deck[0] = card;
                opp->deck[0].player = other;
            }
            const PcEffect *e = func_ov002_02257464(t);
            REQUIRE(e && e->resolve != Resolve_None);
            int result = pc_resolve_effect(t, NULL);
            unsigned head = q->count ? q->entries[0].number : 0;
            if (result != (id == 0x186f ? 127 : 0))
                fprintf(stderr, "request %x side %u returned %d\n", id, side, result);
            REQUIRE(result == (id == 0x186f ? 127 : 0));
            switch (id) {
            case 0x150d: case 0x1967:
                REQUIRE(d->requestActive && d->requestPlayer == (int)side &&
                        d->requestKind == 1 && d->requestValues[0] == 1);
                break;
            case 0x10d6:
                REQUIRE(head == 0x3f && q->entries[0].kind >> 6 == t->index);
                break;
            case 0x15b9:
                REQUIRE(head == (0x56 | (other << 15)) && q->entries[0].kind == 1);
                break;
            case 0x1840: case 0x15d9: case 0x1a1b: case 0x17ab:
                REQUIRE(head == (0x36 | ((id == 0x1a1b ? other : side) << 15)) &&
                        q->entries[0].id == id && q->entries[0].kind == (id == 0x15d9 ? 0x40b : 0x10b));
                break;
            case 0x19bb:
                REQUIRE(q->count >= 2 && q->entries[0].kind == 500 &&
                        q->entries[1].number == 0x36 && q->entries[1].id == id);
                break;
            case 0x186f:
                REQUIRE(d->dialogResult == 0 || d->dialogResult == 1);
                events->result = result;
                REQUIRE(pc_resolve_effect(t, NULL) == 126 && d->requestActive);
                REQUIRE(d->requestKind == 21 && d->requestValues[0] == t->slot &&
                        d->requestValues[1] == (1 | (d->dialogResult << 8)));
                events->result = 126;
                for (unsigned hit = 0; hit < 2; ++hit) {
                    d->replyValues[1] = hit;
                    *q = (PcCommandQueue){.active = 1};
                    REQUIRE(!pc_resolve_effect(t, NULL) && q->count == 1);
                    REQUIRE(q->entries[0].number == (0x25 | ((hit ? other : side) << 15)) &&
                            q->entries[0].kind == 1000 && q->entries[0].flags == id);
                }
                break;
            default:
                REQUIRE(!q->count && !d->requestActive);
                if (id == 0x13ee) {
                    opp->slots[2] = (Ov002Slot){.card = {.id = 5019, .player = other, .index = 3},
                                                .active = 1};
                    t->target_count = 1;
                    t->target_slots[0] = other | 4 | ((6 + other) << 5);
                    REQUIRE(!pc_resolve_effect(t, NULL) && q->count == 1);
                    REQUIRE(q->entries[0].number == (0x36 | (other << 15)) &&
                            q->entries[0].kind == 0x202 && q->entries[0].id == id &&
                            q->entries[0].flags == 700);
                }
            }
        }
        data_ov002_022cd744[side] = saved;
    }
    puts("EUR requests: 30 effects, both sides, draws, grave, deck and coin selection OK");
    return 0;
}
