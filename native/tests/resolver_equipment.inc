extern void Ov002_ChangeEquipTarget(int, int);

static int check_equipment(PcTrigger *t, PcTrigger *prev) {
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    PcCommandQueue *q = &data_ov002_022ce950;
    unsigned id = t->id, side = t->side, other = 1 - side;
    if (id == 0x17a8 || id == 0x15aa || id == 0x16e4) {
        for (unsigned j = 0; j < 2; ++j) {
            d->players[j].handCount = 1;
            d->players[j].hand[0] = (Ov002CardWord){.id = 5019, .index = 4, .player = j};
        }
    }
    int state = pc_resolve_effect(t, prev), expected = 0;
    switch (id) {
    case 0x17a8: expected = 0x80; break;
    case 0x18e8: case 0x1829: case 0x15aa: case 0x16a6: case 0x16e4:
    case 0x187d: case 0x138a: case 0x1818: case 0x1516: case 0x135b: case 0x1331:
        expected = 0x7f;
        break;
    case 0x198e: expected = 0x7e; break;
    case 0x151e: expected = 0x7d; break;
    case 0x17f4: expected = 0x78; break;
    case 0x1445: expected = 0x6f; break;
    case 0x149b: expected = 0x64; break;
    }
    if (state != expected)
        fprintf(stderr, "effect %04x side %u state %x expected %x\n", id, side, state, expected);
    REQUIRE(state == expected);
    events->result = state;
    switch (id) {
    case 0x1328: {
        /* New equip relation, with no former target. */
        const unsigned a = side | (5u << 8), b = other | (2u << 8);
        d->players[side].slots[5].card.id = 0x13ea;
        d->players[other].slots[2].card.id = 5019;
        Ov002_ChangeEquipTarget(a, b);
        unsigned matches = 0;
        for (unsigned i = 0; i < q->count; ++i) {
            const PcCommand *cmd = &q->entries[i];
            if ((cmd->number & 0x7fff) != 0x42) continue;
            REQUIRE(cmd->number == (side << 15 | 0x42));
            REQUIRE(cmd->kind == a && cmd->id == b && cmd->flags == 10);
            ++matches;
        }
        REQUIRE(matches == 1);
        break;
    }
    case 0x17a8:
        REQUIRE(q->count);
        d->players[side].handCount = 0;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7f);
        events->result = 0x7f;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7f);
        d->players[other].handCount = 0;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7e);
        break;
    case 0x15aa:
        REQUIRE(q->count);
        d->players[other].handCount = 0;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7e);
        break;
    case 0x16a6:
        REQUIRE(prev->flag1 && prev->flag2 && prev->flag3);
        REQUIRE(pc_resolve_effect(t, prev) == 0x7e);
        break;
    case 0x1331:
        REQUIRE(pc_resolve_effect(t, prev) == 0x7e);
        REQUIRE(q->count);
        break;
    case 0x1445:
        REQUIRE(pc_resolve_effect(t, prev) == 0x64);
        events->result = 0x64;
        REQUIRE(pc_resolve_effect(t, prev) == 0 && q->count);
        break;
    }
    return 0;
}
