/* Run the native VM, clock, shop and player inventory in one process. */
#include "game/ov000_story.h"
#include "day/day.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "day line %d: %s\n", __LINE__, #x); return 1; } } while (0)

static int rarities(unsigned a, unsigned b, unsigned c) {
    const SavedPack *pack = &gSave.packs[0];
    CHECK(pack->stock == 50);
    for (unsigned base = 0; base < 50; base += 10) {
        unsigned counts[4] = {0};
        for (unsigned i = base; i < base + 10; ++i)
            counts[(pack->rarities[i/16] >> (2*(i%16))) & 3]++;
        CHECK(!counts[0] && counts[1] == a && counts[2] == b && counts[3] == c);
    }
    return 0;
}

int main(void) {
    Instruction ops[] = {
        {OP_PUSH, 3, 0}, {OP_COMMAND, 0, 46},
        {OP_PUSH, 15, 0}, {OP_PUSH, 5, 0}, {OP_COMMAND, 0, 47},
        {OP_FUNCTION, 0, 52}, {OP_COMMAND, 0, 12}
    };
    ScriptState *s = &gOv000_Script.state;
    s->code = ops;
    Ov000_StepScript();
    CHECK(s->pc == 2 && s->waitTime == 3 && !s->sp);
    for (int i = 0; i < 3; ++i) {
        Ov000_StepScript();
        CHECK(s->pc == 2 && s->waitTime == 2u-i);
    }
    Ov000_StepScript();
    CHECK(s->pc == 5 && !s->sp && gOv000_Story.window.waveWidth == 15);
    CHECK(gOv000_Story.window.wave == 255 && gOv000_Story.window.waveStep == 51);
    SYSTEM_WORK()->firstSpirit = 9;
    SysWork_SetTime(250);
    Ov000_StepScript();
    CHECK(s->pc == 7 && !s->sp && SysWork_GetTime() == 255);
    memset(&gSave, 0, sizeof gSave);
    gSharedState.frame = 787;
    gSave.shopFlags = 2;
    gSave.spiritStates[0].rest = 3;
    CHECK(pc_story_command(14)(NULL));
    CHECK(SysWork_GetDay() == 1 && !SysWork_GetTime() && !gSave.shopFlags);
    CHECK(gSave.spiritStates[0].rest == 2 && !gSave.spiritStates[1].rest);
    CHECK(gSave.packs[0].state == 4 && gSave.packs[0].firstDay == 1);
    CHECK(!rarities(7, 2, 1));
    gSave.packs[0].stock = 1;
    gSave.shopFlags = 2;
    CHECK(pc_story_command(14)(NULL));
    CHECK(SysWork_GetDay() == 2 && gSave.packs[0].state == 3);
    unsigned delivery = gSave.packs[0].delivery;
    CHECK(delivery >= 20 && delivery <= 40);
    gSave.shopFlags = 2;
    gSave.looks = 3u << LOOKS_SPIRIT_SHIFT;
    gSave.spiritStates[2].level = 1;
    CHECK(pc_story_command(14)(NULL));
    CHECK(SysWork_GetDay() == 3 && !gSave.spiritStates[0].rest);
    CHECK(!gSave.packs[0].delivery && gSave.packs[0].stock == (delivery > 39 ? 50 : delivery + 11));
    gSave.looks = 14u << LOOKS_SPIRIT_SHIFT;
    gSave.spiritStates[13].level = 2;
    gSave.packs[0].stock = 50;
    Pack_DrawRarities(1);
    CHECK(!rarities(5, 3, 2));
    printf("wait, wave, spirit, time, three days, delivery %u and rarity groups OK\n", delivery);
    return 0;
}
