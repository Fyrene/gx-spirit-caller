/* Native witnesses for script routing, typed map predicates and object flags. */
#include "game/ov011_core.h"
#include "story_code.h"
#include "card_pool.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define REQUIRE(expr) do { \
    if (!(expr)) { fprintf(stderr, "test failed: %s (%d)\n", #expr, __LINE__); abort(); } \
} while (0)

MapScene gOv011_MapScene;
static SystemWork system_work;
static ScriptWork script_work;
static Instruction instruction;
static const char *selected_script;
char gStoryGoHomeScriptName[] = "home", gStoryGoToSchoolScriptName[] = "school";
char gGoToSchoolR1ScriptName[] = "a", gStoryGoSchoolR0ScriptName[] = "b";
char gGoToTestPart2ScriptName[] = "c", gGoToTest0ScriptName[] = "d";
char gGoToTestRPart2ScriptName[] = "e", gStoryGoToTestRFirstScriptName[] = "f";
char *GetSystemWork(void) { return (char *)&system_work; }
ScriptWork *SysWork_GetStoryEvent(void) { return &script_work; }
void *Ov000_LoadScriptByName(const char *name) { selected_script = name; return &instruction; }

static unsigned touch_held, touch_released, touch_calls;
u32 Touch_IsHeld(void) { ++touch_calls; return touch_held; }
u32 Touch_IsReleased(void) { ++touch_calls; return touch_released; }
static int distance_value, nearby_slot, kind_value, found_value, next_scene, sound_status;
static unsigned found_calls, play_calls, pitch_calls, fade_calls;
int Ov011_FindNearestSlot(Point point, int *slot) { (void)point; *slot = nearby_slot; return distance_value * 4096; }
void Ov011_GetSlotPosition(int slot, int *x, int *y) { REQUIRE(slot == nearby_slot); *x = 10; *y = 20; }
int FX_Atan2Idx(int y, int x) { (void)y; (void)x; return 100; }
u32 Ov011_GetSlotKind(int slot) { REQUIRE(slot == nearby_slot); return (u32)kind_value; }
u32 Ov011_IsPersonFound(int slot) { REQUIRE(slot == nearby_slot); return (u32)found_value; }
void Ov011_SetPersonFound(int slot, int found) { REQUIRE(slot == nearby_slot && found == 1); ++found_calls; }
int SysWork_GetNextScene(void) { return next_scene; }
int Sound_GetStatus(int sound) { (void)sound; return sound_status; }
int Sound_PlayEffect(int sound, int b, int c, int d) { (void)sound; REQUIRE(b == -1 && c == 0 && d == 1); ++play_calls; return 0; }
int Sound_SetPitch(int sound, int pitch, int frames, int relative) { (void)sound; (void)pitch; REQUIRE(frames == 1 && relative == 0); ++pitch_calls; return 0; }
int Sound_FadeOut(u32 group, int frames) { (void)group; REQUIRE(frames == 0); ++fade_calls; return 0; }

int SysWork_GetWeekdayAfter(int days);
int Object3d_SetModelReleaseFlags(Context *target);
void Ov011_UpdateRadar(void);
static unsigned check_story(void) {
    unsigned n = 0;
    for (unsigned flags = 0; flags < 16; ++flags)
        for (int sub = -1; sub <= 2; ++sub) {
            memset(&system_work, 0, sizeof system_work);
            memset(&script_work, 0, sizeof script_work);
            system_work.storyStep = 9;
            selected_script = NULL;
            const char *expected = NULL;
            int step = 9;
            if (flags & 1) expected = gStoryGoToSchoolScriptName;
            else if (flags & 2) { expected = sub ? gGoToSchoolR1ScriptName : gStoryGoSchoolR0ScriptName; step = 4; }
            else if (flags & 4) { expected = sub ? gGoToTestPart2ScriptName : gGoToTest0ScriptName; step = 3; }
            else if (flags & 8) { expected = sub ? gGoToTestRPart2ScriptName : gStoryGoToTestRFirstScriptName; step = sub ? 3 : 4; }
            REQUIRE(Story_LoadGoToScript((int)(flags << 14), sub) == 1);
            REQUIRE(selected_script == expected && system_work.storyStep == step);
            REQUIRE(pc_take_story_code() == (expected ? &instruction : NULL));
            ++n;
        }
    return n;
}
static unsigned check_weekday(void) {
    unsigned n = 0;
    for (unsigned day = 0; day <= 65535; ++day) {
        system_work.day = (u16)day;
        for (int days = -7; days <= 7; ++days) {
            REQUIRE(SysWork_GetWeekdayAfter(days) == ((int)day + days) % 7);
            ++n;
        }
    }
    return n;
}
static unsigned check_pen(void) {
    unsigned n = 0;
    for (int goal = 0; goal < 6; ++goal)
        for (int script = 0; script < 6; ++script)
            for (unsigned story = 0; story < 2; ++story)
                for (unsigned confirmed = 0; confirmed < 2; ++confirmed)
                    for (unsigned touch = 0; touch < 4; ++touch) {
                        memset(&gOv011_Map, 0, sizeof gOv011_Map);
                        gOv011_Map.goalStep = goal;
                        gOv011_Map.scriptStep = script;
                        gOv011_Map.storyFollows = story;
                        gOv011_Map.confirmed = confirmed;
                        touch_held = touch & 1;
                        touch_released = (touch >> 1) & 1;
                        touch_calls = 0;
                        int allowed = goal == GOAL_NONE && script == SCRIPT_STEP_NONE && !story && !confirmed;
                        REQUIRE(Ov011_IsPenDown() == (int)(allowed && touch_held));
                        REQUIRE(Ov011_IsPenLifted() == (int)(allowed && touch_released));
                        REQUIRE(touch_calls == (unsigned)(allowed ? 2 : 0));
                        ++n;
                    }
    return n;
}
static unsigned check_radar(void) {
    unsigned n = 0;
    const int distances[] = {0, 25, 26, 50, 51, 100, 101};
    nearby_slot = 1;
    for (int script = 0; script < 6; ++script)
        for (unsigned story = 0; story < 2; ++story)
            for (next_scene = 0; next_scene < 2; ++next_scene)
                for (sound_status = 0; sound_status < 2; ++sound_status)
                    for (kind_value = SLOT_DUELIST; kind_value <= SLOT_PLACE; ++kind_value)
                        for (found_value = 0; found_value < 2; ++found_value)
                            for (unsigned i = 0; i < sizeof distances / sizeof *distances; ++i) {
                                memset(&gOv011_Map, 0, sizeof gOv011_Map);
                                gOv011_Map.scriptStep = script;
                                gOv011_Map.storyFollows = story;
                                distance_value = distances[i];
                                gOv011_Map.touchedPlace = 1;
                                found_calls = play_calls = pitch_calls = fade_calls = 0;
                                Ov011_UpdateRadar();
                                int expected = kind_value == SLOT_DUELIST && !found_value && distance_value > FOUND_DISTANCE &&
                                    distance_value <= WEAK_DISTANCE && !story && !next_scene &&
                                    script == SCRIPT_STEP_NONE && !sound_status;
                                REQUIRE(play_calls == (unsigned)expected && pitch_calls == play_calls);
                                REQUIRE(gOv011_Map.searchSound == (unsigned)expected);
                                REQUIRE(found_calls == 0 && fade_calls == 0);
                                ++n;
                            }
    return n;
}
static unsigned check_flags(void) {
    unsigned n = 0;
    REQUIRE(Object3d_SetModelReleaseFlags(NULL) == 0);
    for (unsigned i = 0; i < 4096; ++i) {
        Context target, expected;
        memset(&target, 0, sizeof target);
        target.flags = i * 0x9e3779b9u;
        memcpy(&expected, &target, sizeof target);
        expected.flags = (target.flags & ~0x1e00004u) | 8u;
        REQUIRE(Object3d_SetModelReleaseFlags(&target) == 1);
        REQUIRE(!memcmp(&expected, &target, sizeof target));
        ++n;
    }
    return n;
}
int main(void) {
    printf("story=%u weekday=%u pen=%u radar=%u flags=%u\n",
           check_story(), check_weekday(), check_pen(), check_radar(), check_flags());
    return 0;
}
