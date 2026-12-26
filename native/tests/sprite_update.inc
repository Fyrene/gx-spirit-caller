static int check_sprite_update(void) {
    extern int Script_InitShared(int), Script_SetPath(int, void *);
    char path[] = "duel2d/dialog_base.LZ5bg";
    for (int side = 0; side < 2; side++) {
        unsigned words[] = {
            0x87000000 + side, 0x88000001, 0x89000000, 0xfffe0003, 0,          0x8b000000,
            0x00040002,        0x8c000001, 0x8d000001, 0x90000003, 0x4e020006, 0x6e000000,
            0x6c000000,        4,          4,          0x00020001, 3,          0x6d000000,
            0x00040010,        0x6b000000, 0,          0,          0,          0xf0000000};
        CHECK(Script_InitShared(1) && Script_SetPath(6, path));
        CHECK(!duel_sprite_at(words + 1, 0, 0) && !duel_sprite_at(words + 1, -1, 1));
        PcScriptSprite o = {.state.pc = words, .single = 1, .active = 1, .motion.id = -1};
        unsigned char *p = host_palette + 512 + 1024 * side;
        memset(p, 0xcc, 16);
        CHECK(pc_script_ops.update[5](&o) && o.state.pc == words + 11 && o.state.timer == 1 && o.busy);
        CHECK(o.screen == side && o.visible && o.position.x == 48 && o.position.y == -32);
        CHECK(o.priority == 2 && o.slot == 4 && o.blend && o.wait && o.frame == 3);
        CHECK(pc_script_ops.draw[5](&o));
        CHECK(pc_script_ops.update[5](&o) && o.state.pc == words + 11 && o.state.timer == 2);
        const Request *q = duel_pending(0);
        CHECK(q && q->arg == &o && q->callback && q->type == 2);
        q->callback(q->arg);
        CHECK(pc_script_ops.update[5](&o) && !o.busy && o.state.pc == words + 23 && o.state.timer == 1);
        CHECK(o.animate && o.palette && o.duration == 4 && o.value == 16);
        CHECK(p[3] == 0xcc && p[12] == 0xcc);
        for (int i = 4; i < 12; i += 2)
            CHECK(p[i] == 0x41 && p[i + 1] == 0x0c);
        unsigned release[] = {0x8a000000, 0x0003ffff, 4, 0x86000000, 0xf0000000};
        o.state.pc = release;
        CHECK(pc_script_ops.update[5](&o) && !o.active && !o.palette && o.state.pc == release + 4);
        CHECK(o.position.x == -16 && o.position.y == 48 && o.position.z == 64);
        CHECK(Script_InitShared(1) && !duel_live_bytes(0));
    }
    puts("Script type 5: command waits, transfer lengths, callbacks, movement and release on both "
         "engines OK");
    return 0;
}
