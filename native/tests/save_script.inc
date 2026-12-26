#include "game/ov000_story.h"
#include "controls.h"
#include "save/game_save.h"

/* Standalone VM integration. The map provides the shared window resources.
 * The room dispatcher itself is outside this test. */
int check_save_script(const char *file) {
    CHECK(pc_backup_create(file));
    for (int i = 0; i < 3; ++i) {
        CHECK(!pc_duel_step(0, 0, 0, 0));
        CHECK(pc_finish_tick());
    }
    CHECK(!Sleep_IsDisabled());
    Ov000_RunScriptFile("BSC/SYSMSG_SAVE.bysc");
    CHECK(Ov000_GetScript());
    const int cancel = getenv("GX_TEST_CANCEL_SAVE") != NULL;
    int last = -1, disabled = 0, write_tick = -1;
    for (int tick = 0; tick < 1000 && !Ov000_IsScriptDone(); ++tick) {
        unsigned key = cancel ? KEY_B : KEY_A;
        pc_sample_controls(tick % 15 == 10 ? key : 0, 0, 0, 0);
        Ov000_UpdateStory();
        if (Save_Exists() && write_tick == -1) {
            CHECK(last == 29 && gOv000_Script.state.pc == 30 && Sleep_IsDisabled());
            write_tick = tick;
        }
        SpriteList_Send(ENGINE_MAIN);
        SpriteList_Send(ENGINE_SUB);
        SpriteList_Clear(ENGINE_MAIN);
        SpriteList_Clear(ENGINE_SUB);
        Ov000_UpdateScreens();
        if (last != gOv000_Script.state.pc) {
            last = gOv000_Script.state.pc;
            fprintf(stderr, "save tick %d pc %d fold %d saved %d\n",
                    tick, last, Sleep_IsDisabled(), Save_Exists());
        }
        disabled |= Sleep_IsDisabled();
        CHECK(pc_finish_tick());
    }
    CHECK(Ov000_IsScriptDone() && !Sleep_IsDisabled());
    if (cancel) {
        CHECK(!disabled && write_tick == -1 && !Save_Exists());
        unsigned char bytes[1024];
        for (size_t base = 0; base < PC_BACKUP_SIZE; base += sizeof bytes) {
            CHECK(pc_backup_read(base, bytes, sizeof bytes));
            for (size_t i = 0; i < sizeof bytes; ++i)
                CHECK(bytes[i] == 0xff);
        }
    } else {
        CHECK(disabled && write_tick >= 0 && Save_Exists());
        CHECK(pc_backup_close() && pc_backup_open_readonly(file));
        CHECK(Save_CheckBackup() && Save_Read());
    }
    CHECK(pc_backup_close());
    return 0;
}
