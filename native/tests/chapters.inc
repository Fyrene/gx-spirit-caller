extern void func_020186c8(int *event);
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
    func_020186c8((int *)SCRIPT_WORK());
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
    memset(gSharedState.padbb8, 0, 4);
    gSharedState.unkbbc[0] = 1;
    REQUIRE(chapter_decision(33, 2, 3, 0, 0, 0, 0, 1) == 0x210204);
    gSharedState.padbb8[3] = 1;
    REQUIRE(chapter_decision(33, 2, 3, 0, 0, 0, 0, 1) == 0x210201);
    gSave = saved;
    gSharedState = shared;
    return 0;
}
