/* Shared deck, grave and selection providers. No synthetic providers.
 * A missing target or empty deck exercises only that branch. */
static int check_resolver_moves(void) {
    static const struct { u16 id, mode, result; } cases[] = {
        {0x14a6,0,0}, {0x146f,3,0}, {0x12de,0,0}, {0x146b,0,0},
        {0x1a04,3,0}, {0x159c,0,0}, {0x12a7,1,0}, {0x1462,0,127},
        {0x1717,0,120}, {0x1381,0,0}, {0x175c,0,0}, {0x13b2,1,0},
        {0x1857,0,0}, {0x196f,0,127}, {0x1811,0,0}, {0x1319,0,0},
        {0x18d2,3,0}, {0x1739,0,127}, {0x167a,0,127}, {0x1227,1,0},
        {0x19fe,2,0}, {0x1619,3,0}, {0x14e7,2,128}, {0x1687,2,0},
        {0x176c,1,0}, {0x1616,2,0}, {0x183b,3,127}, {0x1867,2,0},
        {0x1876,3,0}, {0x1a7d,2,120}
    };
    extern int data_ov002_022cd744[];
    PcCommandQueue *q = &data_ov002_022ce950;
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    for (unsigned side = 0; side < 2; ++side) {
        int saved = data_ov002_022cd744[side];
        data_ov002_022cd744[side] = 1;
        unsigned other = 1 - side;
        for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
            memset(d, 0, sizeof *d);
            memset(events, 0, sizeof *events);
            events->result = 128;
            *q = (PcCommandQueue){.active = 1};
            d->turnPlayer = side;
            unsigned id = cases[i].id;
            PcTrigger *t = events->entries;
            *t = (PcTrigger){.id = id, .side = side, .slot = 2, .index = 6 + side,
                             .mode = cases[i].mode};
            Ov002Player *own = &d->players[side], *opponent = &d->players[other];
            if (id == 0x146f || id == 0x12de || id == 0x19fe || id == 0x1867 || id == 0x1876)
                for (unsigned j = 0; j < 5; ++j)
                    own->slots[j].card.id = 5019;
            if (id == 0x13b2 || id == 0x183b)
                own->slots[2] = (Ov002Slot){.active = 1, .card = {.id = id, .index = 3, .player = side}};
            if (id == 0x14a6 || id == 0x1319)
                opponent->slots[1] = (Ov002Slot){.active = 1, .card = {.id = 5019, .player = other}};
            if (id == 0x1462) own->handCount = opponent->handCount = 1;
            if (id == 0x12a7) t->flag2 = 1;
            if (id == 0x1a04) {
                own->deckCount = 1;
                own->deck[0] = (Ov002CardWord){.id = 5019, .index = 3, .player = side};
            }
            unsigned grave = id == 0x14e7 ? other : side;
            unsigned copy = 6 + grave;
            if (id == 0x196f || id == 0x14e7 || id == 0x1687 || id == 0x1616) {
                d->players[grave].graveCount = 1;
                d->players[grave].grave[0] = (Ov002CardWord){.id = 5019, .index = 3, .player = grave};
                d->records[copy].id = 5019;
                t->target_base = 1;
                t->target_slots[0] = copy << 5;
            }
            const PcEffect *e = func_ov002_02257464(t);
            REQUIRE(e && e->resolve != Resolve_None);
            int result = pc_resolve_effect(t, NULL);
            if (result != cases[i].result)
                fprintf(stderr, "move %x side %u step %d expected %u\n", id, side, result, cases[i].result);
            REQUIRE(result == cases[i].result);
            events->result = result;
            switch (id) {
            case 0x14a6:
                REQUIRE(q->count == 2 && q->entries[0].number == (0x36 | (other << 15)) &&
                        q->entries[0].kind == 0x301 && q->entries[0].flags == 500 &&
                        q->entries[1].kind == 0x10b);
                break;
            case 0x1a04:
                REQUIRE(q->count == 3 && q->entries[0].number == (0x58 | (side << 15)) &&
                        q->entries[1].number == (0x29 | (side << 15)) && q->entries[1].id == copy &&
                        q->entries[2].number == (0x57 | (side << 15)) && q->entries[2].id == copy);
                break;
            case 0x13b2:
                REQUIRE(q->count == 1 && q->entries[0].kind == 0x2202 && q->entries[0].id == id);
                break;
            case 0x1739:
                REQUIRE(d->dialogResult == 0x60 && pc_resolve_effect(t, NULL) == 126);
                REQUIRE(d->requestValues[1] == 0x60);
                /* fall through */
            case 0x167a:
                REQUIRE(d->requestActive && d->requestKind == 18 && d->requestPlayer == (int)other &&
                        d->requestValues[0] == id);
                break;
            case 0x1462:
                REQUIRE(d->requestActive && d->requestKind == 6 && d->requestPlayer == (int)side &&
                        d->requestValues[0] == id && d->requestValues[1] == 1);
                break;
            case 0x1319:
                REQUIRE(d->requestActive && d->requestKind == 9 && d->requestPlayer == (int)other);
                break;
            case 0x183b:
                REQUIRE(d->requestActive && d->requestKind == 14 && d->requestPlayer == (int)side);
                break;
            case 0x196f:
                REQUIRE(pc_resolve_effect(t, NULL) == 127 && !t->target_base);
                /* fall through */
            case 0x14e7: case 0x1687: case 0x1616:
                REQUIRE(q->count && q->entries[0].number == 0x3f &&
                        q->entries[0].kind == ((copy << 6) | grave | 0x1c));
                if (id == 0x14e7) REQUIRE(!t->target_base && !pc_resolve_effect(t, NULL));
                if (id == 0x14e7 || id == 0x1687)
                    REQUIRE(q->count == 2 && q->entries[1].number == (0x54 | (grave << 15)));
                break;
            default:
                REQUIRE(!q->count);
            }
        }
        data_ov002_022cd744[side] = saved;
    }
    puts("EUR resolver moves: 30 effects, both sides, deck display, requests and four grave paths OK");
    return 0;
}
