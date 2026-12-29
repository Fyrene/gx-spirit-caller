#include "message/states.h"
#include "board_views.inc"
#include "attack_message.inc"
/* Occupy every slot except the one under test. Only that slot owns
 * the real effect. Markers must never be treated as script handles. */
static int check_effect_owner(void) {
    PcBoardEffects *pool = &gOv002_SpriteEffects;
    int a[3] = {23,-51,72}, b[3] = {-70,99,15};
    for (int i = 0; i < 16; ++i) CHECK(!pool->slots[i].script);
    for (int gap = 0; gap <= 16; ++gap) {
        pool->last = 123;
        for (int j = 0; j < 16; ++j)
            pool->slots[j] = (BoardEffect){j == gap ? NULL : &pool->last, 44};
        int *from = gap&1 ? a : NULL;
        int *to = gap&2 ? b : NULL;
        PcScriptSlot *script = Ov002_StartSpriteEffect(pool->slots,73,0x80007fff,from,to);
        if (gap == 16) {
            CHECK(!script);
        } else {
            BoardEffect *slot = &pool->slots[gap];
            CHECK(script && slot->script == script && slot->id == 73);
            CHECK(script->arg == slot && script->callback == Ov002_ClearSpriteEffectSlot);
            CHECK(gOv002_SpriteEffectDefinitions[73].count == 2);
            for (int j = 0; j < 2; ++j) {
                void *o = Script_FindObject(script,3,j);
                CHECK(o && ScriptObject_GetValue(o,13) == 32767 && ScriptObject_GetValue(o,15) == -32768);
                for (int k = 0; k < 3; ++k) {
                    CHECK(ScriptObject_GetValue(o,3+k) == (from ? a[k] : 0));
                    CHECK(ScriptObject_GetValue(o,6+k) == (to ? b[k] : 0));
                }
            }
            CHECK(Script_Close(script) && !slot->script && !slot->id);
        }
        CHECK(pool->last == 123);
        for (int j = 0; j < 16; ++j)
            if (j != gap) CHECK(pool->slots[j].script == &pool->last && pool->slots[j].id == 44);
        pc_reset_board_effects();
        CHECK(!pool->last);
        for (int j = 0; j < 16; ++j) CHECK(!pool->slots[j].script && !pool->slots[j].id);
    }
    puts("16 script positions, signed flags, paired objects, close, full and reset OK");
    return 0;
}
static int placement_sound;
static int check_placement_sound(int id, int channel, int volume, int flags) {
    if (channel != -1 || volume || flags != 1 || placement_sound) abort();
    placement_sound = id;
    return 0;
}
/* Initial step uses the actual effect allocator and script argument slots.
 * The review-messages target independently compares waits and exits. */
static int check_placement_scripts(void) {
    extern char gOv002_BoardView[];
    extern int Card_GetFrame(int);
    int prior = gOv002_DuelStatus.visible;
    const int samples[] = {4335, 4307, 4007, 4021, 4366};
    const int frames[] = {8, 7, 0, 3, 2};
    int tested = 0;
    for (int kind = -1; kind < 5; kind++) {
        if (kind >= 0) CHECK(Card_GetFrame(samples[kind]) == frames[kind]);
        for (int j = 0; j < (kind < 0 ? 4 : 32); j++) {
            int side = j & 1;
            BoardMessage m = {.mode = kind < 0 ? 4 : 5,
                              .card_id = kind < 0 ? 4007 : samples[kind],
                              .position = {-21, 33, 75}};
            int id, flags;
            placement_sound = 0;
            gOv002_DuelStatus.visible = 2;
            if (kind < 0) {
                unsigned short original, bits = (j >> 1) << 15;
                char *flag = gOv002_BoardView + side*0xdc + 10;
                memcpy(&original, flag, 2);
                memcpy(flag, &bits, 2);
                m.selected.side = side;
                CHECK(pc_place_message(&m, check_placement_sound));
                memcpy(flag, &original, 2);
                id = 28;
                flags = j >> 1;
                CHECK(placement_sound == 0x92 && gOv002_DuelStatus.visible == 2);
            } else {
                m.selected.slot = j;
                CHECK(pc_activation_message(&m, check_placement_sound));
                id = j < 16 ? 48 : 49;
                flags = kind | (j == 14 ? 256 : 0);
                CHECK(placement_sound == (j < 16 ? 0x41 : 0) && !gOv002_DuelStatus.visible);
                char expected[32];
                snprintf(expected, sizeof expected, "/card128/%04d.5tx", samples[kind]);
                CHECK(!strcmp(m.paths[58].name, expected));
                CHECK(!strcmp(m.paths[59].name, "/card128/0000.5tx") && m.off_board == (j >= 16));
            }
            CHECK(m.step == 1 && m.timer == 1);
            BoardEffect *slot = gOv002_SpriteEffects.slots;
            CHECK(slot->id == id && slot->script && Script_IsOpen(slot->script));
            CHECK(gOv002_SpriteEffectDefinitions[id].count == (id == 49 ? 2 : 1));
            for (int k = 0; k < gOv002_SpriteEffectDefinitions[id].count; k++) {
                void *o = Script_FindObject(slot->script, 3, k);
                CHECK(o && ScriptObject_GetValue(o, 13) == flags && !ScriptObject_GetValue(o, 15));
                for (int n = 0; n < 3; n++)
                    CHECK(ScriptObject_GetValue(o, 3+n) == m.position[n] && !ScriptObject_GetValue(o, 6+n));
            }
            CHECK(Script_Close(slot->script) && !slot->script && !slot->id);
            tested++;
        }
    }
    gOv002_DuelStatus.visible = prior;
    printf("EUR placement/activation scripts %d, IDs %d %d %d %d %d\n",
           tested, samples[0], samples[1], samples[2], samples[3], samples[4]);
    return 0;
}
static int check_message_timing(void) {
    PcSoundDriver d = observer();
    void CardData_Free(void);
    CHECK(exercise_card_tables());
    CHECK(!check_views());
    CHECK(!check_effect_owner());
    CHECK(!check_placement_scripts());
    CHECK(pc_sound_open(func_02006c0c("sound/ds_data_hed.sdat", 4, 0), 2880, d));
    BoardMessage m = {.mode = 21, .value = 5};
    CHECK(Ov002_UpdateHandShuffleEffect(&m) && m.pulseTarget == 5 && m.step == 1 && m.timer == 1);
    for (int t = 1; t <= 16; t++) {
        CHECK(Ov002_UpdateHandShuffleEffect(&m));
        CHECK(m.pulse == (t <= 8 ? t : 16 - t) * 32);
    }
    CHECK(!Ov002_UpdateHandShuffleEffect(&m) && !m.mode && m.cooldown == 12);
    m = (BoardMessage){.mode = 26};
    for (int t = 0; t <= 150; t++)
        CHECK(Ov002_UpdateDuelStartDelay(&m));
    CHECK(m.step == 2 && !Ov002_UpdateDuelStartDelay(&m) && !m.mode && m.cooldown == 12);
    CHECK(Ov002_GetFieldSpellSound(0x10f0) == 0x9c && Ov002_GetFieldSpellSound(0x1a66) == 0xaa &&
          !Ov002_GetFieldSpellSound(0));
    int visible = gOv002_DuelStatus.visible;
    int (*update[])(BoardMessage *) = {Ov002_UpdateDieRollEffect, Ov002_UpdateCoinTossEffect, Ov002_UpdateHandshakeEffect};
    int ids[] = {7, 8, 25};
    for (int i = 0; i < 3; i++) {
        m = (BoardMessage){.mode = 23 + i, .enabled = 1, .value = 1};
        /* One toss with opposite choice and result. A match below
         * exercises the extra 0x4a request at tick 165. */
        if (i == 1)
            m.value |= 1 << 16;
        for (int j = 0; j < 15; j++)
            CHECK(update[i](&m) && m.step == 1);
        CHECK(!gOv002_DuelStatus.visible && !pc_effect_active(ids[i]));
        CHECK(update[i](&m) && m.step == 2 && pc_effect_active(ids[i]));
        BoardEffect *e = gOv002_SpriteEffects.slots;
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
        CHECK(m.enabled && gOv002_DuelStatus.visible);
    }
    /* Let actual command streams issue the close request. This isolated
     * runner drains transfers between ticks without simulating scanlines. */
    struct Run {
        int mode, id;
        int (*tick)(BoardMessage *);
    } runs[] = {{23, 7, update[0]},
                {24, 8, update[1]},
                {25, 25, update[2]},
                {8, 0x35, Ov002_UpdateNegationEffect},
                {9, 0x34, Ov002_UpdateRemovalEffect},
                {10, 0x33, Ov002_UpdateDestructionEffect},
                {11, 0x4b, Ov002_UpdateRevealEffect},
                {20, 0x38, Ov002_UpdateDeckShuffleEffect},
                {22, 0x4a, Ov002_UpdateMonsterShuffleEffect},
                {4, 0x1c, Ov002_UpdatePlacementEffect},
                {5, 0x30, Ov002_UpdateActivationEffect},
                {6, 0x39, Ov002_UpdateSlotLinkEffect},
                {7, 0x36, Ov002_UpdateMaterialEffect},
                {13, 15, Ov002_UpdateCounterEffect},
                {13, 15, Ov002_UpdateCounterEffect},
                {16, 0x37, Ov002_UpdateFusionEffect},
                {16, 0x37, Ov002_UpdateFusionEffect},
                {18, 0x18, Ov002_UpdateDestinyBoardEffect},
                {18, 0x3d, Ov002_UpdateDestinyBoardEffect},
                {19, 0x1a, Ov002_UpdateFinalCountdownEffect},
                {3, 50, Ov002_UpdateBattleDestructionEffect},
                {1, 65, Ov002_UpdateSummonEffect},
                {15, 60, Ov002_UpdateFieldSpellEffect},
                {17, 0x15, Ov002_UpdateExodiaEffect},
                {27, 76, Ov002_UpdateDuelResultEffect},
                {27, 76, Ov002_UpdateDuelResultEffect},
                {27, 76, Ov002_UpdateDuelResultEffect},
                {14, 14, Ov002_UpdateTurnCounterEffect}};
    BoardMessage *board = &gOv002_DuelEffects;
    BoardMessage saved = *board;
    extern unsigned char gOv002_DuelScene[];
    int old_music = pc_board_music(), result = 0;
    int type = gSharedState.duelType, prior = gSharedState.duelResult;
    int field = gOv002_Duel.fieldSpell;
    PcLifeHud hud = gOv002_DuelStatus;
    extern int Script_GetSharedValue(int), Script_SetSharedValue(unsigned, unsigned);
    extern char gOv002_CardPictureNameFormat[], gOv002_SharedCardEffectPath[];
    int version = gSharedState.version, mask = Script_GetSharedValue(20);
    Ov002CardWord cards[6];
    for (int i = 0; i < 6; i++) {
        Ov002CardWord *entry = Ov002_GetListCard(i);
        cards[i] = *entry;
        entry->id = 4007 + i;
    }
    int list_size = 5;
    CHECK(!check_attack_message(0,1,0));
    CHECK(!check_attack_message(1,0,0));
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
            board->effects[1] = Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 50, 1, board->position, NULL);
            CHECK(board->effects[1]);
            CHECK(snprintf(board->paths[61 + 1].name, 32, gOv002_CardPictureNameFormat, 4007) > 0);
            CHECK(snprintf(board->paths[60].name, 32, "%s", gOv002_SharedCardEffectPath) > 0);
            CHECK(runs[i].tick(board) && !board->step && !Script_GetSharedValue(20));
            board->selected = board->active[1];
            board->selected.index = 2;
            CHECK(runs[i].tick(board) && board->step == 1 && board->waiting);
            CHECK(Script_GetSharedValue(20) == 2 && board->effect_index == 1);
        }
        int mode = board->mode;
        extern char gOv002_BoardView[];
        unsigned char before[20];
        if (mode == 1) {
            memcpy(before, gOv002_BoardView, sizeof before);
            int id = 4007;
            gOv002_BoardView[0] = 1;
            memcpy(gOv002_BoardView + 12, &id, 4);
            BoardCard cursor[2] = {{0}, {0}};
            pc_set_message(board, 1, 2, cursor, pc_close_board_effect);
            CHECK(board->special && !board->step && !board->timer);
        }
        int followed = 0;
        if (mode == 15) {
            board->flag = board->other = 0;
            board->card_id = 0x10f0;
        }
        if (mode == 17) {
            int music = 38;
            memcpy(gOv002_DuelScene + 0xd8, &music, sizeof music);
            CHECK(pc_board_music() == music && Sound_PlayMusic(music, 1, 0, 0));
            board->value = 0;
        }
        if (mode == 27) {
            board->value = ++result;
            gSharedState.duelType = result;
            gSharedState.duelResult = result;
            gOv002_DuelStatus.enabled = 1;
            gOv002_DuelStatus.countdown = 0;
            gOv002_Duel.fieldSpell = 0x10f0;
            CHECK(Sound_PlayEffect(0x9c, -1, 0, 1));
        }
        int gains = moves, second = 0;
        int at = loads;
        if (mode == 18 && board->value == 5)
            CHECK(gSharedState.version);
        int ticks = 0, opened = 0, closed = 0;
        while (board->mode) {
            CHECK(++ticks < 600);
            runs[i].tick(board);
            if (mode == 1 && board->followCard)
                followed++;
            if (mode == 17 && pc_effect_active(0x16))
                second++;
            if (mode == 27 && ticks == 11) {
                CHECK(voices[4].state < 0);
                CHECK(Sound_GetCurrentMusic() == 41 + result);
            }
            if (pc_effect_active(runs[i].id))
                opened++;
            pc_collect_effects(gOv002_SpriteEffects.slots);
            CHECK(ScriptPlayer_Update());
            Object3d_Update();
            CHECK(ScriptPlayer_Draw());
            Object3d_Draw();
            int transfers = 0;
            while (TextureVram_ProcessUpload() || Object3d_UploadAdjustedPalette())
                CHECK(++transfers < 512);
            if (opened && !pc_effect_active(runs[i].id) && !closed)
                closed = ticks;
        }
        if (mode == 17 || mode == 27) {
            int pending = mode == 17 ? 22 : 76;
            CHECK(gScriptPlayer.users == 3 && pc_effect_active(pending));
            BoardEffect *slot = NULL;
            for (int j = 0; j < 16; j++)
                if (gOv002_SpriteEffects.slots[j].id == pending && gOv002_SpriteEffects.slots[j].script)
                    slot = &gOv002_SpriteEffects.slots[j];
            CHECK(slot);
            int elapsed = 0;
            while (slot->script && elapsed < 420) {
                CHECK(ScriptPlayer_Update());
                Object3d_Update();
                CHECK(ScriptPlayer_Draw());
                Object3d_Draw();
                int transfers = 0;
                while (TextureVram_ProcessUpload() || Object3d_UploadAdjustedPalette())
                    CHECK(++transfers < 512);
                elapsed++;
            }
            if (mode == 17)
                CHECK(!slot->script && elapsed < 420);
            else {
                /* Effect 76 loops via F8. Observe persistence before fixture teardown. */
                CHECK(slot->script && Script_IsOpen(slot->script) && !closed && elapsed == 420);
                CHECK(Script_Close(slot->script) && !slot->script);
                closed = ticks + elapsed;
            }
            printf("EUR effect %d: %d post-message updates, teardown=%d\n", pending, elapsed,
                   mode == 27);
        }
        CHECK(opened && closed && board->cooldown == 12);
        if (i < 3)
            CHECK(closed == (i == 2 ? 166 : 256) && ticks == closed + 17);
        CHECK(gScriptPlayer.users == 2 && gOv002_DuelStatus.visible);
        if (mode == 1) {
            CHECK(followed == 47 && board->modelId == 4007 && board->hasPopup);
            CHECK(!board->special && !board->followCard && !board->startModel);
            CHECK(loads - at == 2 && ticks == closed + 2);
            memcpy(gOv002_BoardView, before, sizeof before);
        }
        if (mode == 15) {
            CHECK(board->enabled && board->flag == 0x10f0 && board->other == 240);
            CHECK(board->motion[0] == 1 && Script_GetSharedValue(8) == 1 && ticks == 152);
            CHECK((voices[4].key & 65535) == 0x9c && level == 30);
            board->mode = 15;
            board->step = board->timer = board->card_id = 0;
            for (int n = 1; n < 92; n++)
                CHECK(Ov002_UpdateFieldSpellEffect(board));
            CHECK(!Ov002_UpdateFieldSpellEffect(board) && !board->flag && !board->other);
            CHECK(board->enabled && !Script_GetSharedValue(8));
        }
        if (mode == 17) {
            CHECK(moves == gains + 1 && move_frames == 30 && second);
            CHECK(ticks == 576 && closed == 259 && !pc_effect_active(22));
            CHECK(loads - at == 8);
        }
        if (mode == 27) {
            CHECK(!board->enabled && gOv002_DuelStatus.countdown);
            CHECK((voices[4].key & 65535) == 0x5e);
            CHECK(ticks == (result == 1 ? 282 : result == 2 ? 322 : 302));
        }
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
                CHECK(snprintf(path, sizeof path, gOv002_CardPictureNameFormat, 4007 + j + (rotating ? 3 : 0)) >
                      0);
                CHECK(!strcmp(board->paths[BOARD_FRAME + j].name, path));
            }
            CHECK(loads - at == 2 && ticks == closed + 17);
        }
        printf("EUR message %d: script %s at %d, finished at %d\n", runs[i].mode,
               mode == 27 ? "released by test" : "closed", closed, ticks);
    }
    *board = saved;
    CHECK(Script_SetSharedValue(20, mask));
    pc_set_board_music(old_music);
    int restored;
    memcpy(&restored, gOv002_DuelScene + 0xd8, sizeof restored);
    CHECK(restored == old_music);
    gSharedState.duelType = type;
    gSharedState.duelResult = prior;
    gOv002_Duel.fieldSpell = field;
    gOv002_DuelStatus = hud;
    gSharedState.version = version;
    for (int i = 0; i < 6; i++)
        *(Ov002CardWord *)Ov002_GetListCard(i) = cards[i];

    gOv002_DuelStatus.visible = visible;
    pc_sound_close();
    CardData_Free();
    puts("EUR messages 21,23-26: pulse, timer, three effect slots, explicit Script_Close and cooldown "
         "OK");
    return 0;
}
