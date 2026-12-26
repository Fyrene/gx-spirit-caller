#include "game/ov012_core.h"
#include "duel_host.h"
#include "story_scene.h"
#include "save/game_save.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "Room check failed at %d: %s\n", __LINE__, #x); return 1; } } while (0)

int replay_room(const char *file, const char *keys) {
    static PcSurface main_screen;
    static PcScreen sub_screen;
    CHECK(keys && pc_scene_mode() == 4 && pc_backup_create(file));
    FILE *input = fopen(keys, "r");
    const char *path = getenv("GX_ROOM_SCREENS");
    FILE *frames = path ? fopen(path, "wbx") : NULL;
    CHECK(!path || frames);
    unsigned char at_write[PC_SAVE_BYTES], reloaded[PC_SAVE_BYTES];
    int next, key;
    CHECK(input && fscanf(input, "%d%d", &next, &key) == 2);
    int last = -1, entered = 0, write_tick = -1;
    for (int tick = 0; tick < 1400; tick++) {
        int held = 0;
        if (tick == next) {
            held = key;
            if (fscanf(input, "%d%d", &next, &key) != 2)
                next = -1;
        }
        CHECK(!pc_duel_step(held, 0, 0, 0));
        if (pc_scene_mode() == 6 && !entered) {
            CHECK(gSharedState.result == 1 && gSharedState.choice == 2);
            entered = 1;
        }
        int pc = gOv000_Script.state.pc;
        if (frames && tick % 25 == 0)
            CHECK(fwrite(pc_visible_display(), sizeof(PcDisplay), 1, frames) == 1);
        if (frames)
            fprintf(stderr, "camp %d %d %d %d %d %d %d %d %d\n",
                    tick, gSharedState.frame, pc_scene_mode(), gSharedState.step,
                    entered ? (int)gOv012_Room.step : -1, entered ? (int)gOv012_Room.object : -1,
                    pc, Sleep_IsDisabled(), Save_Exists());
        if (last != pc || held || tick % 100 == 0) {
            fprintf(stderr, "home %d key %d mode %d step %d room %d obj %d pc %d fold %d saved %d\n",
                    tick, held, pc_scene_mode(), gSharedState.step, gOv012_Room.step,
                    gOv012_Room.object, pc, Sleep_IsDisabled(), Save_Exists());
        }
        if (Save_Exists() && write_tick == -1) {
            CHECK(entered && last == 29 && pc == 30 && Sleep_IsDisabled());
            write_tick = tick;
            pc_save_snapshot(at_write);
        }
        last = pc;
        size_t bad = 0;
        CHECK(pc_present_duel(&main_screen, &sub_screen, &bad) && pc_finish_tick());
        if (write_tick >= 0 && Ov000_IsScriptDone() && gOv012_Room.step == STEP_CHOOSE)
            break;
    }
    CHECK(!fclose(input));
    CHECK(!frames || !fclose(frames));
    CHECK(next == -1 && gOv012_Room.step == STEP_CHOOSE);
    CHECK(entered && write_tick >= 0 && !Sleep_IsDisabled() && Ov000_IsScriptDone());
    CHECK(pc_backup_close() && pc_backup_open_readonly(file));
    CHECK(Save_CheckBackup() && Save_Exists() && Save_Read() && pc_backup_close());
    pc_save_snapshot(reloaded);
    CHECK(!memcmp(at_write, reloaded, sizeof at_write));
    return 0;
}
