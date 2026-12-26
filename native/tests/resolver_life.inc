/* Signed LP changes are calculated before any commands are submitted.
 * Keep distinct expectations for healing, self damage and opponent damage. */
static int check_resolver_life(void) {
    static const struct { u16 id, mode; int own, other; } cases[] = {
        {0x1abc,1,0,0}, {0x175b,0,0,0}, {0x17a5,0,0,0}, {0x1ab0,1,0,-300},
        {0x14e0,0,0,-800}, {0x1b1e,0,0,0}, {0x1802,1,0,0}, {0x195f,0,0,0},
        {0x1459,2,200,0}, {0x13cb,1,0,0}, {0x14e1,0,0,0}, {0x156c,2,0,0},
        {0x11cf,1,-300,0}, {0x128d,3,0,0}, {0x143e,1,0,-100}, {0x14c7,3,0,0},
        {0x1524,1,0,0}, {0x1561,3,0,0}, {0x173f,3,0,-1300}, {0x1752,1,0,0},
        {0x1758,3,0,0}, {0x1866,1,0,0}, {0x188f,2,0,0}, {0x18d6,0,0,0},
        {0x1911,1,0,0}, {0x1954,1,0,0}, {0x19d0,1,0,0}, {0x19d3,1,0,-1500},
        {0x19f0,1,0,-1000}, {0x1a22,1,0,0}, {0x1aae,1,0,0}, {0x1b2c,2,0,0}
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
            gOv002_Battle.sides[other].player = other;
            gOv002_Battle.sides[other].slot = 2;
            gOv002_Battle.sides[other].packed = 6 + other;
            PcTrigger *t = &events->entries[32];
            *t = (PcTrigger){.id = id, .side = side, .slot = 2, .index = 6 + side,
                             .mode = cases[i].mode};
            PcTrigger *prev = t - 1;
            *prev = (PcTrigger){.id = 5019, .side = other, .slot = 2, .index = 6 + other};
            Ov002Player *own = &d->players[side], *opp = &d->players[other];
            own->lifePoints = 8000;
            opp->lifePoints = 6700;
            own->deckCount = 2;
            own->deck[0].id = 5019;
            own->deck[1].id = 4568;
            if (id == 0x1459) {
                own->graveCount = 1;
                own->grave[0] = (Ov002CardWord){.id = id, .player = side, .index = 3};
            }
            if (id == 0x14e0) t->rest[3] = 1;
            if (id == 0x11cf) t->kind = 2;
            if (id == 0x19d3) {
                t->kind = 22;
                t->value = 6 + other;
                d->records[t->value].id = 5019;
            }
            if (id == 0x173f)
                own->slots[10] = (Ov002Slot){.active = 1, .card = {.id = 0x175e, .player = side}};
            if (id == 0x19f0 || id == 0x1a22 || id == 0x14c7)
                own->slots[2] = (Ov002Slot){.active = 1, .card = {.id = id, .index = 3, .player = side}};
            if (id == 0x1524 || id == 0x1752 || id == 0x13cb)
                opp->slots[2] = (Ov002Slot){.active = 1, .card = {.id = 5019, .index = 3, .player = other}};
            const PcEffect *e = func_ov002_02257464(t);
            REQUIRE(e && e->resolve != Resolve_None);
            int state = pc_resolve_effect(t, prev);
            REQUIRE(state == (id == 0x18d6 ? 127 : 0));
            int delta[2] = {0};
            for (unsigned j = 0; j < q->count; ++j) {
                PcCommand cmd = q->entries[j];
                unsigned op = cmd.number & 0x7fff;
                if (op == 0x24 || op == 0x25)
                    delta[cmd.number >> 15] += op == 0x24 ? cmd.kind : -cmd.kind;
            }
            if (delta[side] != cases[i].own || delta[other] != cases[i].other)
                fprintf(stderr, "life %x side %u changes %d/%d\n", id, side, delta[side], delta[other]);
            REQUIRE(delta[side] == cases[i].own && delta[other] == cases[i].other);
            if (id == 0x14c7) REQUIRE(prev->flag2 && !t->flag2);
            if (id == 0x1911 || id == 0x1a22)
                REQUIRE(q->count && q->entries[0].number == (0x55 | (side << 15)));
            if (id == 0x1524 || id == 0x1752) REQUIRE(d->leavingSlots == (4u << (16 * other)));
            if (id == 0x13cb)
                REQUIRE(q->count && q->entries[0].number == (0x36 | (other << 15)) &&
                        q->entries[0].kind == 0x202 && q->entries[0].id == id);
        }
    }
    gOv002_Battle = saved;
    puts("EUR life: 32 effects, both sides, 200 recovery, 100 to 1500 damage and battle slots OK");
    return 0;
}
