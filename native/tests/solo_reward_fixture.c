/* Test binary only. Compile this unit before libgxpc.a so its real event
 * code uses a private random input. The original threshold and every
 * consequence of the event (including the inventory write) run normally. */
#ifndef CAMPAIGN_FIXTURE
#error "Only link this probe into the isolated campaign test"
#endif
#include <stdio.h>
#include <stdlib.h>
#define gRandom reward_input
#define StoryEvent_CheckDuelist check_with_input
#include "../pc/func_0201b82c.c"
#undef StoryEvent_CheckDuelist
#undef gRandom
struct Rng reward_input;
extern struct Rng gRandom;

int StoryEvent_CheckDuelist(unsigned int *event) {
    reward_input = gRandom;
    unsigned id = event[5] & 255;
    int sample = StoryEvent_GetTrigger(event) == 7 && (id == 28 || id == 41) &&
                 !SysWork_GetDuelResult() && Duelist_GetMissingItems(id);
    if (sample) {
        const char *input = getenv("GX_FIXTURE_ROLL");
        unsigned value = input ? (unsigned)atoi(input) : 101;
        if (value > 100) abort();
        /* RANDOM takes floor(high_word * 101 / 2^32). */
        reward_input.mult = 0;
        reward_input.add = ((((u64)value << 32) + 100) / 101) << 32;
    }
    int result = check_with_input(event);
    if (sample) {
        unsigned value = (unsigned)(((reward_input.state >> 32) * 101) >> 32);
        fprintf(stderr, "closet-roll %u %u %d %u\n", id, value,
                Duelist_GetClosetItemChance(id), (event[4] >> 1) & 1);
        /* Account for the ordinary draw. Never install the fixture state. */
        gRandom.state = gRandom.mult * gRandom.state + gRandom.add;
    } else {
        gRandom = reward_input;
    }
    return result;
}
