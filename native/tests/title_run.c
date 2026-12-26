#include "duel_host.h"
#include "story_scene.h"
#include "game/scene2d.h"
#include "game/ov000_story.h"
#include "save/game_save.h"
#include "effect_audio.h"
#include "card.h"
#include "records.h"
#include "script_data.h"
#include <stdio.h>
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"title line %d failed: %s\n",__LINE__,#x);return 1; } } while (0)
int main(int argc, char **argv) {
    CHECK(argc == 5 && duel_script_data_load("pc-scripts.bin") && duel_check_input_contracts());
    CHECK(duel_records_load("duel-records.bin") && card_open_eur(argv[1]));
    CHECK(pc_backup_create(argv[2]));
    const uint16_t name[] = {'D','e','S','m','u','M','E'};
    CHECK(pc_set_owner(2, name, 7) && pc_start_title());
    void *sdat = func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    CHECK(pc_begin_duel(pc_effect_driver()));
    FILE *frames = fopen(argv[3], "wb");
    CHECK(frames);
    static PcSurface main_screen;
    static PcScreen sub;
    int count = atoi(argv[4]);
    CHECK(count > 0 && count <= 100000);
    for (int tick = -7; tick < count; ++tick) {
        unsigned pad = 0;
        if (tick >= 0)
            CHECK(scanf("%u", &pad) == 1 && pad <= 1023);
        fprintf(stderr, "tick %d mode %d step %d result %d pc %d\n", tick, pc_scene_mode(),
                gSharedState.step, gSharedState.result, gOv000_Script.state.pc);
        int mode = pc_scene_mode();
        CHECK(!pc_duel_step(pad, 0, 0, 0));
        if (mode == 42 && pc_scene_mode() != mode)
            fprintf(stderr, "creation %d %.20s %08x\n", tick, gSave.name, (unsigned)gSave.looks);
        CHECK(fwrite(pc_visible_display(), sizeof(PcDisplay), 1, frames)==1);
        size_t bad = 0;
        CHECK(pc_present_duel(&main_screen, &sub, &bad));
        pc_audio_silent_tick();
        CHECK(pc_finish_tick());
    }
    CHECK(!fclose(frames));
    CHECK(pc_end_duel());
    pc_effect_detach();
    CHECK(pc_backup_close());
    return 0;
}
