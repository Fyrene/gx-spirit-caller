#include "request/request.h"

static int check_fusion(PcTrigger *t, PcTrigger *prev) {
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    PcCommandQueue *q = &data_ov002_022ce950;
    unsigned id = t->id, side = t->side, other = 1 - side;
    if (id == 0x14c0) {
        d->players[side].slots[11].chain = 1;
        d->nodes[1] = (Ov002Node){.pair = id, .value = 901, .next = 2};
        d->nodes[2] = (Ov002Node){.pair = id, .value = 500, .unk2 = 1, .next = 3};
        d->nodes[3] = (Ov002Node){.pair = id + 1, .value = 800};
    }
    if (id == 0x169e || id == 0x1197 || id == 0x1764) {
        unsigned player = id == 0x1764 ? other : side;
        d->players[player].handCount = 1;
        d->players[player].hand[0] = (Ov002CardWord){.id = 0x1531, .index = 4, .player = player};
    }
    int state = pc_resolve_effect(t, prev), expected = 0;
    switch (id) {
    case 0x19ef: case 0x130f: case 0x14fb: case 0x15df: case 0x123b:
    case 0x1369: case 0x169e: case 0x1197: case 0x1764:
        expected = 0x7f;
        break;
    case 0x13e9: expected = 0x78; break;
    case 0x12cd: expected = 0x7e; break;
    case 0x17b2: expected = 0x64; break;
    }
    if (state != expected)
        fprintf(stderr, "effect %04x side %u state %x expected %x\n", id, side, state, expected);
    REQUIRE(state == expected);
    events->result = state;
    switch (id) {
    case 0x17b2:
        REQUIRE(pc_resolve_effect(t, prev) == 99);
        events->result = 99;
        REQUIRE(pc_resolve_effect(t, prev) == 0 && q->count);
        break;
    case 0x1771: case 0x1849:
        REQUIRE(prev->flag1 && prev->flag2 && prev->flag3);
        break;
    case 0x156e:
        REQUIRE(prev->flag5 && !t->flag5);
        break;
    case 0x14c0:
        REQUIRE(q->count == 1 && q->entries[0].number == (side << 15 | 0x24));
        REQUIRE(q->entries[0].kind == 450);
        break;
    case 0x130f:
        REQUIRE(d->selectionKind == 7 && d->selectionFilter == 0x02213654);
        REQUIRE(!pc_request_filter(7, d->selectionFilter)(side, 11, 0));
        break;
    case 0x1197:
        d->dialogResult = 1;
        REQUIRE(pc_resolve_effect(t, prev) == 0x7e);
        REQUIRE(d->selectionKind == 7 && d->selectionFilter == 0x0221292c);
        break;
    case 0x1764:
        REQUIRE(pc_resolve_effect(t, prev) == 0x7e);
        REQUIRE(d->selectionKind == 7 && d->selectionFilter == 0x0222ca78);
        break;
    case 0x169e:
        REQUIRE(pc_resolve_effect(t, prev) == 0x7e);
        REQUIRE(d->selectionKind == 7 && d->selectionFilter == 0x02229dcc);
        break;
    }
    if (id == 0x1197 || id == 0x1764 || id == 0x169e) {
        TargetFilter fn = pc_request_filter(7, d->selectionFilter);
        unsigned player = id == 0x1764 ? other : side;
        REQUIRE(fn && fn(player, 11, 0) == 0x800);
        REQUIRE(fn(1 - player, 11, 0) == 0);
        if (id == 0x169e) {
            t->target_slots[0] = 1;
            REQUIRE(fn(side, 11, 0) == 0);
            d->players[side].hand[0].id = 0x161e;
            REQUIRE(fn(side, 11, 0) == 0x800);
        }
    }
    return 0;
}
