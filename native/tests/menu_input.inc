static int check_menu_input(void) {
    extern unsigned char data_ov002_022d0f2c[];
    int *busy = (int *)(data_ov002_022d0f2c + 0xd4), delay = *busy;
    PcMenu *m = pc_menu_state(), saved = *m;
    PcSliderState *s = pc_menu_slider(m), old = *s;
    PcSoundDriver d = {capture_voice, capture_fade, capture_delay, capture_busy};
    CHECK(pc_sound_open(func_02006c0c("sound/ds_data_hed.sdat", 4, 0), 2880, d));
    Touch_Init();
    *m = (PcMenu){.mode = 1, .selection = 0, .options = 2, .cancel = 1};
    m->buttons[1] = (PcMenuButton){.f0 = 1, .kind = 1};
    *busy = 0;
    pc_sample_controls(0, 0, 0, 0);
    pc_sample_controls(0x20, 0, 0, 0);
    func_ov002_022a1e60(m);
    CHECK(m->selection == 1 && !m->buttons[1].state && load_flags == 0x1403);
    pc_sample_controls(1, 0, 0, 0);
    func_ov002_022a1e60(m);
    CHECK(m->buttons[1].state == 1 && *busy == 16 && load_flags == 0x1401);
    *m = (PcMenu){.mode = 11, .count = 10, .f3c = 1};
    int before = loads;
    /* Visit every position in steps larger than Touch_Update's jitter filter. */
    int tx, ty;
    for (int sample = 0; sample < 73; sample++) {
        int y = 32 + sample * 5 % 73;
        pc_sample_controls(0, 1, 232, y);
        Touch_GetPoint(&tx, &ty);
        CHECK(tx == 232 && ty == y);
        func_ov002_022a19a8(m);
        int scroll = y < 40 ? 0 : y >= 97 ? 56 : (y - 40) * 56 / 57;
        CHECK(m->index == 3 && m->scroll == scroll);
    }
    CHECK(loads == before);
    pc_sample_controls(0, 1, 232, 64);
    pc_sample_controls(0, 1, 232, 65);
    pc_sample_controls(0, 1, 232, 66);
    Touch_GetPoint(&tx, &ty);
    CHECK(ty == 65);
    func_ov002_022a19a8(m);
    pc_sample_controls(0, 0, 0, 0);
    for (int axis = 0; axis < 2; axis++) {
        Touch_Init();
        *s = (PcSliderState){.x = 10,
                             .y = 10,
                             .active = 1,
                             .extent = 22,
                             .offset = 16,
                             .min = 24,
                             .max = 144,
                             .enabled = axis,
                             .selected = -1,
                             .end = 12,
                             .page = 6};
        pc_sample_controls(0, 1, axis ? 30 : 15, axis ? 15 : 30);
        CHECK(func_ov002_022afcf0(s) && s->mode == 3 && s->selected == 4);
        for (int sample = 0; sample <= 125; sample++) {
            int i = sample * 5 % 126;
            pc_sample_controls(0, 1, axis ? 30 + i : 15, axis ? 15 : 30 + i);
            Touch_GetPoint(&tx, &ty);
            CHECK((axis ? tx : ty) == 30 + i);
            CHECK(func_ov002_022afcf0(s) && s->position == (i > 120 ? 12 : (i + 5) / 10));
        }
        pc_sample_controls(0, 0, 0, 0);
        CHECK(func_ov002_022afcf0(s) && s->selected == -1 && !s->mode);
        pc_sample_controls(0, 1, 15, 15);
        CHECK(!Touch_IsPressed());
        pc_sample_controls(0, 1, 15, 15);
        CHECK(func_ov002_022afcf0(s) && s->position == 11 && s->choice == -1);
        /* 022afcf0 resets the held counter from 16 to 14 after each repeat. */
        for (int i = 1; i <= 22; i++) {
            pc_sample_controls(0, 1, 15, 15);
            CHECK(func_ov002_022afcf0(s));
            CHECK(s->position == (i < 16 ? 11 : 10 - (i - 16) / 3));
            CHECK(s->unk20 == (i < 16 ? i + 1 : 14 + (i - 16) % 3));
        }
        pc_sample_controls(0, 0, 0, 0);
        CHECK(func_ov002_022afcf0(s));
    }
    *m = (PcMenu){.mode = -8};
    pc_sample_controls(0x40, 0, 0, 0);
    func_ov002_022a1e60(m);
    CHECK(m->cursor == 2);
    pc_sample_controls(0x20, 0, 0, 0);
    func_ov002_022a1e60(m);
    CHECK(m->cursor == 9);
    pc_sample_controls(0x10, 0, 0, 0);
    func_ov002_022a1e60(m);
    CHECK(m->cursor == 2);
    pc_sample_controls(0x80, 0, 0, 0);
    func_ov002_022a1e60(m);
    CHECK(m->cursor == 0);
    pc_sample_controls(0, 0, 0, 0);
    *busy = delay;
    *s = old;
    *m = saved;
    Touch_Init();
    pc_sound_close();
    puts("EUR menu input: repeat, choices, result scrolling and 252 slider positions OK");
    return 0;
}
