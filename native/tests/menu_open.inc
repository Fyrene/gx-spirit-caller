static int focus_calls, focus_request;
static void observe_focus(int value) {
    focus_request = value;
    focus_calls++;
}
static int check_open_menu(void) {
    extern unsigned char data_ov002_022d0f2c[];
    extern unsigned short data_ov002_022d1a9c[];
    unsigned short panel[36];
    memcpy(panel, data_ov002_022d1a9c, sizeof panel);
    int *state = (int *)(data_ov002_022d0f2c + 0xd0);
    int saved_focus = state[-2];
    focus_calls = 0;
    int old[4];
    memcpy(old, state, sizeof old);
    PcMenu *m = pc_menu_state(), saved = *m;
    PcSliderState *bar = pc_menu_slider(m), previous = *bar;
    Ov002Duel *d = &data_ov002_022cf16c;
    unsigned phase = d->phase;
    int reply = d->dialogResult;
    Ov002CardRecord record = d->records[10];
    d->phase = 3;
    d->records[10].id = 4007;
    *m = (PcMenu){0};
    int preference = 3;
    memcpy(data_ov002_022d1a9c + 28, &preference, 4);
    d->dialogResult = 17;
    func_ov002_0229f9a4(m, 2, 0x246, 2);
    CHECK(!d->dialogResult && !m->active);
    static const int options[] = {1, 2, 2, 3, 3, 3, 3, 2, 2, 3, 3, -1, 0, 1};
    for (int mode = 0; mode <= 14; mode++) {
        if (mode == 11)
            continue;
        int kind = mode == 14 ? 32 : mode;
        state[0] = 0;
        state[1] = mode * 2;
        unsigned bits = kind == 7 ? 10 : kind == 4 ? 0x2a : kind == 10 ? 0x30250 : 3;
        func_ov002_0229f9a4(m, kind, 0x246, bits);
        CHECK(m->active && !m->closing && m->mode == kind && m->redraw == 1);
        CHECK(m->options == (kind == 32 ? 0 : options[kind]));
        CHECK(state[1] == (mode > 8 ? mode * 2 : 16));
        CHECK(state[0] == ((kind == 12 || kind == 32) ? 0 : 2));
        CHECK(!bar->active && bar->mode == -1 && bar->position == 0);
        if (kind == 7)
            CHECK(m->choice == 4007);
        if (kind == 4)
            CHECK(m->selection == 1 && m->cancel == 1);
        if (kind == 10)
            CHECK(m->index == 3);
        state[-2] = mode & 1;
        focus_request = -1;
        pc_close_menu(m, observe_focus);
        CHECK(focus_request == ((mode & 1) ? 0 : -1));
        CHECK(focus_calls == (mode + 1) / 2 - (mode > 11));
        CHECK(m->closing && !data_ov002_022d1a9c[0]);
    }
    extern int data_0219b2b8, data_ov002_022cd744[];
    int link = data_0219b2b8, kind = d->duelKind, winner = d->winner;
    int *control = data_ov002_022cd744 + data_ov002_022cd73c[1], controller = *control;
    unsigned exp = gSave.experience, wifi = gSave.wifiExperience, points = gSave.points;
    u16 rewards[3] = {gSharedState.experience, gSharedState.wifiExperience, gSharedState.points};
    data_0219b2b8 = 2;
    d->duelKind = 3;
    d->winner = 0;
    *control = 0;
    gSharedState.experience = 11;
    gSharedState.wifiExperience = 17;
    gSharedState.points = 37;
    func_ov002_0229f9a4(m, 11, 0, 0);
    CHECK(!m->active && gSharedState.points == 37);
    d->winner = 1;
    func_ov002_0229f9a4(m, 11, 0, 0);
    CHECK(m->active && state[3] == 1800 && m->options == 1);
    CHECK(gSave.experience == exp + 11 && gSave.wifiExperience == wifi + 17 &&
          gSave.points == points + 37);
    CHECK(!gSharedState.experience && !gSharedState.wifiExperience && !gSharedState.points);
    CHECK(host_io[4096 + 0x42] == 0xde && host_io[4096 + 0x46] == 0x77);
    pc_close_menu(m, observe_focus);
    CHECK(m->closing && !data_ov002_022d1a9c[0]);
    gSharedState.experience = rewards[0];
    gSharedState.wifiExperience = rewards[1];
    gSharedState.points = rewards[2];
    gSave.experience = exp;
    gSave.wifiExperience = wifi;
    gSave.points = points;
    *control = controller;
    d->duelKind = kind;
    d->winner = winner;
    data_0219b2b8 = link;
    puts("EUR puzzle result suppression and shared reward transfer OK");
    d->phase = phase;
    state[-2] = saved_focus;
    d->dialogResult = reply;
    d->records[10] = record;
    *bar = previous;
    *m = saved;
    memcpy(state, old, sizeof old);
    memcpy(data_ov002_022d1a9c, panel, sizeof panel);
    puts("EUR message window: 14 open/close modes and rejected response OK");
    return 0;
}
