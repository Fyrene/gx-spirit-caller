#include "records.h"
#include "effects/effects.h"
#include "list_owner.h"
#include "game/ov002_battle.h"
#include "command_queue.h"
#include "menu/menu.h"
#include "game/ov002_selection.h"
extern PcCommandQueue data_ov002_022ce950;
#define REQUIRE(expr) do { if (!(expr)) { fprintf(stderr, "EUR forward line %d\n", __LINE__); return 1; } } while (0)

#include "review_resolver.h"
#include "resolver_transfer.inc"
#include "resolver_slot_picker.inc"
#include "resolver_field_filter.inc"
#include "links/trigger_actions.h"
#include "resolver_slot_moves.inc"
#include "resolver_hand_filter.inc"
#include "resolver_discard.inc"
#include "resolver_prompts.inc"
#include "resolver_equipment.inc"
#include "resolver_fusion.inc"
#include "resolver_ritual.inc"
#include "target_write.inc"
#include "chain_phases.inc"
#include "flip_damage.inc"

int check_resolver_forward(void) {
    static const struct ResolverCase { u16 id, mode; } cases[] = {
        {0x1a6c,3},{0x12bb,1},{0x1a38,0},{0x1944,0},{0x1a1a,0},{0x1768,0},
        {0x166a,0},{0x15a5,0},{0x1817,1},{0x14de,3},{0x12ba,0},{0x1546,0},
        {0x1421,3},{0x167b,0},{0x12d2,0},{0x12da,0},{0x138d,0},{0x14fd,2},
        {0x1530,1},{0x16fe,1},{0x1837,1},{0x190a,2},{0x1a1e,3},{0x1a50,1},
        {0x1571,2},{0x1b27,0},{0x19cb,2},{0x133b,2},{0x14cc,1},{0x17d5,1},
        {0x17d7,1},{0x15dc,1},{0x1968,2},{0x19c2,1},{0x1a1c,1},{0x1a98,0},
        {0x1710,0}
    };
    static const struct ResolverCase transfers[] = {
        {0x169d,3},{0x1518,0},{0x1406,0},{0x16e0,0},{0x192f,0},{0x192e,0},
        {0x16e2,0},{0x1686,1},{0x14ee,0},{0x17b0,0},{0x1474,0},{0x1b24,0},
        {0x19dd,0},{0x17f6,0},{0x19db,0},{0x1b1c,1},{0x1946,2},{0x1945,0},
        {0x1885,0},{0x15f3,0},{0x16b9,3},{0x19df,0},{0x1922,0},{0x1388,1},
        {0x10a6,1},{0x114f,2},{0x11a0,3},{0x139d,2},{0x135c,0},{0x1363,0},
        {0x1594,2},{0x1531,1},{0x15e0,3},{0x161f,1},{0x16c9,3},{0x1796,2},
        {0x19ec,0}
    };
    const unsigned first = sizeof cases / sizeof *cases;
    static const struct ResolverCase fields[] = {
        {0x15e4,0},{0x1853,0},{0x198b,0},{0x1a05,1},{0x184e,0},{0x139e,2},
        {0x12e2,0},{0x1545,1},{0x19dc,0},{0x17f9,0},{0x1918,1},{0x1490,3},
        {0x1a60,2},{0x12f5,0},{0x1387,1},{0x143d,0},{0x1507,3},{0x157a,0},
        {0x15ef,0},{0x15f5,0},{0x1492,0},{0x178f,3},{0x1877,1},{0x18b5,1},
        {0x1adf,3},{0x1b02,0}
    };
    const unsigned second = first + sizeof transfers / sizeof *transfers;
    const unsigned third = second + sizeof fields / sizeof *fields;
    static const struct ResolverCase moves[] = {
        {0x1a4e,1},{0x142a,0},{0x16dd,0},{0x152e,1},{0x12c8,0},{0x19e2,0},
        {0x1517,3},{0x1a9d,0},{0x138f,0},{0x187c,0},{0x13a6,2},{0x158a,2},
        {0x1051,1},{0x11f0,1},{0x1200,1},{0x1286,1},{0x1300,0},{0x1754,3},
        {0x1370,1},{0x1489,1},{0x149e,0},{0x1528,3},{0x1527,3},{0x16be,2},
        {0x17c6,3},{0x18f8,3},{0x1a20,1},{0x1a28,2},{0x1a7a,1},{0x1aca,1}
    };
    const unsigned fourth = third + sizeof moves / sizeof *moves;
    static const struct ResolverCase choices[] = {
        {0x1476,3},{0x15d0,1},{0x153b,3},{0x12ca,0},{0x192b,0},{0x19ad,0},
        {0x1889,0},{0x1a7c,0},{0x14b3,0},{0x1847,3},{0x198d,0},{0x18d9,0},
        {0x1908,0},{0x0fd6,2},{0x14c4,1},{0x1b1f,0},{0x1326,0},{0x14f0,0},
        {0x1a67,3},{0x1391,0},{0x14e2,2},{0x13f9,1},{0x17a7,0},{0x17ca,0},
        {0x12dc,1},{0x172a,1},{0x15dd,1},{0x1643,1},{0x18b2,1},{0x1a63,1},
        {0x1a1f,1},{0x1522,2},{0x1969,2}
    };
    const unsigned fifth = fourth + sizeof choices / sizeof *choices;
    static const struct ResolverCase discards[] = {
        {0x171b,0},{0x12d5,0},{0x14e8,0},{0x1209,1},{0x15a4,0},{0x15de,1},
        {0x19de,0},{0x1712,0},{0x140c,2},{0x1668,2},{0x1568,0},{0x137c,0},
        {0x1a6e,3},{0x1926,0},{0x140d,0},{0x1a70,3},{0x1b05,0},{0x12f0,0},
        {0x1801,0},{0x1a15,0},{0x12f3,3},{0x1629,0},{0x179a,2},{0x114a,3},
        {0x179c,2},{0x1339,2},{0x1366,0},{0x1450,1},{0x1590,1},{0x1472,0},
        {0x164a,1},{0x14ef,1},{0x16c4,3},{0x1774,2},{0x17bc,3},{0x1a02,3},
        {0x183e,0},{0x1935,0}
    };
    const unsigned sixth = fifth + sizeof discards / sizeof *discards;
    static const struct ResolverCase prompts[] = {
        {0x1544,2},{0x137f,0},{0x1a80,1},{0x153f,1},{0x132f,0},{0x159a,0},
        {0x1979,0},{0x1436,3},{0x18e0,1},{0x1938,1},{0x15e8,0},{0x1769,0},
        {0x16d3,0},{0x1581,0},{0x1315,2},{0x1513,0},{0x1519,1},{0x13f5,2},
        {0x140a,0},{0x16df,0},{0x1b44,2},{0x19c0,1},{0x0fee,0},{0x1a18,0},
        {0x143c,0},{0x15cf,3},{0x15d3,3},{0x15b0,3},{0x12fd,0},{0x12fb,0},
        {0x15b8,2}
    };
    const unsigned seventh = sixth + sizeof prompts / sizeof *prompts;
    static const struct ResolverCase equipment[] = {
        {0x13ea,0},{0x1870,3},{0x1328,0},{0x18e8,3},{0x17a8,0},{0x1a76,0},
        {0x1298,1},{0x1abb,0},{0x1829,1},{0x137e,0},{0x15aa,0},{0x16a6,0},
        {0x1281,3},{0x16e4,3},{0x178d,1},{0x187d,1},{0x14fd,1},{0x0ffa,1},
        {0x138a,3},{0x148d,0},{0x17f4,0},{0x1818,0},{0x151e,0},{0x1aa6,0},
        {0x1516,0},{0x15f7,0},{0x14c1,0},{0x1445,2},{0x149b,0},{0x135b,0},
        {0x1258,0},{0x1331,1},{0x198e,0}
    };
    const unsigned eighth = seventh + sizeof equipment / sizeof *equipment;
    static const struct ResolverCase fusion[] = {
        {0x1771,1},{0x192a,0},{0x1a26,1},{0x14c0,1},{0x19ef,1},{0x1af5,0},
        {0x1b21,0},{0x1823,1},{0x130f,1},{0x13e9,2},{0x1849,0},{0x14fb,1},
        {0x1488,1},{0x1197,1},{0x1379,0},{0x1764,0},{0x12a1,2},{0x12cd,0},
        {0x15df,3},{0x169e,0},{0x179f,0},{0x1468,1},{0x17b2,1},{0x17af,1},
        {0x123b,0},{0x1a32,0},{0x1369,1},{0x1920,0},{0x1362,0},{0x1a7e,1},
        {0x149c,3},{0x13eb,0},{0x156e,0}
    };
    const unsigned ninth = eighth + sizeof fusion / sizeof *fusion;
    static const struct ResolverCase rituals[] = {
        {0x1245,0},{0x13ed,0},{0x1470,0},{0x1678,0},{0x0fb6,3}
    };
    const unsigned total = ninth + sizeof rituals / sizeof *rituals;
    static const struct ResolverCase phases[] = {
        {0x10f8, 0}, {0x19fe, 2}, {0x159b, 1}, {0x1300, 0}, {0x1282, 1},
        {0x147f, 3}, {0x175a, 0}, {0x12a1, 2}, {0x10ac, 3}, {0x1766, 0},
        {0x0fe0, 2}, {0x1119, 3}, {0x1174, 2}, {0x1190, 1}, {0x11a6, 3},
        {0x1227, 1}, {0x12d2, 0}, {0x1446, 0}, {0x1449, 2}, {0x1386, 3},
        {0x144f, 1}, {0x1527, 3}, {0x128e, 3}, {0x158a, 2}, {0x16be, 2},
        {0x186a, 3}, {0x1415, 2}, {0x169d, 3}, {0x197d, 1}, {0x198b, 0},
        {0x10d6, 2}, {0x12de, 0}, {0x16f8, 1}, {0x18ec, 2}, {0x1626, 0},
        {0x1571, 2}, {0x13a7, 3}, {0x1a8d, 3}, {0x0fb6, 3}, {0x10df, 2},
        {0x1181, 2}, {0x1503, 1}, {0x18e0, 1}, {0x1a6d, 1}, {0x1af4, 0},
        {0x10f9, 0}, {0x1119, 3}, {0x1954, 1}, {0x1b2c, 2}, {0x198e, 0},
        {0x153d, 0}, {0x16cd, 1}, {0x18c5, 2}, {0x14dd, 2}, {0x156d, 2},
        {0x16cb, 1}, {0x183e, 0}, {0x1a1c, 1}, {0x124f, 0}, {0x15c6, 0},
        {0x16dd, 0}, {0x1a67, 3}, {0x13f5, 0}, {0x14ea, 0}, {0x1421, 3},
        {0x15b1, 3}, {0x138a, 3}, {0x144e, 1}, {0x198c, 3}, {0x16b2, 3},
        {0x17af, 1}, {0x17d1, 1}, {0x193a, 2}, {0x1962, 3}, {0x17f4, 0},
        {0x1536, 0}, {0x1aa9, 0}, {0x1294, 2}, {0x161c, 3}, {0x138a, 3},
        {0x1616, 2}, {0x168f, 2}, {0x19c0, 1}, {0x0fff, 3}, {0x1842, 2},
        {0x1624, 3}, {0x1280, 1}, {0x1388, 1}, {0x1a1c, 1}, {0x1503, 1},
        {0x12c6, 0}, {0x192e, 0}, {0x146b, 0}, {0x1231, 0}, {0x1200, 1},
        {0x1391, 0}, {0x146f, 3}, {0x14ee, 0}, {0x188d, 0}, {0x185d, 3},
        {0x1907, 0}, {0x13a8, 3}, {0x1835, 3}, {0x1870, 3}, {0x1790, 3},
        {0x0fee, 0}, {0x12cd, 0}, {0x14c9, 1}, {0x1969, 2}, {0x1aef, 3},
        {0x1afd, 3}, {0x1ab0, 1}, {0x1817, 1}, {0x1951, 2}, {0x11cf, 1},
        {0x13c7, 2}, {0x15ee, 3}, {0x17c5, 2}, {0x1810, 3}, {0x1a28, 2},
        {0x1a13, 0}, {0x1624, 3}, {0x1707, 3}, {0x17dd, 3}, {0x1b25, 2},
        {0x16c0, 3}, {0x17d5, 1}, {0x14cc, 1}, {0x1795, 1}, {0x18f7, 2},
        {0x145b, 0}, {0x15b0, 3}, {0x1877, 1}, {0x19d3, 1}, {0x1232, 3},
        {0x190a, 1}, {0x14dc, 3}, {0x1a98, 0}, {0x14e6, 0}, {0x1908, 0},
        {0x17ee, 1}, {0x183e, 0}, {0x1935, 0}, {0x1388, 1}, {0x12f3, 3},
        {0x1147, 1}, {0x1a58, 1}, {0x190a, 1}, {0x1295, 3}, {0x1936, 3},
        {0x1a61, 2}, {0x16f9, 2}, {0x16c1, 1}, {0x1748, 3}, {0x14d7, 3},
        {0x17da, 3}, {0x1a24, 2}, {0x1432, 0}, {0x18f8, 3}, {0x14e7, 2},
        {0x1489, 1}, {0x162d, 0}, {0x18a3, 3}, {0x15f7, 0}, {0x1328, 0},
        {0x1327, 0}, {0x140a, 0}, {0x12e7, 0}, {0x1430, 0}, {0x1623, 1},
        {0x19af, 0}, {0x1aa2, 0}, {0x14a7, 0}, {0x18da, 0}, {0x15a5, 0},
        {0x14be, 0}, {0x17a0, 0}, {0x14c2, 3}, {0x1b44, 2}, {0x133b, 2},
        {0x1567, 0}, {0x1771, 1}, {0x1490, 3}, {0x16b9, 3},
        {0x1599, 3}, {0x1482, 3}, {0x15d0, 1}, {0x15cf, 3},
        {0x12a4, 2}, {0x13e3, 2}, {0x1518, 0}, {0x17e2, 1},
    };
    REQUIRE(duel_records_ready());
    PcCommandQueue *q = &data_ov002_022ce950;
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    Ov002Battle saved = gOv002_Battle;
    Ov002Duel old_duel = *d;
    LegacyEvents old_events = *events;
    PcMenu *menu = pc_menu_state(), old_menu = *menu;
    PcSliderState *slider = pc_menu_slider(menu), old_slider = *slider;
    Ov002Selection selection = data_ov002_022cd300;
    PcCommandQueue old_queue = *q;
    for (unsigned side = 0; side < 2; ++side) {
        unsigned other = 1 - side;
        for (unsigned i = 0; i < total + sizeof phases / sizeof *phases; ++i) {
            struct ResolverCase item = i < first ? cases[i] :
                i < second ? transfers[i - first] :
                i < third ? fields[i - second] :
                i < fourth ? moves[i - third] :
                i < fifth ? choices[i - fourth] :
                i < sixth ? discards[i - fifth] :
                i < seventh ? prompts[i - sixth] :
                i < eighth ? equipment[i - seventh] :
                i < ninth ? fusion[i - eighth] : i < total ? rituals[i - ninth] :
                phases[i - total];
            unsigned id = item.id;
            memset(d, 0, sizeof *d);
            memset(events, 0, sizeof *events);
            *menu = old_menu;
            *slider = old_slider;
            data_ov002_022cd300 = selection;
            events->result = 128;
            *q = (PcCommandQueue){.active = 1};
            d->turnPlayer = side;
            gOv002_Battle = (Ov002Battle){.player = side, .other = other, .slot = 2, .otherSlot = 2};
            PcTrigger *t = &events->entries[32], *prev = t - 1;
            *t = (PcTrigger){.id = id, .side = side, .slot = 2, .index = 6 + side,
                             .mode = item.mode};
            *prev = (PcTrigger){.id = 5019, .side = other, .slot = 2, .index = 6 + other};
            if (i >= total) {
                PcTrigger *old_owner = pc_swap_list_owner(t);
                int failed = i < total + 30 ? check_phase(t, prev) :
                             i < total + 60 ? check_phase_cost(t, prev) :
                             i < total + 90 ? check_phase_list(t, prev, i - total - 60) :
                             i < total + 120 ? check_phase_slots(t, prev, i - total - 90) :
                             i < total + 150 ? check_phase_copy(t, prev, i - total - 120) :
                             i < total + 180 ? check_phase_filter(t, prev, i - total - 150) :
                             check_phase_return(t, prev, i - total - 180);
                pc_swap_list_owner(old_owner);
                if (failed) fprintf(stderr, "phase %04x side %u\n", id, side);
                REQUIRE(!failed);
                continue;
            }
            const PcEffect *e = func_ov002_02257464(t);
            REQUIRE(e && e->resolve != Resolve_None);
            if (i >= second) {
                PcTrigger *old_owner = pc_swap_list_owner(t);
                int failed = i < third ? check_field_filter(t, prev) :
                    i < fourth ? check_moves(t, prev) :
                    i < fifth ? check_hand_filter(t, prev) :
                    i < sixth ? check_discard(t, prev) :
                    i < seventh ? check_prompts(t, prev) :
                    i < eighth ? check_equipment(t, prev) :
                    i < ninth ? check_fusion(t, prev) : check_ritual(t, prev);
                if (failed) fprintf(stderr, "effect %04x side %u\n", id, side);
                REQUIRE(!failed);
                pc_swap_list_owner(old_owner);
                continue;
            }
            if (i >= first) {
                REQUIRE(!check_transfer(t, prev));
                continue;
            }
            if (id == 0x1421) {
                t->target_slots[0] = 1;
                d->players[side].slots[2] = (Ov002Slot){.active = 1,
                    .card = {.id = id, .player = side, .index = 3}};
            }
            if (id == 0x1944) {
                d->players[other].deckCount = 2;
                d->players[other].deck[0].id = 5019;
                d->players[other].deck[1].id = 4568;
            }
            int state = pc_resolve_effect(t, prev);
            int expected = id == 0x1768 || id == 0x1817 ? 0x78 :
                id == 0x166a || id == 0x12d2 || id == 0x1710 ||
                id == 0x1530 || id == 0x133b || id == 0x15dc ? 0x7f : 0;
            REQUIRE(state == expected);
            if (state == 0x78) REQUIRE(pc_menu_state()->active);
            if (id == 0x1944 || id == 0x17d5 || id == 0x15dc) {
                unsigned player = id == 0x1944 ? other : side;
                REQUIRE(q->count == (id == 0x1944 ? 2u : 1u));
                for (unsigned j = 0; j < q->count; ++j)
                    REQUIRE(q->entries[j].number == (0x55 | player << 15) && q->entries[j].kind == 1);
            } else if (id == 0x1421 || id == 0x1a98) {
                unsigned player = id == 0x1421 ? other : side;
                REQUIRE(q->count == 1 && q->entries[0].number == (0x25 | player << 15));
                REQUIRE(q->entries[0].kind == (id == 0x1421 ? 500 : 2000));
            } else if (id == 0x1a38) {
                REQUIRE(q->count == 2 && q->entries[0].number == 0x2a);
            } else {
                REQUIRE(!q->count);
            }
            if (id == 0x166a || id == 0x12d2 || id == 0x1710) {
                unsigned count = id == 0x166a ? 3 : id == 0x1710 ? 2 : 4;
                extern unsigned data_ov002_022be154[], data_ov002_022be144[], data_ov002_022be13c[];
                const unsigned *cards = id == 0x166a ? data_ov002_022be154 :
                                        id == 0x1710 ? data_ov002_022be13c : data_ov002_022be144;
                for (unsigned k = 0; k < count; ++k) {
                    events->result = state;
                    REQUIRE(pc_resolve_effect(t, prev) == 0x7f);
                    REQUIRE(cards[k] && data_ov002_022cd300.card == cards[k]);
                    REQUIRE(data_ov002_022cd300.player == (id == 0x166a ? other : side));
                }
                REQUIRE(pc_resolve_effect(t, prev) == 0x7e);
                events->result = 0x7e;
                REQUIRE(!pc_resolve_effect(t, prev));
            }
            if (id == 0x12da) REQUIRE(prev->target_slots[0] == 1 && !t->target_slots[0]);
        }
        for (unsigned cost = 0; cost < 2; ++cost) {
            memset(d, 0, sizeof *d);
            memset(events, 0, sizeof *events);
            *q = (PcCommandQueue){.active = 1};
            d->turnPlayer = side;
            d->players[side].slots[2] = (Ov002Slot){.active = 1,
                .card = {.id = 5019, .index = 3, .player = side}};
            PcTrigger *effect = &events->entries[32];
            *effect = (PcTrigger){.id = 0x18f8, .side = side, .slot = 3};
            REQUIRE(!Ov002_TributeSlot(effect, side, 1));
            REQUIRE(!q->count && !d->leavingSlots);
            if (cost) func_ov002_021deb28(side, 2);
            else REQUIRE(Ov002_TributeSlot(effect, side, 2));
            REQUIRE(d->leavingSlots == (4u << (16 * side)));
            /* QueueSlotDeparture uses command 46 for a tribute (flag 1000). */
            REQUIRE(q->count == 1 && q->entries[0].number == (0x46 | side << 15));
            REQUIRE(q->entries[0].kind == 2 && q->entries[0].id == 14);
        }
    }
    REQUIRE(!check_target_write());
    REQUIRE(!check_pick_prompt());
    REQUIRE(!check_slot_picker());
    REQUIRE(!check_flip_damage());
    gOv002_Battle = saved;
    *d = old_duel;
    *events = old_events;
    *q = old_queue;
    *menu = old_menu;
    *slider = old_slider;
    data_ov002_022cd300 = selection;
    puts("EUR forwarding through rituals: 302 effects, 303 cases, both sides OK");
    puts("EUR 25 starts and 5 choices, both sides OK");
    puts("EUR 22 starts and 8 choices, costs, previous link and target records, both sides OK");
    puts("EUR 15 starts and 15 choices, hand costs, lists and repeated targets, both sides OK");
    puts("EUR 16 starts and 14 choices, slot filters, repeated picks and grave targets, both sides OK");
    puts("EUR 19 starts and 11 choices, spell copy, grave costs and repeated zone selection, both sides OK");
    puts("EUR 14 starts and 16 choices, hand filters, zone filters and redirected targeting, both sides OK");
    puts("EUR 10 starts and 2 choices, battle and hand departures, costs and completion states, both sides OK");
    return 0;
}
#undef REQUIRE
#undef pc_resolve_effect
