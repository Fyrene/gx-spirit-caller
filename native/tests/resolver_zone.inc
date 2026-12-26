/* Paired players exercise the first dispatch of each zone effect. */
static int check_resolver_zone(void) {
    static const struct { u16 id, mode; } cases[] = {
        {0x1844,0},{0x1514,0},{0x1466,2},{0x1656,1},{0x1685,1},{0x13fe,0},
        {0x1a19,0},{0x1664,0},{0x19e1,0},{0x1231,0},{0x1afb,0},{0x1984,2},
        {0x12ea,0},{0x1420,0},{0x1579,0},{0x1924,0},{0x151a,1},{0x132b,0},
        {0x1138,3},{0x14e9,2},{0x1294,2},{0x1310,1},{0x13e3,2},{0x1446,0},
        {0x1449,2},{0x14c9,1},{0x1181,2},{0x1700,1},{0x1799,2},{0x17c3,2},
        {0x1820,3},{0x1887,0},{0x1973,0},{0x1a59,1},{0x1a6d,1}
    };
    PcCommandQueue *q = &data_ov002_022ce950;
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    Ov002Battle saved = gOv002_Battle;
    for (unsigned side = 0; side < 2; ++side) {
        unsigned other = 1 - side;
        for (unsigned i = 0; i < sizeof cases / sizeof *cases; ++i) {
            unsigned id = cases[i].id;
            memset(d, 0, sizeof *d);
            memset(events, 0, sizeof *events);
            events->result = 128;
            *q = (PcCommandQueue){.active = 1};
            d->turnPlayer = side;
            gOv002_Battle = (Ov002Battle){.player = side, .other = other, .slot = 2, .otherSlot = 2};
            gOv002_Battle.sides[side].player = other;
            gOv002_Battle.sides[side].slot = 2;
            gOv002_Battle.sides[side].packed = 6 + other;
            PcTrigger *t = &events->entries[32], *prev = t - 1;
            *t = (PcTrigger){.id = id, .side = side, .slot = 2, .index = 6 + side,
                             .mode = cases[i].mode};
            *prev = (PcTrigger){.id = 0x12ea, .side = other, .slot = 5, .index = 6 + other};
            const PcEffect *e = func_ov002_02257464(t);
            REQUIRE(e && e->resolve != Resolve_None);
            unsigned victim = id == 0x1a6d ? side : other;
            unsigned slot = id == 0x19e1 ? 5 : 2;
            int returning = id == 0x1a6d || id == 0x1310 || id == 0x19e1;
            if (returning) {
                Ov002Slot *s = &d->players[victim].slots[slot];
                *s = (Ov002Slot){.active = 1, .card = {.id = slot == 5 ? 0x12ea : 5019,
                                                       .player = victim, .index = 4}};
                REQUIRE(!pc_resolve_effect(t, prev) && !d->leavingSlots && !q->count);
                s->card.index = 3;
            }
            if (id == 0x1799) {
                d->players[side].graveCount = 1;
                d->players[side].grave[0] = (Ov002CardWord){.id = id, .index = 3, .player = side};
            }
            int state = pc_resolve_effect(t, prev);
            REQUIRE(state == (id == 0x1a19 ? 0x78 :
                              id == 0x1231 || id == 0x17c3 ? 0x7f : 0));
            if (id == 0x1799) {
                REQUIRE(q->count == 2 && q->entries[0].number == 0x3f);
                REQUIRE(q->entries[0].kind == (((6 + side) << 6) | side | 0x1c));
                REQUIRE(q->entries[0].id == (side | (11u << 1)));
            } else if (id == 0x1a19 || id == 0x1984) {
                REQUIRE(q->count == 1 && q->entries[0].number ==
                        ((side << 15) | (id == 0x1984 ? 0x36u : 0x52u)));
            } else if (!returning) {
                REQUIRE(!q->count);
            }
            if (returning) {
                REQUIRE(d->leavingSlots == (1u << (slot + victim * 16)));
                unsigned moves = 0;
                for (unsigned j = 0; j < q->count; ++j) {
                    PcCommand cmd = q->entries[j];
                    /* Flags zero select the packed transfer command. */
                    REQUIRE((cmd.number & 0x7fff) != 0x31);
                    if (cmd.number != 0x40) continue;
                    REQUIRE(cmd.kind == (victim | slot << 1));
                    REQUIRE(cmd.id == (victim | (id == 0x1a6d ? 13u : 11u) << 1));
                    ++moves;
                }
                REQUIRE(moves == 1);
            }
        }
    }
    gOv002_Battle = saved;
    puts("EUR zones: 35 effects, both sides, prior link, stale copies, hand and deck OK");
    return 0;
}
