#include "map_schedule.h"
static int check_schedule(void) {
    Save saved = gSave;
    PcMailbox old = pc_mailbox;
    MapRandom random = data_02102c64;
    gSave = (Save){0};
    REQUIRE(!card_main_data(0x1ffffff, &gSave, 1));
    REQUIRE(!card_main_data(0xffffffff, &gSave, 1));
    REQUIRE(!DuelistSpot_Find(45));
    gSave.chapter = 10;
    gSave.part = 6;
    REQUIRE(DuelistSpot_Find(45)->spot == 1 && !DuelistSpot_Find(44));
    REQUIRE(func_0201ac60(1)->x == 290 && func_0201ac60(7)->y == 250);
    REQUIRE(Spirit_GetEffect(5) == 4096);
    gSave.looks = 6u << 20;
    gSave.spiritStates[5].level = 2;
    REQUIRE(Spirit_GetEffect(5) == 6144 && Spirit_GetEffect(6) == 4096);
    gSave.anySpirit = 1u << 17;
    REQUIRE(Spirit_IsObtained(93) && !Spirit_IsObtained(92));
    gSave = (Save){0};
    pc_mailbox = (PcMailbox){.index = 79, .count = 79};
    pc_mailbox.open[3] = (1u << 17) | (1u << 18);
    unsigned char *sys = (unsigned char *)GetSystemWork();
    sys[0x8e6] = 15;
    REQUIRE(func_0201a3ec() && func_0201a3ec());
    REQUIRE(pc_mailbox.count == 80 && !pc_mailbox.index && !PlayerTitle_IsUnlocked(10));
    REQUIRE(pc_mailbox.events[79].id == 113 && pc_mailbox.events[79].value == 31);
    SYSTEM_WORK()->day = 6;
    sys[0x8f9] |= 8;
    REQUIRE(func_0201a498() && func_0201a498() && pc_mailbox.index == 1);
    REQUIRE(pc_mailbox.events[0].day == 6 && pc_mailbox.events[0].id == 114);
    REQUIRE(PlayerTitle_IsUnlocked(10) && gSave.newTitle);
    int chapters[] = {1, 3, 7, 18, 24, 34, 40, 45};
    int present = 0;
    for (int sample = 0; sample < 256; ++sample) {
        int phase = sample / 32, weekend = sample / 16 % 2, slot = sample % 16;
        gSave = (Save){.chapter = chapters[phase], .part = 1};
        SYSTEM_WORK()->day = weekend ? 0 : 1;
        SYSTEM_WORK()->time = slot * 16;
        data_02102c64 = (MapRandom){sample + 1, 0x5d588b656c078965ULL, 0x269ec3};
        Area_ClearAllDuelists();
        Area_PlaceAllDuelists();
        printf("schedule %d %d %d %d", phase, weekend, slot, chapters[phase] * 100 + 1);
        for (int id = 1; id <= 95; ++id) {
            DuelistRecord *r = Duelist_GetState(id);
            if (!r->location || r->id != (unsigned)id)
                continue;
            REQUIRE(func_0201b690(id) == (int)r->location);
            printf(" %d/%d", id, r->location);
            ++present;
        }
        puts("");
        Area_ClearAllDuelists();
        for (int id = 1; id <= 95; ++id)
            REQUIRE(!Duelist_GetArea(id));
    }
    REQUIRE(present > 0);
    pc_mailbox = old;
    gSave = saved;
    data_02102c64 = random;
    return 0;
}
