static int check_prompts(PcTrigger *t, PcTrigger *prev) {
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    unsigned id = t->id, side = t->side, other = 1 - side;
    if (id == 0x1544 || id == 0x153f || id == 0x1519 || id == 0x16d3 || id == 0x15e8) {
        for (unsigned j = 0; j < 2; ++j) {
            d->players[j].handCount = 1;
            d->players[j].hand[0] = (Ov002CardWord){.id = 5019, .index = 4, .player = j};
        }
    }
    if (id == 0x159a || id == 0x132f) {
        d->players[side].deckCount = 6;
        for (unsigned j = 0; j < 6; ++j)
            d->players[side].deck[j] = (Ov002CardWord){.id = 5019, .index = j, .player = side};
    }
    int state = pc_resolve_effect(t, prev);
    int expected = 0;
    switch (id) {
    case 0x1315:
        expected = 0x6e;
        break;
    case 0x16d3:
        expected = 0x78;
        break;
    case 0x1544: case 0x137f: case 0x153f: case 0x132f: case 0x159a:
    case 0x1436: case 0x15e8: case 0x1519: case 0x16df: case 0x1a18:
        expected = 0x7f;
        break;
    }
    if (state != expected)
        fprintf(stderr, "effect %04x side %u state %x expected %x\n", id, side, state, expected);
    REQUIRE(state == expected);
    if (id == 0x1315) {
        events->result = state;
        REQUIRE(pc_resolve_effect(t, prev) == 0x64);
        events->result = 0x64;
        REQUIRE(pc_resolve_effect(t, prev) == 0);
    }
    if (id == 0x132f) {
        /* Resume after the list has placed the selected cards on top. */
        static const u16 cards[5] = {5019, 4568, 4815, 4816, 5019};
        for (unsigned j = 0; j < 5; ++j) d->players[side].deck[j].id = cards[j];
        d->requestValues[6] = 0xbeef;
        events->result = 0x7d;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7c);
        REQUIRE(d->requestPlayer == (int)other && d->requestKind == 15 && d->requestActive);
        REQUIRE(d->requestValues[0] == id && d->requestValues[6] == 0xbeef);
        REQUIRE(!memcmp(d->requestValues + 1, cards, sizeof cards));
        d->replyValues[0] = cards[1];
        events->result = 0x7c;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7b);
    }
    if (id == 0x159a)
        REQUIRE(d->requestKind == 23 && d->requestPlayer == (int)other && d->requestValues[0] == id);
    if (id == 0x16d3) {
        t->target_slots[0] = 5019;
        d->replyValues[0] = 7;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7e);
        REQUIRE(d->replyValues[0] == 0);
        events->result = 0x7e;
        REQUIRE(pc_resolve_effect(t, prev) == 0x64);
    }
    if (id == 0x12fd) REQUIRE(prev->flag1 && prev->flag2 && prev->flag3);
    if (id == 0x1544 || id == 0x137f || id == 0x153f || id == 0x159a) {
        d->replyValues[0] = id == 0x159a ? 4 : 0;
        events->result = state;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7e);
        if (id == 0x137f || id == 0x153f) {
            d->replyValues[1] = 1;
            events->result = 0x7e;
            REQUIRE(pc_resolve_effect(t, prev) == 0x7d);
        }
    }
    if (id == 0x16df) {
        events->result = state;
        REQUIRE(pc_resolve_effect(t, prev) == 0x78);
    }
    if (id == 0x1436) {
        events->result = state;
        REQUIRE(pc_resolve_effect(t, prev) == 0);
        REQUIRE(!d->players[other].graveCount);
    }
    return 0;
}
