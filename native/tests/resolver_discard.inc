static int check_discard(PcTrigger *t, PcTrigger *prev) {
    Ov002Duel *d = &data_ov002_022cf16c;
    PcCommandQueue *q = &data_ov002_022ce950;
    unsigned id = t->id, side = t->side, other = 1 - side;
    if (id == 0x12d5 || id == 0x14e8 || id == 0x15a4 || id == 0x12f0 || id == 0x19de) {
        for (unsigned j = 0; j < 2; ++j) {
            Ov002Player *p = &d->players[j];
            p->handCount = 1 + (j == side);
            p->hand[0] = (Ov002CardWord){.id = 5019, .index = 4, .player = j};
            p->hand[1] = (Ov002CardWord){.id = 0x12d5, .index = 5, .player = j};
            p->deckCount = 5;
        }
    }
    if (id == 0x183e) prev->id = 0x14f0;
    if (id == 0x12f0) t->target_slots[0] = other;
    LegacyEvents *events = &data_ov002_022ce288;
    unsigned copy = 8 + side;
    if (id == 0x1935) {
        t->target_base = 1;
        t->target_slots[0] = copy << 5;
        d->players[side].graveCount = 1;
        d->players[side].grave[0] = (Ov002CardWord){.id = 0x1926, .index = 4, .player = side};
        d->records[copy].id = 0x1926;
    }
    if (id == 0x171b) {
        d->players[side].handCount = 1;
        d->players[side].hand[0] = (Ov002CardWord){.id = 0x12d5, .index = 4, .player = side};
    }
    int state = pc_resolve_effect(t, prev);
    int expected;
    switch (id) {
    case 0x171b: case 0x12d5: case 0x14e8: case 0x1209: case 0x15a4:
    case 0x19de: case 0x1712: case 0x1668: case 0x1926: case 0x12f0:
    case 0x1339: case 0x17bc: expected = 127; break;
    case 0x140d: case 0x1801: expected = 126; break;
    case 0x1568: case 0x1629: case 0x1590: expected = 120; break;
    case 0x179c: expected = 111; break;
    case 0x1935: expected = 1; break;
    default: expected = 0;
    }
    REQUIRE(state == expected && t->id == id);
    const PcCommand *cmd = q->entries;
    if (id == 0x1935) {
        REQUIRE(events->first_result == 1 && !q->count);
        state = pc_resolve_effect(t, prev);
        REQUIRE(state == 127 && t->id == id);
    }
    events->result = state;
    switch (id) {
    case 0x1935:
    case 0x1926:
        REQUIRE(d->requestKind == 22 && !q->count);
        d->replyValues[0] = 2;
        d->replyValues[1] = 3;
        d->replyValues[2] = 6;
        REQUIRE(pc_resolve_effect(t, prev) == (id == 0x1935));
        REQUIRE(t->id == id && q->count == 1);
        REQUIRE(cmd->number == (0x25 | other << 15) && cmd->kind == 1100);
        if (id == 0x1935) {
            REQUIRE(events->first_result == 2 && !pc_resolve_effect(t, prev));
            REQUIRE(!events->first_result && q->count == 2);
        }
        break;
    case 0x183e:
        REQUIRE(prev->id == 0x14f0 && q->count == 3 && cmd->number == 0x5b);
        REQUIRE(cmd[1].number == (0x54 | side << 15) && cmd[2].number == (0x54 | other << 15));
        break;
    case 0x12d5:
        REQUIRE(q->count == 3 && t->target_slots[side] == 2 && t->target_slots[other] == 1);
        for (int i = 0; i < 3; ++i) REQUIRE(cmd[i].number == 0x3f);
        REQUIRE((cmd[0].kind >> 6) == copy + 2 && (cmd[1].kind >> 6) == copy);
        REQUIRE((cmd[2].kind >> 6) == 8 + other);
        REQUIRE(pc_resolve_effect(t, prev) == 126 && q->count == 5);
        events->result = 126;
        REQUIRE(pc_resolve_effect(t, prev) == 125 && q->count == 6);
        REQUIRE(cmd[3].number == (0x55 | side << 15) && cmd[5].number == (0x55 | other << 15));
        break;
    case 0x12f0: {
        REQUIRE(d->selectionKind == 7 && d->selectionFilter == 0x02216530);
        TargetFilter inspect = pc_battle_target_filter(7, d->selectionFilter);
        REQUIRE(inspect && inspect(other,11,0) == 0x800 && !inspect(side,11,0) && !inspect(other,13,0));
        func_ov002_02259774(other,11,0,11);
        REQUIRE(!pc_resolve_effect(t,prev) && q->count == 3);
        REQUIRE(cmd->number == (0x29 | other << 15) && cmd->id == 8 + other);
        REQUIRE(cmd[1].number == (0x2b | other << 15) && cmd[1].kind == 5019);
        REQUIRE(cmd[2].number == (0x51 | other << 15));
        break;
    }
    case 0x15a4:
        REQUIRE(q->count == 2 && cmd->number == (0x52 | side << 15));
        /* This resolver test retains the queue for inspection. Apply the
         * hand flags written by CommandSetHandOpen before testing closure. */
        for (int i = 0; i < 2; ++i) {
            extern void Ov002_SetPlayerFlag(int, int, int);
            REQUIRE((cmd[i].number & 0x7fff) == 0x52 && cmd[i].kind == 1);
            Ov002_SetPlayerFlag(cmd[i].number >> 15, 1, cmd[i].kind);
        }
        REQUIRE(pc_resolve_effect(t, prev) == 127 && q->count == 3);
        REQUIRE(pc_resolve_effect(t, prev) == 126 && q->count == 4);
        REQUIRE((cmd[2].kind >> 6) == copy && (cmd[3].kind >> 6) == 8 + other);
        events->result = 126;
        REQUIRE(!pc_resolve_effect(t, prev) && q->count == 6);
        REQUIRE(cmd[4].number == (0x52 | side << 15) && !cmd[4].kind);
        REQUIRE(cmd[5].number == (0x52 | other << 15) && !cmd[5].kind);
        break;
    case 0x171b:
        REQUIRE(!pc_resolve_effect(t, prev) && q->count == 1);
        REQUIRE(cmd->number == 0x3f && (cmd->kind >> 6) == copy);
        break;
    case 0x19de:
        REQUIRE(q->count == 1 && cmd->number == 0x3f && (cmd->kind >> 6) == copy);
        break;
    case 0x1209:
        REQUIRE(q->count == 3 && cmd->number == (0x55 | other << 15));
        break;
    case 0x1a15:
        REQUIRE(q->count == 1 && cmd->number == (0x56 | side << 15));
        break;
    case 0x1339:
        REQUIRE(q->count == 1 && cmd->number == (0x25 | other << 15) && cmd->kind == 500);
        break;
    case 0x1774:
        REQUIRE(prev->flag1 && prev->flag2 && prev->flag3 && !t->flag2);
        REQUIRE(q->count == 1 && cmd->number == (0x43 | other << 15));
        break;
    default:
        REQUIRE(!q->count);
    }
    return 0;
}
