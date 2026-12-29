extern unsigned char gKeys[];
extern unsigned gSharedState_DuelWinsInMatch[];
extern int gSharedState_DuelistIds[];
extern int gOv002_DuelInfo[];
uintptr_t scene_owner_address(void);
void set_scene_match(int opponent, int id);
int read_scene_result(void);
int Ov002_ChooseDuelMusic(void);
void Ov002_RecordDuelResult(int, int);
void save_test_scene(void);
void restore_test_scene(void);
static int check_shared_scene(void) {
    uintptr_t base = scene_owner_address();
    REQUIRE((uintptr_t)gKeys == base + 0xb00 && (uintptr_t)gSharedState_DuelWinsInMatch == base + 0xb94 &&
            (uintptr_t)gSharedState_DuelistIds == base + 0xbbc);
    Ov002Duel *d = &gOv002_Duel;
    int local = gOv002_DuelInfo[1];
    int round_step=gOv002_DuelInfo[4];
    Ov002Duel saved_duel = *d;
    save_test_scene();
    for (int side = 0; side < 2; side++) {
        gOv002_DuelInfo[1] = side;
        gSharedState_DuelWinsInMatch[0] = gSharedState_DuelWinsInMatch[1] = 0;
        set_scene_match(1 - side, 24);
        REQUIRE(gSharedState_DuelistIds[1 - side] == 24);
        d->timeUpTurn = 0xffff;
        d->players[0].lifePoints = d->players[1].lifePoints = 8000;
        REQUIRE(Ov002_ChooseDuelMusic() == 14);
        gSharedState_DuelistIds[1 - side] = 52;
        REQUIRE(Ov002_ChooseDuelMusic() == 5);
        d->players[side].lifePoints = 4000;
        REQUIRE(Ov002_ChooseDuelMusic() == 11);
        Ov002_RecordDuelResult(1, 0);
        REQUIRE(!read_scene_result() && gSharedState_DuelWinsInMatch[side] == 1);
        Ov002_RecordDuelResult(1, 0);
        REQUIRE(read_scene_result() == 1 && gSharedState_DuelWinsInMatch[side] == 2);
    }
    gOv002_DuelInfo[1] = local;
    gOv002_DuelInfo[4]=round_step;
    *d=saved_duel;
    restore_test_scene();
    puts("EUR shared scene, match wins and track selection for both sides OK");
    return 0;
}
