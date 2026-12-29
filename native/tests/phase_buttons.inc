extern void Ov002_SetPhaseBar(void *, int, int);
extern int Ov002_HitTestPhaseBar(int *, int, int, int);
extern void Ov002_DrawPhaseBar(int *);
extern void Ov002_RequestDialogClose(void *);
static int check_phase_buttons(void) {
    int old = gOv002_DuelInfo[1];
    int state[5] = {-1, 7, -1};
    for (int local = 0; local < 2; local++) {
        gOv002_DuelInfo[1] = local;
        for (int side = 0; side < 2; side++) {
            Ov002_SetPhaseBar(state, side, 7);
            CHECK(state[4] == (local || side ? 256 : 128) && state[1] == 7 && state[0] == side);
            u8 *file = File_Load(
                local == side ? "duel2d/phase_player.LZ5bg" : "duel2d/phase_enemy.LZ5bg", 4, 0);
            size_t at = 16, n = duel_block_length(file);
            while (at + 32 <= n && memcmp(file + at, "OBJD", 4)) {
                unsigned size;
                memcpy(&size, file + at + 4, 4);
                CHECK(size >= 8 && size <= n - at);
                at += size;
            }
            CHECK(at + 32 <= n);
            unsigned size;
            memcpy(&size, file + at + 12, 4);
            at += 32 + ((size + 3) & ~3u);
            CHECK(at + 6144 <= n);
            for (int k = 0; k < 6; k++) {
                Ov002_SetPhaseBar(state, side, k);
                u8 *dest = host_obj_tiles[1] + 0x2c00;
                CHECK(state[1] == k && !memcmp(dest, file + at + 1024 * k, 1024));
                dest[0] ^= 1;
                Ov002_SetPhaseBar(state, side, k);
                CHECK(dest[0] == (file[at + 1024 * k] ^ 1));
                dest[0] ^= 1;
            }
            Memory_Free(file);
        }
    }
    gOv002_DuelInfo[1] = old;
    u8 *options = (u8 *)&gSave + sizeof gSave.playTime, prior = *options;
    for (int layout = 0; layout < 4; layout++) {
        *options = (prior & ~24) | (layout << 3);
        int x = layout & 1 ? 233 : 23;
        NNS_G2dInitOamManagerModule();
        CHECK(NNS_G2dGetNewOamManagerInstance(gOv002_BoardOamManager, 0, 128, 0, 32, 1));
        Ov002_DrawPhaseBar(state);
        NNS_G2dApplyOamManagerToHW(gOv002_BoardOamManager);
        for (int k = 0; k < 6; k++) {
            const u8 *sprite = host_oam + 1024 + 8 * k;
            int y = sprite[0];
            CHECK(sprite[2] == (layout & 1 ? 231 : 0));
            CHECK(Ov002_HitTestPhaseBar(state, x, y, 63) == k);
            CHECK(Ov002_HitTestPhaseBar(state, x, y + 19, 63) == k);
            CHECK(Ov002_HitTestPhaseBar(state, x, y + 20, 1 << k) == -1);
            CHECK(Ov002_HitTestPhaseBar(state, x, y, 63 ^ (1 << k)) == -1);
            CHECK(Ov002_HitTestPhaseBar(state, layout & 1 ? 232 : 24, y, 63) == -1);
        }
    }
    *options = prior;
    puts("Phase bar: 24 resource transfers and 120 touch checks against rendered OAM OK");
    return 0;
}
