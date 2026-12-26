static int check_target_write(void) {
    Ov002Duel *d = &data_ov002_022cf16c;
    LegacyEvents *events = &data_ov002_022ce288;
    PcCommandQueue *q = &data_ov002_022ce950;
    for (unsigned side = 0; side < 2; ++side) {
        memset(d, 0, sizeof *d);
        *events = (LegacyEvents){.list_start = 127};
        *q = (PcCommandQueue){.active = 1};
        PcTrigger *t = &events->entries[32];
        t->value = 0x12345678;
        for (unsigned i = 0; i < 6; ++i) {
            unsigned copy = 2 * (i + 1) + (1 - side);
            d->players[side].slots[i].card = (Ov002CardWord){.id=5019,.index=i+1,.player=1-side};
            d->records[copy].count = i & 3;
            Ov002_AddTarget(t, side, i);
            REQUIRE(q->count == i + 1 && t->target_count == i + 1);
            PcCommand cmd = q->entries[i];
            REQUIRE(cmd.number == (0x29 | (side << 15)) && cmd.kind == i);
            REQUIRE(cmd.id == copy && cmd.flags == i + 1);
            if (i == 5) {
                REQUIRE(t->extra == 127 && t->target_base == 5);
                REQUIRE(t->value == 0x12345678);
                break;
            }
            int position;
            REQUIRE(Ov002_IsTargetStillThere(t, i, &position));
            REQUIRE((unsigned)position == (side | i << 8));
            d->records[copy].count ^= 1;
            REQUIRE(!Ov002_IsTargetStillThere(t, i, NULL));
        }
        PcTrigger *next = t + 1;
        next->id = 5019;
        for (unsigned i = 5; i < 8; ++i) func_ov002_0223dad0(t, 0x1230 + i);
        REQUIRE(t->target_base == 8 && t->target_count == 6 && t->extra == 0x1235);
        REQUIRE(t->value == 0x12371236 && next->id == 5019);
    }
    return 0;
}
