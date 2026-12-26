extern unsigned char gKeys[];
extern unsigned data_02104c40[];
extern int data_02104c68[];
extern int data_ov002_022cd73c[];
uintptr_t scene_owner_address(void);
void set_scene_match(int opponent, int id);
int read_scene_result(void);
int func_ov002_02299d34(void);
void func_ov002_0229a68c(int, int);
void save_test_scene(void);
void restore_test_scene(void);
static int check_shared_scene(void) {
    uintptr_t base = scene_owner_address();
    REQUIRE((uintptr_t)gKeys == base + 0xb00 && (uintptr_t)data_02104c40 == base + 0xb94 &&
            (uintptr_t)data_02104c68 == base + 0xbbc);
    Ov002Duel *d = &data_ov002_022cf16c;
    int local = data_ov002_022cd73c[1];
    int round_step=data_ov002_022cd73c[4];
    Ov002Duel saved_duel = *d;
    save_test_scene();
    for (int side = 0; side < 2; side++) {
        data_ov002_022cd73c[1] = side;
        data_02104c40[0] = data_02104c40[1] = 0;
        set_scene_match(1 - side, 24);
        REQUIRE(data_02104c68[1 - side] == 24);
        d->timeUpTurn = 0xffff;
        d->players[0].lifePoints = d->players[1].lifePoints = 8000;
        REQUIRE(func_ov002_02299d34() == 14);
        data_02104c68[1 - side] = 52;
        REQUIRE(func_ov002_02299d34() == 5);
        d->players[side].lifePoints = 4000;
        REQUIRE(func_ov002_02299d34() == 11);
        func_ov002_0229a68c(1, 0);
        REQUIRE(!read_scene_result() && data_02104c40[side] == 1);
        func_ov002_0229a68c(1, 0);
        REQUIRE(read_scene_result() == 1 && data_02104c40[side] == 2);
    }
    data_ov002_022cd73c[1] = local;
    data_ov002_022cd73c[4]=round_step;
    *d=saved_duel;
    restore_test_scene();
    puts("EUR shared scene, match wins and track selection for both sides OK");
    return 0;
}
