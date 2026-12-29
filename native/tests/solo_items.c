/* EUR reward handler only. No device file, encounter roll or forced duel. */
#include "game/duelist.h"
#include "game/save.h"
#include "game/system_calls.h"
#include <stdio.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "line %d, duelist %d\n", __LINE__, id); return 1; } } while (0)

int main(void) {
    static const unsigned char gifts[][3] = {
        {27,1,0}, {63,2,0}, {28,3,0}, {94,4,0}, {25,5,0}, {62,9,0}, {57,10,0},
        {41,17,0}, {54,19,0}, {56,20,0}, {53,21,0}, {58,22,0}, {72,22,0},
        {49,6,18}, {5,7,8}, {75,7,8}
    };
    int total = 0;
    for (unsigned i = 0; i < sizeof gifts / sizeof gifts[0]; i++) {
        int id = gifts[i][0];
        unsigned char listed[2] = {0};
        int count = gifts[i][2] ? 2 : 1;
        memset(&gSave, 0, sizeof gSave);
        gSave.clothesAndDisks = 0x10001;
        Save expected = gSave;
        CHECK(Duelist_ListClosetItems(id, listed) == count);
        int person = Duelist_GetPerson(id);
        CHECK(person >= 1 && person <= 86);
        unsigned missing = (1u << count) - 1;
        CHECK(Duelist_GetMissingItems(id) == missing);
        for (int j = 0; j < count; j++) {
            /* The two gifts of person 5 are listed in reverse order. */
            CHECK(listed[(id == 5 || id == 75) ? 1-j : j] == gifts[i][j+1]);
            unsigned choice = 1u << j;
            expected.bytes[0xc + 24*(person-1) + 0x10] |= choice << 2;
            expected.clothesAndDisks |= 1u << gifts[i][j+1];
            Duelist_GiveClosetItem(id, choice);
            CHECK(memcmp(&expected, &gSave, sizeof expected) == 0);
            missing &= ~choice;
            CHECK(Duelist_GetMissingItems(id) == missing);
            total++;
        }
    }
    printf("%d EUR clothing and disk awards, 16 duelists\n", total);
    return 0;
}
