/* Continue the West encounter through the result, using pad inputs only. */
#include "controls.h"
#include "story_scene.h"

/* EUR trace boundary only. The save's stack depth follows eight records. */
static void trace_return(void) {
    if (!getenv("GX_RESULT_TRACE"))
        return;
    extern char *GetSystemWork(void);
    const unsigned char *system = (const unsigned char *)GetSystemWork();
    fprintf(stderr, "transition %d %d %d %d %d %d %d %u %u %u\n",
            gSharedState.frame, pc_scene_mode(), gSharedState.step, gSharedState.duelResult,
            gSharedState.duelStep, gSharedState.result, gSharedState.choice,
            read32((const unsigned char *)&gSave + 0xa38), read32(system + 0x8d0),
            gSharedState.random);
}

/* Prime the display from the final board and all visible fade steps
 * before capturing the map. Do not retain the last early combat frame. */
static int render_exit_step(void) {
    static PcSurface upper;
    static PcScreen lower;
    size_t bad = 0;
    return pc_present_duel(&upper, &lower, &bad);
}

static int play_map_result(Ov002Duel *d, const char *path) {
    FILE *stream = fopen(path, "r");
    CHECK(stream);
    int tick = 30000, next, finished = 0;
    unsigned keys;
    const char *late = getenv("GX_RESULT_LATE");
    const char *duration = getenv("GX_RESULT_HELD");
    int held = duration && !strcmp(duration, "1");
    int release = 0;
    unsigned previous = 0;
    CHECK(!(held && late && !strcmp(late, "1")));
    while (!finished && fscanf(stream, "%d %u", &next, &keys) == 2) {
        if (late && !strcmp(late, "1") && next == 40000) {
            CHECK(keys == 2);
            next += 5;
        }
        CHECK(next > tick && next <= 60000 && keys <= 1023);
        while (!finished && tick < next) {
            ++tick;
            if (tick == next) {
                CHECK(tick >= release);
                previous = keys;
                release = tick + (held ? 3 : 1);
            }
            unsigned pad = tick < release ? previous : 0;
            finished = pc_duel_step(pad, 0, 0, 0);
            if (getenv("GX_RETURN_SCREENS") && tick >= 46000)
                CHECK(render_exit_step());
            if (getenv("GX_RESULT_TRACE")) {
                PcKeys sample = pc_read_keys();
                fprintf(stderr, "sample %d %d %u %u %u %u %u %u %u\n", tick, gSharedState.frame,
                        sample.previous, sample.current, sample.pressed, sample.repeat, sample.rapid,
                        sample.repeat_count, sample.rapid_count);
            }
            if (pad || finished || getenv("GX_RESULT_TRACE"))
                fprintf(stderr, "result %d %u turn %u phase %u sel %d/%d id %d LP %u/%u step %d winner %d\n",
                        tick, pad, d->turnCount, d->phase, d->selectionKind, d->selectionActive,
                        d->selectedId, d->players[0].lifePoints, d->players[1].lifePoints,
                        d->duelStep, d->winner);
            CHECK(pc_finish_tick());
        }
    }
    CHECK(!fclose(stream));
    CHECK(finished && d->duelStep == 3 && d->winner == 2 && !d->players[0].lifePoints);
    CHECK(d->turnCount == 29 && d->players[1].lifePoints == 8400);
    extern unsigned int SysWork_GetTime(void);
    int before = SysWork_GetTime();
    for (unsigned frame = 1; frame <= 16; ++frame) {
        CHECK(!pc_result_ready() && pc_duel_step(0, 0, 0, 0));
        if (frame < 16 && getenv("GX_RETURN_SCREENS"))
            CHECK(render_exit_step());
        if (frame < 16)
            CHECK(!pc_result_ready() && pc_finish_tick());
    }
    CHECK(pc_result_ready() &&
          !memcmp((unsigned char *)&gSharedState + offsetof(SharedState, random),
                  data_ov002_022cd73c, 556));
    CHECK((int)SysWork_GetTime() == (before > 197 ? 255 : before + 58));
    fprintf(stderr, "map result handoff %d clock %d time %d to %d\n",
            tick + 16, gSharedState.frame, before, (int)SysWork_GetTime());
    return 0;
}
