#include "menu/rewards.h"
static int check_menu_update(void) {
    extern unsigned char gOv002_DuelScene[];
    extern unsigned short gOv002_ActionMenu[];
    extern int gLinkKind, Card_GetOwnedCount(int);
    extern void Card_Give(int, int);
    extern int Ov002_IsNewDuelBonus(int);
    PcMenu *m = pc_menu_state(), saved = *m;
    PcSliderState *slider = pc_menu_slider(m), old = *slider;
    int *state = (int *)(gOv002_DuelScene + 0xd0);
    int prev[6];
    memcpy(prev, state - 2, sizeof prev);
    u16 panel[36];
    memcpy(panel, gOv002_ActionMenu, sizeof panel);
    Save save = gSave;
    SharedState shared = gSharedState;
    Ov002Duel *d = &gOv002_Duel;
    int answer = d->dialogResult, winner = d->winner, kind = d->duelKind, link = gLinkKind;
    PcSoundDriver driver = observer();
    CHECK(pc_sound_open(func_02006c0c("sound/ds_data_hed.sdat", 4, 0), 2880, driver));
    Touch_Init();
    state[-2] = 0;
    for (int pick = 0; pick < 2; pick++) {
        *m = (PcMenu){0};
        state[0] = state[1] = 0;
        pc_sample_controls(0, 0, 0, 0);
        Ov002_OpenDialog(m, 1, 0x246, 3);
        CHECK(m->active && m->options == 2 && state[1] == 16);
        for (int i = 0; i < 16; i++) {
            Ov002_UpdateDialog(m);
            state[1]--;
        }
        CHECK(m->fade == 16 && !state[1]);
        if (pick != m->selection) {
            pc_sample_controls(16, 0, 0, 0);
            Ov002_UpdateDialog(m);
        }
        CHECK(m->selection == pick);
        int expected = m->buttons[pick].value;
        pc_sample_controls(1, 0, 0, 0);
        Ov002_UpdateDialog(m);
        CHECK(m->buttons[pick].state == 1 && !m->closing);
        pc_sample_controls(0, 0, 0, 0);
        for (int t = 0; t < 15; t++) {
            CHECK(!m->closing);
            state[1]--;
            Ov002_UpdateDialog(m);
        }
        CHECK(m->closing && d->dialogResult == expected);
        for (int t = 0; t < 17; t++)
            Ov002_UpdateDialog(m);
        CHECK(!m->active && !state[0]);
    }
    gLinkKind = 0;
    gSharedState.opponentLevel = 1;
    gSave.level = 1;
    gSave.looks = 0;
    gSave.experience = 0;
    d->winner = 1;
    d->duelKind = 0;
    *m = (PcMenu){.active = 1, .mode = 11};
    gSharedState.frame = 23;
    Ov002_UpdateDialog(m);
    CHECK(!m->total);
    gSharedState.frame++;
    Ov002_UpdateDialog(m);
    CHECK(m->total == 1 && m->f54 == 60 && m->f50 == 70 && m->count == 2 && m->icons[1] == 0x8001);
    for (int t = 0; t < 130; t++) {
        gSharedState.frame++;
        Ov002_UpdateDialog(m);
    }
    CHECK(!m->f50 && !m->f54 && gSave.experience == 70);
    unsigned initial_dp = gSave.points;
    int ticks = 0;
    while (m->total < 118) {
        CHECK(++ticks < 6000);
        gSharedState.frame++;
        pc_sample_controls(m->total == 117 && m->f50 ? 1 : 0, 0, 0, 0);
        Ov002_UpdateDialog(m);
        CHECK(m->count <= 96);
    }
    CHECK(m->count >= 4 && (m->icons[m->count - 1] & 0x7fff) == 117);
    CHECK(m->f58 > 0 && gSave.points == initial_dp + m->f58);
    printf("EUR results: %d rows, %d points, %d ticks after XP\n", m->count, m->f58, ticks);
    pc_sample_controls(0, 0, 0, 0);
    /* Independent checks for the spirit bonus and the title threshold. */
    m->count = 2;
    m->scroll = m->f2c = 0;
    gSave.looks = 4 << 20;
    gSave.spiritStates[3].level = 2;
    CHECK(Ov002_GetResultAmount(m, 1) == 77);
    gSave.looks = 0;
    gSave.points = 99999;
    gSave.newTitle = 0;
    gSave.titles[0] &= ~256u;
    m->total = 117;
    m->f50 = 100;
    pc_sample_controls(1, 0, 0, 0);
    Ov002_UpdateDialog(m);
    CHECK(!m->f50 && gSave.points == 100099 && gSave.newTitle && (gSave.titles[0] & 256));
    pc_sample_controls(0, 0, 0, 0);
    m->icons[2] = 13;
    m->icons[3] = 0x800d;
    m->count = 4;
    m->closing = 1;
    m->fade = 0;
    CHECK(Ov002_IsNewDuelBonus(9));
    Ov002_UpdateDialog(m);
    CHECK(!m->active && !Ov002_IsNewDuelBonus(9) && Ov002_IsNewDuelBonus(10));
    Card_Give(4007, 10);
    CHECK(Card_GetOwnedCount(4007) == 9 && Card_HasMark(4007, 0));
    gSave = save;
    gSharedState = shared;
    d->dialogResult = answer;
    d->winner = winner;
    d->duelKind = kind;
    gLinkKind = link;
    memcpy(state - 2, prev, sizeof prev);
    memcpy(gOv002_ActionMenu, panel, sizeof panel);
    *slider = old;
    *m = saved;
    pc_sound_close();
    puts("EUR menu update: both keypad answers, delayed close, XP, DP, title and card cap OK");
    return 0;
}
