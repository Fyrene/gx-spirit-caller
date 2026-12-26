/* Continue the cancellation branch with only pad inputs. Keep the
 * result step independent of the music manager's completion signal. */
static int check_defeat(Ov002Duel *duel, int delay, int held) {
    static const struct {
        int tick, key;
    } pulses[] = {{7000, 1},   {7210, 2},   {7280, 16}, {7330, 16}, {7400, 1}, {7600, 1},  {9150, 1},
                  {9350, 2},   {9420, 16},  {9470, 16}, {9540, 1},  {9740, 1}, {11200, 1}, {11400, 2},
                  {11470, 16}, {11520, 16}, {11590, 1}, {11790, 1}, {13400, 1}};
    unsigned at = 0;
    int damage = 0, zero = 0, result = 0, finished = 0;
    for (int tick = 6901 + delay; tick <= 14500 + delay; tick++) {
        unsigned keys = 0;
        if (at < sizeof pulses / sizeof pulses[0] && tick == pulses[at].tick + delay)
            keys = pulses[at++].key;
        int done = pc_duel_step(keys, 0, 0, 0);
        if (!damage && duel->players[0].lifePoints == 4800)
            damage = tick;
        if (!zero && !duel->players[0].lifePoints)
            zero = tick;
        if (!result && duel->duelStep == 3)
            result = tick;
        if (tick == 13100 + delay || tick == 13400 + delay || done || getenv("GX_ALL_3D")) {
            static PcSurface main_surface;
            static PcScreen lower;
            size_t bad = 0;
            CHECK(pc_present_duel(&main_surface, &lower, &bad));
        }
        CHECK(pc_finish_tick());
        if (done) {
            finished = tick;
            break;
        }
    }
    printf("defeat damage %d zero %d result %d finished %d music %d winner %d\n", damage, zero, result,
           finished, Sound_GetCurrentMusic(), duel->winner);
    CHECK(damage && zero > damage && result > zero && duel->turnCount == 11 && duel->winner == 2);
    CHECK(duel->players[0].result == 0 && duel->players[1].result == 1 &&
          duel->players[1].lifePoints == 8000);
    CHECK(data_ov002_022cd73c[137] == 2 && data_ov002_022cd73c[138] == 1);
    if (held) {
        CHECK(!finished && Sound_GetCurrentMusic() == 43);
    } else {
        CHECK(finished > result && Sound_GetCurrentMusic() < 42);
    }
    return 0;
}
