static int check_transfer(PcTrigger *t, PcTrigger *prev) {
    Ov002Duel *d = &data_ov002_022cf16c;
    PcCommandQueue *q = &data_ov002_022ce950;
    unsigned id = t->id, side = t->side, other = 1 - side;
    if (id == 0x169d || id == 0x192f || id == 0x1946) {
        unsigned player = id == 0x192f ? other : side;
        unsigned cards[] = {0x1681, 0x16b3, 0x16b4};
        if (id == 0x192f) cards[0] = 0x12ea;
        if (id == 0x169d) t->target_slots[0] = cards[0];
        Ov002Player *p = &d->players[player];
        p->deckCount = id == 0x1946 ? 3 : 1;
        for (unsigned j = 0; j < p->deckCount; ++j) {
            p->deck[j] = (Ov002CardWord){.id = cards[j], .index = j + 3, .player = player};
            d->records[(j + 3) * 2 + player].id = cards[j];
        }
    }
    if (id == 0x16b9) {
        Ov002Slot *s = &d->players[side].slots[2];
        *s = (Ov002Slot){.active = 1, .card = {.id = id, .index = 4, .player = side}};
        REQUIRE(!pc_resolve_effect(t, prev) && !d->leavingSlots && !q->count);
        s->card.index = 3;
    }
    int state = pc_resolve_effect(t, prev);
    int expected = 0;
    switch (id) {
    case 0x14ee: case 0x19df: case 0x1922: case 0x114f: case 0x1531: case 0x1796:
        expected = 127;
        break;
    case 0x1474: expected = 126; break;
    case 0x1946: expected = 100; break;
    case 0x139d: case 0x15e0: case 0x19ec: expected = 120; break;
    }
    REQUIRE(state == expected);
    if (id == 0x169d || id == 0x192f || id == 0x1946) {
        unsigned player = id == 0x192f ? other : side;
        unsigned count = id == 0x1946 ? 3 : 1;
        unsigned base = id == 0x1946 ? 0 : 2;
        REQUIRE(q->count == base + 2 * count);
        if (base) {
            REQUIRE(q->entries[0].number == (0x58 | player << 15));
            REQUIRE(q->entries[1].number == (0x29 | player << 15));
        }
        for (unsigned j = 0; j < count; ++j) {
            unsigned copy = (3 + j) * 2 + player;
            PcCommand move = q->entries[base + j * 2], after = q->entries[base + j * 2 + 1];
            REQUIRE(move.number == 0x3f && move.kind == (0x1a | player | copy << 6));
            REQUIRE(move.id == (0x16 | player));
            if (id == 0x192f) {
                REQUIRE(after.number == (0x22 | player << 15) && after.kind == 2 && after.id == 1);
            } else {
                REQUIRE(after.number == (0x51 | player << 15) && after.kind == copy);
            }
        }
        if (id == 0x1946) {
            data_ov002_022ce288.result = state;
            REQUIRE(!pc_resolve_effect(t, prev) && q->count == 7);
            REQUIRE(q->entries[6].number == (0x54 | side << 15));
        }
    } else if (id == 0x16b9 || id == 0x17f6 || id == 0x1594 || id == 0x15e0) {
        unsigned i = id == 0x16b9;
        if (i) {
            REQUIRE(d->leavingSlots == (1u << (side * 16 + 2)));
            REQUIRE(q->entries[0].number == (0x33 | side << 15) && q->entries[0].kind == 2);
        }
        REQUIRE(q->count == i + 1 && q->entries[i].number == (0x36 | side << 15));
        REQUIRE(q->entries[i].kind == 0x10b && q->entries[i].id == id);
    } else {
        REQUIRE(!q->count);
    }
    if (id == 0x1531) {
        unsigned copy = 6 + other;
        REQUIRE(d->requestActive && d->requestKind == 15 && d->requestPlayer == (int)other);
        d->players[other].deckCount = 1;
        d->players[other].deck[0] = (Ov002CardWord){.id = 5019, .index = 3, .player = other};
        d->records[copy].id = 5019;
        d->replyValues[0] = 1;
        d->replyValues[1] = copy;
        data_ov002_022ce288.result = state;
        REQUIRE(pc_resolve_effect(t, prev) == 125 && q->count == 1);
        REQUIRE(q->entries[0].number == 0x3f && q->entries[0].kind == (copy << 6 | 0x1a | other));
        REQUIRE(q->entries[0].id == (0x5c | other) && q->entries[0].flags == 1);
        data_ov002_022ce288.result = 125;
        REQUIRE(!pc_resolve_effect(t, prev) && q->count == 2);
        REQUIRE(q->entries[1].number == (0x54 | other << 15));
    }
    return 0;
}
