/* Overlay 14 lifecycle in isolation. Same pads as compare.CASES["character"]. */
#include "creation/game/ov014_core.h"
#include "duel_host.h"
#include "controls.h"
#include "story_scene.h"
#include "save/game_save.h"
#include "effect_audio.h"
#include "card.h"
#include "records.h"
#include "script_data.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"creation line %d failed: %s\n",__LINE__,#x);return 1; } } while (0)
int main(int argc, char **argv) {
    CHECK(argc == 3 && duel_script_data_load("pc-scripts.bin") && duel_check_input_contracts());
    CHECK(duel_records_load("duel-records.bin") && card_open_eur(argv[1]));
    CHECK(pc_backup_create(argv[2]));
    const uint16_t name[] = {'D','e','S','m','u','M','E'};
    CHECK(pc_set_owner(2, name, 7) && pc_start_title());
    void *sdat = func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    CHECK(pc_begin_duel(pc_effect_driver()));
    static PcSurface main_screen;
    static PcScreen sub;
    int last = -1, done = 0;
    pc_init_creation();
    for (int tick = 0; tick < 6250; ++tick) {
        unsigned pad;
        CHECK(scanf("%u", &pad) == 1);
        if (tick < 5878)
            continue;
        pc_sample_controls(pad, 0, 0, 0);
        if (gOv014_Scene.step != last || pad) {
            last = gOv014_Scene.step;
            fprintf(stderr, "tick %d phase %d pad %u name %.31s\n", tick, last, pad, gOv014_Menu.name);
        }
        done = Ov014_RunCharaMakeScene();
        size_t bad = 0;
        CHECK(pc_present_duel(&main_screen, &sub, &bad));
        pc_audio_silent_tick();
        CHECK(pc_finish_tick());
        if (done) break;
    }
    CHECK(done && !strcmp(gSave.name, gOv014_Menu.name));
    CHECK(!strcmp(gSave.name, "DeSmuMa") && gSave.looks == 0x52008442u);
    fprintf(stderr, "saved name %.31s looks %08x\n", gSave.name, (unsigned)gSave.looks);
    CHECK(pc_end_duel());
    pc_effect_detach();
    CHECK(pc_backup_close());
    return 0;
}
