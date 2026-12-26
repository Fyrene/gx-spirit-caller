static int check_moves(PcTrigger *t, PcTrigger *prev) {
    Ov002Duel *d = &data_ov002_022cf16c;
    PcCommandQueue *q = &data_ov002_022ce950;
    unsigned id = t->id, side = t->side, other = 1 - side;
    if (id == 0x138f) t->value = 0x10320;
    if (id == 0x1517) t->target_slots[2] = 1;
    if (id == 0x12c8 || id == 0x1a9d) {
        d->players[other].handCount = 1;
        d->players[other].hand[0] = (Ov002CardWord){.id = 5019, .index = 4, .player = other};
    }
    if (id == 0x1286 || id == 0x1370) {
        d->players[side].slots[2].card = (Ov002CardWord){.id = id, .index = 3, .player = side};
    }
    if (id == 0x152e || id == 0x1a4e || id == 0x17c6) {
        d->players[other].slots[2] = (Ov002Slot){.active = 1,
            .card = {.id = 5019, .index = 3, .player = other}};
        d->players[side].slots[2] = (Ov002Slot){.active = 1,
            .card = {.id = id, .index = 3, .player = side}};
        d->players[side].slots[3] = (Ov002Slot){.active = 1,
            .card = {.id = 4568, .index = 4, .player = side}};
    }
    int state = pc_resolve_effect(t, prev);
    int pending = id == 0x12c8 || id == 0x1a9d || id == 0x16dd || id == 0x1528;
    REQUIRE(state == (pending ? 127 : 0));
    if (pending) {
        if (id == 0x12c8 || id == 0x1a9d) REQUIRE(!q->count && d->requestKind == 5);
        if (id == 0x16dd) REQUIRE(q->count == 1 && !prev->flag2);
        data_ov002_022ce288.result = state;
        REQUIRE(!pc_resolve_effect(t, prev));
    }
    const PcCommand *cmd = q->entries;
    switch (id) {
    case 0x1a4e:
        REQUIRE(q->count == 1 && cmd->number == 0x40 && cmd->kind == 6 + side);
        REQUIRE(d->leavingSlots == (8u << (16 * side)));
        break;
    case 0x152e:
        REQUIRE(q->count == 1 && cmd->number == 0x40 && cmd->kind == 4 + other);
        REQUIRE(d->leavingSlots == (4u << (16 * other)));
        break;
    case 0x138f:
        REQUIRE(q->count == 1 && cmd->number == (0x24 | side << 15) && cmd->kind == 800);
        t->flag2 = 1;
        REQUIRE(!pc_resolve_effect(t, prev) && q->count == 1);
        break;
    case 0x12c8:
    case 0x16dd:
        REQUIRE(q->count == 2 && cmd->number == (0x36 | other << 15));
        REQUIRE(cmd->id == id && cmd->kind == (id == 0x12c8 ? 0x710b : 0x50b));
        if (id == 0x16dd) REQUIRE(prev->flag1 && prev->flag2 && prev->flag3);
        break;
    case 0x1a9d:
        REQUIRE(q->count == 2 && cmd->number == (0x51 | other << 15) && cmd->kind == 8 + other);
        REQUIRE(cmd[1].number == (0x36 | side << 15) && cmd[1].id == id);
        break;
    case 0x158a:
    case 0x1517:
        REQUIRE(q->count == 1 && cmd->number == (0x43 | other << 15) && cmd->kind == 2);
        REQUIRE(prev->flag2 && !t->flag2);
        REQUIRE(prev->flag1 == (id == 0x158a) && prev->flag3 == prev->flag1);
        break;
    case 0x19e2:
        REQUIRE(!q->count && prev->flag1 && prev->flag2 && prev->flag3);
        break;
    case 0x17c6:
        REQUIRE(q->count == 4 && prev->flag1 && prev->flag2 && prev->flag3);
        REQUIRE(d->leavingSlots == (4u << (16 * other)));
        break;
    case 0x1286:
    case 0x1370:
        REQUIRE(q->count == 4 && cmd->number == (0x3d | side << 15));
        REQUIRE(cmd->kind == (0x200 | side) && cmd->id == (0x700 | other));
        REQUIRE(cmd[3].number == 0x1f);
        break;
    default:
        REQUIRE(!q->count && !d->leavingSlots && !prev->flag2);
    }
    return 0;
}
