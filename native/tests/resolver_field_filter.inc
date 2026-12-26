static int check_field_filter(PcTrigger *t, PcTrigger *prev) {
    Ov002Duel *d = &data_ov002_022cf16c;
    PcCommandQueue *q = &data_ov002_022ce950;
    unsigned id = t->id, side = t->side, other = 1 - side;
    if (id == 0x1545 || id == 0x12f5 || id == 0x198b) {
        d->players[other].slots[2] = (Ov002Slot){.active = 1,
            .card = {.id = 5019, .index = 4, .player = other}};
        d->players[side].slots[2] = (Ov002Slot){.active = 1,
            .card = {.id = 4568, .index = 3, .player = side}};
        if (id == 0x198b) d->flags = 2;
    }
    int state = pc_resolve_effect(t, prev);
    int expected = id == 0x143d ? 100 :
        id == 0x1a05 || id == 0x1545 || id == 0x15ef || id == 0x178f || id == 0x1b02 ? 127 : 0;
    REQUIRE(state == expected);
    if (id == 0x198b) {
        REQUIRE(q->count == 3 && d->leavingSlots == 0x40004);
        REQUIRE(q->entries[0].number == (0x31 | side << 15) && q->entries[0].kind == 2);
        REQUIRE(q->entries[1].number == (0x31 | other << 15) && q->entries[1].kind == 2);
        REQUIRE(q->entries[2].number == (0x25 | other << 15) && q->entries[2].kind == 800);
    } else if (id == 0x12f5) {
        REQUIRE(prev->flag2 && !t->flag2);
        REQUIRE(d->leavingSlots == (1u << (other * 16 + 2)));
        REQUIRE(q->count == 1 && q->entries[0].number == (0x31 | other << 15));
    } else if (id == 0x1b02) {
        REQUIRE(q->count == 1 && q->entries[0].number == (0x24 | side << 15));
        REQUIRE(q->entries[0].kind == 500);
    } else {
        REQUIRE(!q->count && !d->leavingSlots);
    }
    if (id == 0x143d || id == 0x15ef) {
        data_ov002_022ce288.result = state;
        REQUIRE(!pc_resolve_effect(t, prev));
        if (id == 0x143d) {
            REQUIRE(q->count == 1 && q->entries[0].number == (0x36 | side << 15));
            REQUIRE(q->entries[0].kind == 0x10b && q->entries[0].id == id);
        }
    }
    if (id == 0x1545) {
        REQUIRE(state == 127 && d->requestKind == 22);
        data_ov002_022ce288.result = state;
        d->replyValues[0] = 6;
        REQUIRE(pc_resolve_effect(t, prev) == 128 && !d->leavingSlots);
        d->replyValues[0] = 3;
        REQUIRE(!pc_resolve_effect(t, prev));
        REQUIRE(d->leavingSlots == (1u << (other * 16 + 2)));
    }
    return 0;
}
