#include "game/ov003_core.h"
extern void write_deck_label(int side, const char *name);
extern void write_deck_language(int side, signed char language);
extern int read_name_language(int side);

static int check_janken_input(void) {
    const void *audio = func_02006c0c("sound/ds_data_hed.sdat", 4, 0);
    CHECK(audio && pc_sound_open(audio, card_length(audio), observer()));
    SharedState saved = gSharedState;
    int seed = gRandSeed;
    unsigned chapter = gSave.system.chapter;
    Janken *j = &gOv003_Janken;
    JankenData *scene = &gOv003_SceneState;
    gSharedState.player = 0;
    gSharedState.controls[0] = CONTROL_PLAYER;
    gSharedState.controls[1] = CONTROL_COMPUTER;
    gSharedState.unkbbc[1] = 69;
    strcpy(gSharedState.names[1], "opponent");
    write_deck_label(1, "deck");
    CHECK(!strcmp(Ov003_GetPlayerName(j, 1), "opponent"));
    CHECK(!strcmp(gSharedState.deckNames[1], "deck") && !strcmp(Ov003_GetDeckName(j, 1), "deck"));
    CHECK(!Ov003_GetPlayerTitle(j, 1));
    gSharedState.nameLanguages[1] = 3;
    write_deck_language(1, 1);
    CHECK(read_name_language(1) == 3 && gSharedState.deckNameLanguages[1] == 1);
    CHECK(Ov003_ReceiveMessage() && !scene->handReceived && !scene->orderReceived);
    Touch_Init();
    pc_sample_controls(KEY_LEFT, 0, 0, 0);
    CHECK(!Ov003_ChooseHand(j) && j->hand == HAND_PAPER);
    pc_sample_controls(KEY_A, 0, 0, 0);
    CHECK(Ov003_ChooseHand(j) && scene->playerHand == HAND_PAPER);
    pc_sample_controls(0, 1, 144, 136);
    CHECK(!Ov003_ChooseHand(j) && j->hand == HAND_SCISSORS);
    pc_sample_controls(0, 0, 0, 0);
    CHECK(Ov003_ChooseHand(j) && scene->playerHand == HAND_SCISSORS);
    pc_sample_controls(0, 1, 248, 150);
    CHECK(!Ov003_ChooseHand(j) && j->hand == HAND_SCISSORS);
    pc_sample_controls(0, 0, 0, 0);
    CHECK(!Ov003_ChooseHand(j));
    scene->result = 1;
    pc_sample_controls(KEY_DOWN, 0, 0, 0);
    CHECK(!Ov003_ChooseOrder(j) && scene->order == ORDER_SECOND);
    pc_sample_controls(KEY_A, 0, 0, 0);
    CHECK(Ov003_ChooseOrder(j) && scene->order == ORDER_SECOND);
    pc_sample_controls(0, 0, 0, 0);
    scene->result = -1;
    for (unsigned s = 1; s <= 8; ++s) {
        Runtime_SetRandomSeed(s);
        j->timer = 0;
        for (int tick = 1; tick < 32; ++tick)
            CHECK(!Ov003_ChooseOrder(j) && scene->order == ((tick / 8) & 1));
        CHECK((unsigned)gRandSeed == s && Ov003_ChooseOrder(j));
        unsigned next = s * 0x41c64e6du + 12345;
        CHECK((unsigned)gRandSeed == next && scene->order == (((next >> 16) & 3) != 0));
    }
    u16 tiles[64] = {0};
    Ov003_WriteMap(j, tiles, 25, 3, 2, 2);
    CHECK(tiles[0] == 0x2019 && tiles[3] == 0 && tiles[34] == 0x201e);
    gSave.system.chapter = 22;
    CHECK(Ov003_HasSpirit(j, 1) && !Ov003_HasSpirit(j, 75));
    gSave.system.chapter++;
    CHECK(Ov003_HasSpirit(j, 75));
    *j = (Janken){0};
    *scene = (JankenData){0};
    gSave.system.chapter = chapter;
    gRandSeed = seed;
    gSharedState = saved;
    pc_sound_close();
    puts("EUR Janken labels, touch edges, hand, order and eight CPU seeds OK");
    return 0;
}
