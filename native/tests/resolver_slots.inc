#include "game/ov002_battle.h"
/* Slot ownership and target identity matter independently. Verify stale
 * copies, then allow the exact same effect to resolve on the live copy. */
static int check_resolver_slots(void) {
    static const struct { u16 id, mode, state; } cases[] = {
        {0x1253,0,0}, {0x188a,0,127}, {0x161e,1,0}, {0x17b3,0,0},
        {0x1970,0,127}, {0x17b4,0,127}, {0x1819,0,0}, {0x1475,0,0},
        {0x13f0,0,0}, {0x1a0d,0,0}, {0x1430,0,0}, {0x145e,0,0},
        {0x1624,3,0}, {0x166f,0,0}, {0x1909,3,0}, {0x175d,1,0},
        {0x1906,3,0}, {0x184a,0,0}, {0x0fce,1,1}, {0x1103,0,0},
        {0x18f0,3,0}, {0x11ed,1,0}, {0x1957,3,0}, {0x1b41,2,0},
        {0x1402,3,0}, {0x1409,0,0}, {0x1412,1,0}, {0x19b0,2,127},
        {0x14b8,3,0}, {0x1591,2,0}, {0x1441,1,0}, {0x19f4,1,0}, {0x1a74,3,0}
    };
    PcCommandQueue *q = &data_ov002_022ce950;
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    for (unsigned side = 0; side < 2; ++side) {
        unsigned other = side ^ 1;
        for (unsigned i = 0; i < sizeof cases / sizeof *cases; ++i) {
            unsigned id = cases[i].id;
            memset(d, 0, sizeof *d);
            memset(events, 0, sizeof *events);
            events->result = 128;
            *q = (PcCommandQueue){.active = 1};
            d->turnPlayer = side;
            PcTrigger *t = &events->entries[32];
            *t = (PcTrigger){.id = id, .side = side, .slot = 5, .mode = cases[i].mode,
                             .index = 10 + side};
            const PcEffect *effect = func_ov002_02257464(t);
            REQUIRE(effect && effect->resolve != Resolve_None);
            unsigned victim = id == 0x188a ? side : other;
            Ov002Battle saved = gOv002_Battle;
            int destroy = id == 0x188a || id == 0x1970 || id == 0x166f || id == 0x145e || id == 0x1591;
            if (destroy) {
                Ov002Slot *s = &d->players[victim].slots[2];
                *s = (Ov002Slot){.active = id != 0x1970,
                                 .card = {.id = 5019, .index = 4, .player = victim}};
                t->target_count = 1;
                t->target_slots[0] = victim | 4 | ((6 + victim) << 5);
                if (id != 0x145e)
                    REQUIRE(!pc_resolve_effect(t, NULL) && !q->count && !d->leavingSlots);
                s->card.index = 3;
                if (id == 0x166f) {
                    /* Active 1645 resists destruction by the spell. */
                    s->card.id = 0x1645;
                    REQUIRE(!pc_resolve_effect(t, NULL) && !d->leavingSlots);
                    for (unsigned j = 0; j < q->count; ++j)
                        REQUIRE((q->entries[j].number & 0x7fff) != 0x24);
                    s->card.id = 5019;
                }
                if (id == 0x1591) {
                    t->kind = 0x16;
                    t->value = t->index;
                    gOv002_Battle.sides[0].packed = t->value;
                    gOv002_Battle.sides[1].packed = 6 + victim;
                }
            }
            int state = pc_resolve_effect(t, NULL);
            gOv002_Battle = saved;
            if (state != cases[i].state || (destroy && !d->leavingSlots))
                fprintf(stderr, "slot %x side %u state %d leaving %x count %u\n",
                        id, side, state, d->leavingSlots, q->count);
            REQUIRE(state == cases[i].state);
            if (destroy) {
                REQUIRE(d->leavingSlots == (4u << (16 * victim)));
                unsigned moves = 0, gain = 0;
                for (unsigned j = 0; j < q->count; ++j) {
                    PcCommand cmd = q->entries[j];
                    if ((cmd.number & 0x7fff) == 0x31) {
                        REQUIRE((cmd.number >> 15) == victim && cmd.kind == 2 && (cmd.id & 255) == 14);
                        ++moves;
                    }
                    if ((cmd.number & 0x7fff) == 0x24) {
                        REQUIRE((cmd.number >> 15) == other && moves == 1);
                        gain += cmd.kind;
                    }
                }
                REQUIRE(moves == 1 && gain == (id == 0x166f ? 1000u : 0u));
            }
            if (id == 0x145e) REQUIRE(d->players[side].slots[11].flags & 1);
            if (id == 0x1970) {
                events->result = state;
                REQUIRE(!pc_resolve_effect(t, NULL) && d->requestActive &&
                        d->requestPlayer == (int)side && d->requestKind == 1);
            }
            if (id == 0x188a) {
                d->players[other].deckCount = 2;
                d->players[other].deck[0].id = d->players[other].deck[1].id = 5019;
                events->result = state;
                unsigned start = q->count;
                REQUIRE(!pc_resolve_effect(t, NULL) && q->count > start);
                REQUIRE(q->entries[start].number == (0x56 | (other << 15)) &&
                        q->entries[start].kind == 2);
            }
        }
    }
    puts("EUR slots: 33 effects, both sides, stale and live copies, destruction, mill and LP OK");
    return 0;
}
