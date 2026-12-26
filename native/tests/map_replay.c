#include "duel_host.h"
#include "game/ov011_core.h"
#include "story_scene.h"
#include <stdio.h>
#include <stdlib.h>

#define REQUIRE(x) do { if (!(x)) { fprintf(stderr, "Map check failed: %s\n", #x); return 1; } } while (0)
int replay_map(const char *keys) {
    static PcSurface main_screen;
    static PcScreen sub;
    FILE *input = fopen(keys, "r");
    REQUIRE(input && pc_scene_mode() == 4);
    FILE *trace = getenv("GX_MAP_TRACE") ? fopen(getenv("GX_MAP_TRACE"), "w") : NULL;
    FILE *images = getenv("GX_MAP_SCREENS") ? fopen(getenv("GX_MAP_SCREENS"), "wb") : NULL;
    REQUIRE(!getenv("GX_MAP_TRACE") || trace);
    REQUIRE(!getenv("GX_MAP_SCREENS") || images);
    MapWork *m = &gOv011_Map;
    unsigned buttons;
    while (fscanf(input, "%u", &buttons) == 1) {
        REQUIRE(!pc_duel_step(buttons, 0, 0, 0));
        if (pc_scene_mode() != 4) {
            REQUIRE(pc_finish_tick());
            break;
        }
        if (trace)
            fprintf(trace, "%d %d %d %u %u %u %u %u %u %u %u %u %u %u %u %u %d %u %u\n",
               gSharedState.frame, gSharedState.step, m->view, m->menuButton, m->area,
               m->playerArea, m->spot, m->phase, m->step, m->scriptStep,
               (unsigned)m->playerX, (unsigned)m->playerY, (unsigned)m->targetX,
               (unsigned)m->targetY, (unsigned)m->scroll.x, (unsigned)m->scroll.y,
               SCRIPT_WORK()->nextScene, (unsigned)data_02102c64.state,
               (unsigned)(data_02102c64.state >> 32));
        if (images)
            REQUIRE(fwrite(pc_visible_display(), sizeof(PcDisplay), 1, images) == 1);
        size_t bad = 0;
        REQUIRE(pc_present_duel(&main_screen, &sub, &bad) && pc_finish_tick());
    }
    REQUIRE(!fclose(input));
    REQUIRE(pc_scene_mode() == 52);
    REQUIRE(!images || !fclose(images));
    REQUIRE(!trace || !fclose(trace));
    return 0;
}

#define CHECK REQUIRE
#include "save_script.inc"
#undef CHECK
