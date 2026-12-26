#include "message/states.h"
static int check_message_timing(void) {
    PcSoundDriver d = {capture_voice, capture_fade, capture_delay, capture_busy};
    void CardData_Free(void);
    CHECK(exercise_card_tables());
    CHECK(pc_sound_open(func_02006c0c("sound/ds_data_hed.sdat", 4, 0), 2880, d));
    BoardMessage m = {.mode = 21, .value = 5};
    CHECK(func_ov002_022bd1fc(&m) && m.pulseTarget == 5 && m.step == 1 && m.timer == 1);
    for (int t = 1; t <= 16; t++) {
        CHECK(func_ov002_022bd1fc(&m));
        CHECK(m.pulse == (t <= 8 ? t : 16 - t) * 32);
    }
    CHECK(!func_ov002_022bd1fc(&m) && !m.mode && m.cooldown == 12);
    m = (BoardMessage){.mode = 26};
    for (int t = 0; t <= 150; t++)
        CHECK(func_ov002_022bd940(&m));
    CHECK(m.step == 2 && !func_ov002_022bd940(&m) && !m.mode && m.cooldown == 12);
    CHECK(func_ov002_022bc2b4(0x10f0) == 0x9c && func_ov002_022bc2b4(0x1a66) == 0xaa &&
          !func_ov002_022bc2b4(0));
    int visible = data_ov002_022d1af8.visible;
    int (*update[])(BoardMessage *) = {func_ov002_022bd428, func_ov002_022bd5a4, func_ov002_022bd804};
    int ids[] = {7, 8, 25};
    for (int i = 0; i < 3; i++) {
        m = (BoardMessage){.mode = 23 + i, .enabled = 1, .value = 1};
        /* One toss with opposite choice and result. A match below
         * exercises the extra 0x4a request at tick 165. */
        if (i == 1)
            m.value |= 1 << 16;
        for (int j = 0; j < 15; j++)
            CHECK(update[i](&m) && m.step == 1);
        CHECK(!data_ov002_022d1af8.visible && !pc_effect_active(ids[i]));
        CHECK(update[i](&m) && m.step == 2 && pc_effect_active(ids[i]));
        BoardEffect *e = data_ov002_022d28fc;
        CHECK(e->id == ids[i] && e->script && Script_IsOpen(e->script));
        int n = loads;
        for (int j = 1; j <= 166; j++)
            CHECK(update[i](&m) && m.step == 2);
        CHECK(loads - n == (i == 0 ? 3 : i == 1 ? 2 : 0));
        CHECK(Script_Close(e->script) && !e->script && !pc_effect_active(ids[i]));
        if (i == 1) {
            BoardMessage match = {.value = 1, .mode = 24, .timer = 165, .step = 2};
            int at = loads;
            CHECK(update[i](&match) && loads == at + 1 && (voices[4].key & 65535) == 0x4a);
            CHECK(match.step == 3);
            match = (BoardMessage){.mode = 24, .step = 2};
            match.value = (1 << 16) | 1;
            match.timer = 165;
            CHECK(update[i](&match) && loads == at + 1);
            CHECK(match.step == 3);
            match = (BoardMessage){.mode = 24, .step = 2, .value = 1};
            match.timer = 35;
            CHECK(update[i](&match) && loads == at + 1);
            match = (BoardMessage){.mode = 24, .step = 2, .timer = 35, .value = 2};
            CHECK(update[i](&match) && loads == at + 2 && (voices[4].key & 65535) == 0x37);
            CHECK(match.step == 3);
        }
        CHECK(update[i](&m) && m.step == 3);
        for (int j = 0; j < 15; j++)
            CHECK(update[i](&m));
        CHECK(m.step == 4 && !update[i](&m) && !m.mode && m.cooldown == 12);
        CHECK(m.enabled && data_ov002_022d1af8.visible);
    }
    /* Let actual command streams issue the close request. This isolated
     * runner drains transfers between ticks without simulating scanlines. */
    struct Run {
        int mode, id;
        int (*tick)(BoardMessage *);
    } runs[] = {{23, 7, update[0]},
                {24, 8, update[1]},
                {25, 25, update[2]},
                {8, 0x35, func_ov002_022bb6fc},
                {9, 0x34, func_ov002_022bb84c},
                {10, 0x33, func_ov002_022bb9d8},
                {11, 0x4b, func_ov002_022bbb18},
                {20, 0x38, func_ov002_022bd080},
                {22, 0x4a, func_ov002_022bd2c4},
                {4, 0x1c, func_ov002_022baf44},
                {5, 0x30, func_ov002_022bb074},
                {6, 0x39, func_ov002_022bb294},
                {7, 0x36, func_ov002_022bb4b8},
                {13, 15, func_ov002_022bbe88},
                {13, 15, func_ov002_022bbe88},
                {16, 0x37, func_ov002_022bc798},
                {16, 0x37, func_ov002_022bc798},
                {18, 0x18, func_ov002_022bccec},
                {18, 0x3d, func_ov002_022bccec},
                {19, 0x1a, func_ov002_022bced8},
                {3, 50, func_ov002_022bade4},
                {14, 14, func_ov002_022bc0b8}};
    BoardMessage *board = &data_ov002_022d1b7c;
    BoardMessage saved = *board;
    extern int Script_GetSharedValue(int), Script_SetSharedValue(unsigned, unsigned);
    extern char data_ov002_022ccfd8[], data_ov002_022ccfec[];
    int version = gSharedState.version, mask = Script_GetSharedValue(20);
    Ov002CardWord cards[6];
    for (int i = 0; i < 6; i++) {
        Ov002CardWord *entry = func_ov002_021afb90(i);
        cards[i] = *entry;
        entry->id = 4007 + i;
    }
    int list_size = 5;
    for (unsigned i = 0; i < sizeof runs / sizeof runs[0]; i++) {
        board->mode = runs[i].mode;
        board->value = 1;
        /* Request 37 packs magnitude, sign and post-change counter total. */
        if (board->mode == 13)
            board->value = runs[i - 1].mode == 13 ? 0x101 : 0x10001;
        if (board->mode == 16)
            board->value = list_size++;
        if (board->mode == 18) {
            gSharedState.version = runs[i].id == 0x18;
            board->value = gSharedState.version ? 5 : 1;
        }
        if (board->mode == 19)
            board->value = 0;
        board->card_id = 4007;
        board->selected = (BoardCard){0};
        board->source = (BoardCard){.slot = 1};
        board->destination = (BoardCard){.side = 1, .slot = 2};
        board->variant = 0;
        board->timer = board->step = board->cooldown = 0;
        board->enabled = 1;
        if (board->mode == 3) {
            CHECK(Script_SetSharedValue(20, 0));
            board->tracking = board->overlap = 1;
            board->active[1] = (BoardCard){.side = 1, .slot = 1};
            board->effects[1] = func_ov002_022bdb88(data_ov002_022d28fc, 50, 1, board->position, NULL);
            CHECK(board->effects[1]);
            CHECK(snprintf(board->paths[61 + 1].name, 32, data_ov002_022ccfd8, 4007) > 0);
            CHECK(snprintf(board->paths[60].name, 32, "%s", data_ov002_022ccfec) > 0);
            CHECK(runs[i].tick(board) && !board->step && !Script_GetSharedValue(20));
            board->selected = board->active[1];
            board->selected.index = 2;
            CHECK(runs[i].tick(board) && board->step == 1 && board->waiting);
            CHECK(Script_GetSharedValue(20) == 2 && board->effect_index == 1);
        }
        int mode = board->mode;
        int at = loads;
        if (mode == 18 && board->value == 5)
            CHECK(gSharedState.version);
        int ticks = 0, opened = 0, closed = 0;
        while (board->mode) {
            CHECK(++ticks < 600);
            runs[i].tick(board);
            if (pc_effect_active(runs[i].id))
                opened++;
            pc_collect_effects(data_ov002_022d28fc);
            CHECK(ScriptPlayer_Update());
            Object3d_Update();
            CHECK(ScriptPlayer_Draw());
            Object3d_Draw();
            int transfers = 0;
            while (func_02010b08() || func_0200c594())
                CHECK(++transfers < 512);
            if (opened && !pc_effect_active(runs[i].id) && !closed)
                closed = ticks;
        }
        CHECK(opened && closed && board->cooldown == 12);
        if (i < 3)
            CHECK(closed == (i == 2 ? 166 : 256) && ticks == closed + 17);
        CHECK(data_02194340.users == 2 && data_ov002_022d1af8.visible);
        if (mode == 3)
            CHECK(!board->waiting && !board->tracking && !board->overlap);
        if (mode == 18)
            CHECK(loads - at == (board->value == 5 ? 6 : 1));
        if (mode == 19)
            CHECK(loads - at == 21);
        if (mode == 16 && board->value == 6)
            CHECK(strstr(board->paths[BOARD_FRAME + 2].name, "4012"));
        if (mode == 16) {
            int rotating = board->value == 6;
            CHECK(board->rotatingList == rotating);
            for (int j = 0; j < (rotating ? 3 : 5); j++) {
                char path[32];
                CHECK(snprintf(path, sizeof path, data_ov002_022ccfd8, 4007 + j + (rotating ? 3 : 0)) >
                      0);
                CHECK(!strcmp(board->paths[BOARD_FRAME + j].name, path));
            }
            CHECK(loads - at == 2 && ticks == closed + 17);
        }
        printf("EUR message %d: script closed at %d, finished at %d\n", runs[i].mode, closed, ticks);
    }
    *board = saved;
    CHECK(Script_SetSharedValue(20, mask));
    gSharedState.version = version;
    for (int i = 0; i < 6; i++)
        *(Ov002CardWord *)func_ov002_021afb90(i) = cards[i];

    data_ov002_022d1af8.visible = visible;
    pc_sound_close();
    CardData_Free();
    puts("EUR messages 21,23-26: pulse, timer, three effect slots, explicit Script_Close and cooldown "
         "OK");
    return 0;
}
