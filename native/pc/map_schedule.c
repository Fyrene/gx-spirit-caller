#include "map_schedule.h"
#include "card.h"
#include <stdlib.h>

Schedule gDuelistSchedules[8][96][2];
_Static_assert(sizeof gDuelistSchedules == 0x7800, "EUR schedule");
_Static_assert(sizeof(StoryEvent) == 6 && sizeof(DuelistRecord) == 24, "EUR map records");

int pc_load_schedule(void) {
    return card_main_data(0x020b6ec4, gDuelistSchedules, sizeof gDuelistSchedules);
}

extern int Duelist_GetPerson(int id);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);

int Duelist_GetMapPlace(int id) {
    return Duelist_GetState(id)->area;
}

/* The only EUR special spot precedes sixteen unrelated pointers.
 * Decode just its own word, 0x0012d60a. */
DuelistSpot *DuelistSpot_Find(int id) {
    static DuelistSpot spot = {.spot = 1};
    return Story_GetChapter() == 10 && Story_GetPart() == 6 && id == 45 ? &spot : NULL;
}

int Spirit_IsObtained(int id) {
    int index = Duelist_GetPerson(id) - 68;
    if ((unsigned)index >= 18)
        abort();
    return gSave.anySpirit & (1u << index);
}

/* Spirit_GetEffect. EUR tables at 020b59ec..020b5a33. */
int Spirit_GetEffect(int id) {
    static const int values[6][3] = {
        {5, 10, 20}, {4505, 4915, 6144}, {3, 6, 10},
        {5, 10, 20}, {1, 2, 3}, {3, 8, 15}
    };
    int active = (int)((gSave.looks & LOOKS_SPIRIT) >> 20) - 1;
    if (active != id)
        return (id == 5 || id == 6) ? 0x1000 : 0;
    int table;
    switch (id) {
    case 4: table = 0; break;
    case 5: case 6: table = 1; break;
    case 8: table = 2; break;
    case 10: table = 3; break;
    case 14: case 15: table = 4; break;
    case 11: table = 5; break;
    default: return 0;
    }
    unsigned level = gSave.spiritStates[id].level;
    if (level >= 3)
        abort();
    return values[table][level];
}
