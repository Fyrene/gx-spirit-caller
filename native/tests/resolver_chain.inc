/* A real adjacent record is supplied to all chain callbacks. Verify the
 * direction of mutations as well as the state returned to the chain. */
static int check_resolver_chain(void) {
    static const struct { u16 id, mode, state; } cases[] = {
        {0x1536,0,127}, {0x1b23,0,0}, {0x1a61,2,0}, {0x151d,0,127},
        {0x18ec,2,0}, {0x1a42,0,0}, {0x1931,1,0}, {0x13c7,2,0},
        {0x14a7,0,127}, {0x148e,0,0}, {0x12fa,0,125}, {0x1175,2,0},
        {0x1511,2,0}, {0x1642,2,0}, {0x1327,0,0}, {0x1365,0,127},
        {0x13a7,3,0}, {0x13a1,2,0}, {0x1835,3,0}, {0x1476,1,0},
        {0x14ab,2,127}, {0x14b6,3,0}, {0x164f,2,0}, {0x156b,2,0},
        {0x168f,2,0}, {0x1951,2,127}, {0x1791,1,0}, {0x183d,2,0},
        {0x1953,3,0}, {0x1a95,1,0}
    };
    extern int data_ov002_022cd744[];
    PcCommandQueue *q = &data_ov002_022ce950;
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    for (unsigned side = 0; side < 2; ++side) {
        unsigned other = side ^ 1;
        int saved = data_ov002_022cd744[side];
        data_ov002_022cd744[side] = 1;
        for (unsigned i = 0; i < sizeof cases / sizeof *cases; ++i) {
            unsigned id = cases[i].id;
            memset(d, 0, sizeof *d);
            memset(events, 0, sizeof *events);
            events->result = 128;
            *q = (PcCommandQueue){.active = 1};
            d->turnPlayer = side;
            PcTrigger *prev = events->entries, *t = prev + 1;
            *prev = (PcTrigger){.id = 5019, .side = other, .slot = 5, .index = 6 + other};
            *t = (PcTrigger){.id = id, .side = side, .slot = 2, .mode = cases[i].mode,
                             .index = 6 + side};
            const PcEffect *effect = func_ov002_02257464(t);
            REQUIRE(effect && effect->resolve != Resolve_None);
            Ov002Player *own = &d->players[side], *opp = &d->players[other];
            Ov002CardWord card = {.id = 5019, .player = other, .index = 3};
            if (id == 0x151d) {
                opp->graveCount = 1;
                opp->grave[0] = card;
            }
            if (id == 0x14ab) {
                opp->handCount = 1;
                opp->hand[0] = card;
            }
            if (id == 0x1327 || id == 0x14b6 || id == 0x1b23) {
                opp->slots[5].card = card;
                t->target_count = 1;
                t->target_slots[0] = other | 10 | ((6 + other) << 5);
            }
            if (id == 0x1835 || id == 0x13a7) {
                own->slots[2] = (Ov002Slot){.active = 1, .card = {.id = id, .index = 3, .player = side}};
                t->rest[3] = 2;
            }
            if (id == 0x1175 || id == 0x1b23) {
                own->deckCount = 2;
                own->deck[0].id = own->deck[1].id = 5019;
                opp->deckCount = 1;
                opp->deck[0] = card;
            }
            if (id == 0x13a1 || id == 0x1642 || id == 0x164f || id == 0x18ec ||
                id == 0x1a61 || id == 0x168f || id == 0x1791 || id == 0x156b)
                for (unsigned j = 0; j < 5; ++j) own->slots[j].card.id = 5019;
            int state = pc_resolve_effect(t, prev);
            if (state != cases[i].state)
                fprintf(stderr, "chain %x side %u result %d count %u\n", id, side, state, q->count);
            REQUIRE(state == cases[i].state);
            REQUIRE(prev->id == 5019 && prev->side == other && t->id == id);
            if (id == 0x1327) REQUIRE(prev->rest[1] == t->target_slots[0]);
            if (id == 0x1b23 || id == 0x14b6) {
                REQUIRE(prev->flag2 && !t->flag2 && q->count >= 2);
                REQUIRE((opp->slots[5].flags & 64) && q->entries[0].number == (0x2a | (other << 15)) &&
                        q->entries[0].kind == 5 && q->entries[0].id == 6 && q->entries[0].flags == 1);
                REQUIRE(q->entries[1].number == (0x43 | (other << 15)) &&
                        q->entries[1].kind == 5 && q->entries[1].id == 6 + other);
                if (id == 0x1b23) REQUIRE(prev->flag1 && prev->flag3);
                else REQUIRE(!prev->flag1 && !prev->flag3);
            }
            if (id == 0x1511)
                REQUIRE(d->requestActive && d->requestKind == 3 && d->requestPlayer == (int)other);
            if (id == 0x14ab) REQUIRE(d->requestActive && d->requestPlayer == (int)side);
            if (id == 0x1835 || id == 0x13a7)
                REQUIRE(q->count == 1 && q->entries[0].number == (0x36 | (side << 15)) &&
                        q->entries[0].id == id && q->entries[0].flags == (id == 0x1835 ? 2000 : 1));
            if (id == 0x1175)
                REQUIRE(q->count >= 2 && q->entries[0].number == (0x55 | (side << 15)) &&
                        q->entries[1].number == q->entries[0].number);
        }
        data_ov002_022cd744[side] = saved;
    }
    puts("EUR chain: 30 effects, both sides, prior link writes, draws and slot modifiers OK");
    return 0;
}
