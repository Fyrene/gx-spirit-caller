#include "story_code.h"
static int check_story_code(void) {
    int live = duel_live_bytes(0);
    Save save = gSave;
    char path[64];
    gSave.language = 1;
    Ov000_InitScripts();
    Ov000_FreeScriptTexts();
    REQUIRE(gOv000_DuelistChapters[68][0] == 101 && gOv000_DuelistChapters[68][1] == 302);
    gSave.chapter = 1;
    gSave.part = 1;
    REQUIRE(Ov000_FindScript(path, 1, 1, 69, SCRIPT_FASTINP));
    REQUIRE(!strcmp(path, "/BSC/U69_S0000_FASTINP.bysc"));
    REQUIRE(Ov000_FindDuelistScript(path, 2, 1, 69, SCRIPT_BEBTL));
    REQUIRE(!strcmp(path, "/BSC/U69_S0101_BEBTL.bysc"));
    REQUIRE(!Ov000_FindDuelistScript(path, 0, 0, 69, SCRIPT_BEBTL));
    REQUIRE(Ov000_FindChapterScript(path, 0x010300));
    REQUIRE(!strcmp(path, "/BSC/CH01_3_0.bysc"));
    REQUIRE(!Ov000_FindChapterScript(path, 0xffffff));
    REQUIRE(!strcmp(path, "/BSC/SYSMSG_ACDM_NO_EVENT.bysc"));
    ScriptWork *event = SCRIPT_WORK();
    event->nextScene = 7;
    event->chapterScript = 0x010300;
    Story_StartChapterScript();
    REQUIRE(event->nextScene == 7 && !event->scriptRef && gSave.part == 2);
    Ov000_StartScript(pc_take_story_code());
    REQUIRE(Ov000_GetScript() && !Ov000_IsScriptDone() && !pc_take_story_code());
    for (int i = 0; i < 8; ++i) {
        int sub = i & 1;
        int flag = 0x4000 << (i / 2);
        REQUIRE(Story_LoadGoToScript(flag, sub));
        Instruction *code = pc_take_story_code();
        REQUIRE(code && duel_block_length(code) % sizeof *code == 0);
        REQUIRE(event->nextScene == 7 && !event->scriptRef && !pc_take_story_code());
        Ov000_StartScript(code);
        REQUIRE(Ov000_GetScript() == code);
    }
    REQUIRE(Story_LoadGoHomeScript());
    Ov000_StartScript(pc_take_story_code());
    REQUIRE(Ov000_GetScript());
    Ov000_FreeScript();
    REQUIRE(!Ov000_GetScript() && live == duel_live_bytes(0));
    gSave = save;
    return 0;
}
