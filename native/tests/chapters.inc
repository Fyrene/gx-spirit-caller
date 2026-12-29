extern void Story_DispatchChapter(int *event);
static int check_encounter(void) {
    Save saved = gSave;
    gSave = (Save){.chapter = 1, .part = 1, .language = 1};
    int live = duel_live_bytes(0);
    SysWork_SetDuelist(69);
    StoryEvent_SetTrigger(6);
    ScriptWork preview;
    REQUIRE(!StoryEvent_PreviewScript(&preview));
    REQUIRE(preview.flags == SCRIPT_FLAG_100 && !SCRIPT_WORK()->flags);
    REQUIRE(Story_PrepareScript() == (char *)SCRIPT_WORK());
    REQUIRE(SCRIPT_WORK()->nextScene == 1 && SCRIPT_WORK()->duelist == 69 &&
            SYSTEM_WORK()->storyStep == 2 && SYSTEM_WORK()->showWindow);
    Instruction *code = pc_take_story_code();
    REQUIRE(code && duel_block_length(code) == 59 * sizeof *code);
    void *reference = File_Load("BSC/U69_S0000_FASTINP.bysc", 4, 0);
    REQUIRE(duel_block_length(reference) == duel_block_length(code) &&
            !memcmp(reference, code, duel_block_length(code)));
    Memory_FreeBlock(reference);
    Ov000_StartScript(code);
    REQUIRE(Ov000_GetScript() == code && !Ov000_IsScriptDone());
    Ov000_FreeScript();
    REQUIRE(live == duel_live_bytes(0));
    gSave = saved;
    return 0;
}

static int chapter_decision(int chapter, int part, int delay, int trigger, int place, int person,
                            int day, int ready) {
    gSave = (Save){.chapter = chapter, .part = part};
    SystemWork *sys = SYSTEM_WORK();
    sys->day = day;
    sys->chapterReady = ready;
    sys->chapterDelay = delay;
    SysWork_SetPlace(place);
    SysWork_SetDuelist(person);
    StoryEvent_SetTrigger(trigger);
    Story_DispatchChapter((int *)SCRIPT_WORK());
    return SCRIPT_WORK()->chapterScript;
}
static int check_chapters(void) {
    Save saved = gSave;
    SharedState shared = gSharedState;
    for (int chapter = 1; chapter <= 45; ++chapter) {
        REQUIRE(!chapter_decision(chapter, 1, 1, 4, 0, 0, 1, 0));
        REQUIRE(!SYSTEM_WORK()->storyStep && SYSTEM_WORK()->chapterDelay == 1);
    }
    REQUIRE(chapter_decision(1, 3, 1, 4, 0, 0, 1, 1) == 0x10300);
    REQUIRE(chapter_decision(3, 1, 1, 4, 0, 0, 1, 1) == 0x30100);
    REQUIRE(SYSTEM_WORK()->chapterDelay == 3);
    REQUIRE(!chapter_decision(3, 1, 1, 4, 0, 0, 0, 1));
    REQUIRE(!chapter_decision(3, 1, 1, 5, 0, 0, 1, 1));
    REQUIRE(!chapter_decision(15, 1, 1, 0, 0, 0, 2, 1) && !SysWork_HasMapMark(2));
    REQUIRE(!chapter_decision(15, 1, 1, 0, 0, 0, 3, 1) && SysWork_HasMapMark(2));
    REQUIRE(chapter_decision(15, 1, 1, 0, 0x65, 2, 2, 1) == 0xf0100);
    REQUIRE(chapter_decision(15, 1, 1, 0, 0x65, 2, 3, 1) == 0xf0100);
    REQUIRE(!SysWork_HasMapMark(2));
    memset(&gSharedState.unkbb8, 0, 4);
    gSharedState.unkbbc[0] = 1;
    REQUIRE(chapter_decision(33, 2, 3, 0, 0, 0, 0, 1) == 0x210204);
    &gSharedState.unkbb8[3] = 1;
    REQUIRE(chapter_decision(33, 2, 3, 0, 0, 0, 0, 1) == 0x210201);
    gSave = saved;
    gSharedState = shared;
    return 0;
}
