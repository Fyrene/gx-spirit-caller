#include "duel_video.h"
#include "controls.h"
#include "scanout.h"
extern int Ov011_RunMapScene(void);

static int check_map_exit(int language) {
    gSharedState = (SharedState){0};
    gSave = (Save){.chapter = 1, .part = 1, .language = language};
    SYSTEM_WORK()->area = AREA_CENTRE;
    Duelist_SetPosition(0, NO_POSITION, NO_POSITION);
    data_02102c64 = (MapRandom){1, 0x5d588b656c078965ULL, 0x269ec3};
    const void *sounds = func_02006c0c("sound/ds_data_hed.sdat", 4, 0);
    REQUIRE(sounds && pc_sound_open(sounds, card_length(sounds), observer()));
    int initial = duel_live_bytes(0);
    pc_reset_vblank_clock();
    static PcScreen top;
    static PcSurface bottom;
    MapWork *m = &gOv011_Map;
    unsigned char *sentinel=Task_PostLocked(193,4,0);
    memset(sentinel,0xb7,193);
    int finished = 0;
    for (int tick = 0; tick < 340; ++tick) {
        unsigned keys = 0;
        switch (tick) {
        case 90: case 94: case 220: case 232: keys = KEY_A; break;
        case 224: case 228: keys = KEY_DOWN; break;
        }
        pc_sample_controls(keys, 0, 0, 0);
        if (Ov011_RunMapScene()) {
            REQUIRE(tick > 232 && gSharedState.step == 4 && gSharedState.result == RESULT_ROOM);
            finished = tick;
            break;
        }
        if (tick <= 232)
            REQUIRE(gSharedState.step == (tick ? 2 : 1));
        pc_vblank();
        pc_finish_vblank_wait();
        if (tick == 89)
            REQUIRE(m->view == VIEW_ISLAND && m->highlight == AREA_CENTRE);
        if (tick == 99)
            REQUIRE(m->step == STEP_ZOOM_IN);
        if (tick == 219)
            REQUIRE(m->view == VIEW_AREA && m->area == AREA_CENTRE && m->step == STEP_READY);
        if (tick == 229)
            REQUIRE(m->menuButton == BUTTON_DORM + 1);
        if (gSharedState.step == 2)
            REQUIRE(pc_scan_main(&bottom) && pc_scan_sub(&top));
    }
    REQUIRE(finished==278 && !m->pathFinder && !gOv011_WalkGrid.tiles);
    REQUIRE(!m->highlightFile && !gOv000_Script.state.text);
    for(int i=0;i<2;i++){
        REQUIRE(!m->placeLoaded[i] && !m->radarLoaded[i] && !m->eventLoaded[i]);
        REQUIRE(!m->personLoaded[i] && !m->buttonLoaded[i] && !m->weekdayLoaded[i]);
    }
    REQUIRE(duel_block_length(sentinel)>=193);
    for(int i=0;i<193;i++) REQUIRE(sentinel[i]==0xb7);
    Task_InvokeLocked(sentinel);
    pc_sound_close();
    REQUIRE(initial == duel_live_bytes(0));
    fprintf(stderr, "Map exited to dorm at tick %d\n", finished);
    return 0;
}

static int check_map_scene(void) {
    for(int i=0;i<6;i++) REQUIRE(!check_map_exit(i));
    return 0;
}
